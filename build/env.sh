# Source this to get the Visual C++ 5.0-under-Wine build environment. It runs
# inside the build container (docker/Dockerfile; `make shell` gives you one),
# where Wine is on PATH and the toolchains are ext/toolchains/ in this
# checkout (ext/toolchains/README.md). The compile and link command lines
# themselves are build/build.mk's.

REPO="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
for f in msvc-5.00-7303/BIN/cl.exe msvc-5.00-7303/BIN/link.exe msvc-6.00-9782/Common/MSDev98/Bin/RC.EXE dxsdk-6.0/include/dplobby.h msvc-5.00-7303/MFC/INCLUDE/afxres.h; do
    if [ ! -f "$REPO/ext/toolchains/$f" ]; then
        echo "error: ext/toolchains/$f not found -- the toolchain is missing (ext/toolchains/README.md)" >&2
        return 1 2>/dev/null || exit 1
    fi
done
if ! command -v wine >/dev/null 2>&1; then
    echo "error: wine is not on PATH -- run this inside the build container (make shell)" >&2
    return 1 2>/dev/null || exit 1
fi
export WINEDEBUG=-all
export WINEDLLOVERRIDES="mscoree,mshtml="
# The variant macros ext/tools/releasesrc.py resolves, the directories the
# project files put their outputs in (every one of them a build output,
# never a source), and the outputs they put elsewhere: the game DLLs in
# src/Blood2/ and src/Blood2Nm/ with the files the link writes beside them,
# and the prebuilt libraries build/build.mk copies into Misc/.
export RELEASESRC_VARIANTS="BLOOD2SRC_MODERN BLOOD2SRC_DEBUG"
export RELEASESRC_OUTPUT_DIRS="release releaseaddon debug debugaddon blood2nm"
export RELEASESRC_GENERATED='^(Blood2/[^/]+\.(dll|lto|lib|exp|map|cmd|rsp)|Blood2/Misc/[^/]+\.lib)$'
export MKDEPS_PROJECT_INCLUDE=src/blood2src
# ... and where the drives the compilers see are (build/build.mk: src/ is S:,
# ext/toolchains/ T:)
export MKDEPS_DRIVES="s=src t=ext/toolchains"

# Extra flags for every compile and every link, for the debug and modern
# builds (build/variant.sh sets them). Empty otherwise -- and the release
# build's command lines are then exactly what the project files say.
export BLOOD2SRC_CFLAGS="${BLOOD2SRC_CFLAGS:-}"
export BLOOD2SRC_LDFLAGS="${BLOOD2SRC_LDFLAGS:-}"
export BLOOD2SRC_RCFLAGS="${BLOOD2SRC_RCFLAGS:-}"    # resource scripts: /d NAME
# They are only allowed in the trees build/variant.sh makes (out/build-*/):
# anywhere else they would put BLOOD2SRC_DEBUG or BLOOD2SRC_MODERN code into
# the objects `make progress` scores, which must only ever be the legacy
# build.
if [ -n "$BLOOD2SRC_CFLAGS$BLOOD2SRC_LDFLAGS$BLOOD2SRC_RCFLAGS" ]; then
    case "$REPO" in
        */out/build-*) ;;
        *) echo "error: BLOOD2SRC_CFLAGS / LDFLAGS / RCFLAGS are set, but this is not a" >&2
           echo "       build/variant.sh tree ($REPO). Unset them; use make debug/modern." >&2
           return 1 2>/dev/null || exit 1 ;;
    esac
fi

# The legacy build compiles src/ WITHOUT its BLOOD2SRC_MODERN /
# BLOOD2SRC_DEBUG blocks, not merely with them switched off: a block the
# compiler skips still moves everything below it, and the compiler lets the
# file's layout decide where some out-of-line inline functions go, so enough
# skipped blocks can change the retail binary (ext/tools/releasesrc.py;
# nolfsrc's lesson).
# build/compile.sh calls this first, with its own arguments: in a checkout
# it brings out/release-tree/ up to date -- src/ with those blocks resolved
# as the legacy build sees them, the same build/ and ext/tools/, this
# checkout's build outputs -- runs the script there, copies the build
# outputs back into this checkout's src/ (where `make progress` reads them)
# and exits with the script's status. In a build/variant.sh tree
# (out/build-*/, which must see the blocks), or inside the release tree, it
# does nothing.
blood2src_release_tree() {
    [ -n "${BLOOD2SRC_IN_RELEASE_TREE:-}" ] && return 0
    case "$REPO" in */out/build-*) return 0 ;; esac
    local tree="$REPO/out/release-tree" script rc=0
    script="$(basename "${BASH_SOURCE[1]}")"
    mkdir -p "$tree"
    python3 "$REPO/ext/tools/releasesrc.py" sync "$REPO/src" "$tree/src" || exit 1
    python3 "$REPO/ext/tools/releasesrc.py" outputs "$REPO/src" "$tree/src" || exit 1
    rm -rf "$tree/build" "$tree/ext/tools"
    mkdir -p "$tree/ext"
    tar -C "$REPO" -cf - --exclude='__pycache__' --exclude=.git build ext/tools | tar -C "$tree" -xf -
    [ -L "$tree/progress" ] || ln -s ../../progress "$tree/progress"
    [ -L "$tree/ext/toolchains" ] || ln -s ../../../ext/toolchains "$tree/ext/toolchains"
    [ -L "$tree/assets" ] || ln -s ../../assets "$tree/assets"
    ( cd "$tree" && BLOOD2SRC_IN_RELEASE_TREE=1 bash "build/$script" "$@" ) || rc=$?
    python3 "$REPO/ext/tools/releasesrc.py" outputs "$tree/src" "$REPO/src" || exit 1
    exit $rc
}

# Compile and link through build/build.mk, in this tree (run it after
# blood2src_release_tree): every listed target, BLOOD2SRC_JOBS at a time
# (default: one per CPU), each job's output kept together.
#
# The build's Wine prefix gets one wineserver for the whole build, started
# before make and stopped after it. Without it, each tool run of the
# /YX chains (one compile at a time) starts Wine and its services again,
# which is slow. Also, when two programs start Wine at the same time,
# both can wait for the new wineserver without end (seen with a lib.exe
# and a cl.exe at the start of a build).
blood2src_make() {
    local pfx="$REPO/.wine/drives" warm="" rc=0
    if [ -f "$pfx/.ready" ]; then
        WINEPREFIX="$pfx" wineserver -p && \
            WINEPREFIX="$pfx" WINEDEBUG=-all timeout 120 wine cmd /c rem >/dev/null 2>&1 && warm=1
    fi
    make -C "$REPO" -f build/build.mk --no-print-directory -Otarget \
        -j"${BLOOD2SRC_JOBS:-$(nproc)}" "$@" || rc=$?
    [ -n "$warm" ] && WINEPREFIX="$pfx" wineserver -k
    return $rc
}

# ---------------------------------------------------------------------------
# The tools by hand, for the one-object loop and experiments: the compiler,
# linker, librarian and resource compiler build/build.mk uses, in the same
# environment -- src/ as drive S:, ext/toolchains/ as T:, the DirectX SDK
# first on the INCLUDE and LIB paths -- so a command line copied out of an
# object's <object>.cmd gives the same object. (A compile's .cmd also
# starts with `cd <dir> &&`: run it from that directory.) They use their own
# Wine prefix, out/tools-wine, so they never touch the build's.
#
#   run_cl /nologo /O2 /c foo.cpp       cl 11.00.7303 (VC5 SP3), or CL_TREE=msvc-6.00-8168 ...
#   run_link, run_lib, run_rc           link/lib 5.10.7303, rc (VC6 SP6's)
#   blood2src_wpath <path>              the Windows path the tools see
TC="$REPO/ext/toolchains"
DXSDK="$TC/dxsdk-6.0"
VC5="$TC/msvc-5.00-7303"
blood2src_wpath() {
    local p
    p="$(realpath -m "$1")"
    case "$p" in
        "$REPO/src"|"$REPO/src"/*)      p="s:${p#"$REPO/src"}" ;;
        "$TC"|"$TC"/*)                  p="t:${p#"$TC"}" ;;
        *)                              p="z:$p" ;;
    esac
    echo "${p//\//\\}"
}
blood2src_tools_env() {   # the prefix, made the first time, with S: and T:
    export WINEPREFIX="$REPO/out/tools-wine"
    if [ ! -f "$WINEPREFIX/.ready" ]; then
        mkdir -p "$WINEPREFIX"
        wine wineboot -i >/dev/null 2>&1 || true
        wineserver -w || true
        touch "$WINEPREFIX/.ready"
    fi
    ln -sfn "$REPO/src" "$WINEPREFIX/dosdevices/s:"
    ln -sfn "$TC" "$WINEPREFIX/dosdevices/t:"
    local v d
    v="$(blood2src_wpath "$TC/${CL_TREE:-msvc-5.00-7303}")"; d="$(blood2src_wpath "$DXSDK")"
    export WINEPATH="$v\\BIN"
    export INCLUDE="$d\\include;$v\\INCLUDE;$v\\MFC\\INCLUDE"
    export LIB="$d\\lib;$v\\LIB;$v\\MFC\\LIB"
}
# The variant flags go after the command's own (/Oy- must follow the /O2
# that implies it), but before a /link, after which the line is the linker's.
run_cl() {
    local a linked=0 args=()
    for a in "$@"; do
        if [ $linked = 0 ] && [ "${a,,}" = "/link" ]; then
            args+=($BLOOD2SRC_CFLAGS); linked=1
        fi
        args+=("$a")
    done
    [ $linked = 1 ] || args+=($BLOOD2SRC_CFLAGS)
    ( blood2src_tools_env && wine "$TC/${CL_TREE:-msvc-5.00-7303}/BIN/cl.exe" "${args[@]}" )
}
# link and lib with Microsoft's msvcrt.dll (build/build.mk tells why)
run_link() { ( blood2src_tools_env && WINEDLLOVERRIDES='mscoree,mshtml=;msvcrt=n' wine "$VC5/BIN/link.exe" $BLOOD2SRC_LDFLAGS "$@" ); }
run_lib()  { ( blood2src_tools_env && WINEDLLOVERRIDES='mscoree,mshtml=;msvcrt=n' wine "$VC5/BIN/lib.exe" "$@" ); }
run_rc()   { ( blood2src_tools_env && wine "$TC/msvc-6.00-9782/Common/MSDev98/Bin/RC.EXE" $BLOOD2SRC_RCFLAGS "$@" ); }
