# Blood II: The Chosen and The Nightmare Levels, built from source.
#
#   make          the game in out/blood2-legacy-release/ (build/all.sh): the
#                 retail game's data, our game DLLs of both games (in
#                 BLOOD2L.REZ and BLOOD2NM2.REZ) and our dedicated servers
#   make test     run that game directory under Xvfb: both games and both
#                 servers (build/playtest.sh, build/servertest.sh)
#   make progress how much of the build is byte-identical to the retail game
#   make retail   install the retail game from your two disc images (once),
#                 and check it
#   make ci       the CI build and check, without the retail game
#   make help     everything else
#
# Needs only docker on the host, the submodules (`git submodule update
# --init`): ext/toolchains/, the compilers (ext/toolchains/README.md);
# ext/tools/, the reconstruction tools; for the modern build only,
# ext/openmiles/ (OpenMiles) and ext/ffmpeg/ (FFmpeg), its open middleware
# (build/ext.sh) -- and your own images of the two
# discs, in isos/ (or BLOOD2SRC_ISOS=<dir>), from which `make retail` installs
# the retail game (build/discs.py). The retail art that the launcher is
# compiled with is committed in assets/art/ (make art, make art-check). Every
# step runs in a throwaway container of the image docker/Dockerfile
# describes, with this checkout mounted at /repo, as you.

IMAGE     ?= blood2src-build
CONTAINER ?= blood2src-build

# Your disc images, if they are not in isos/: BLOOD2SRC_ISOS=<directory>
# (mounted read-only). BLOOD2SRC_IMAGE_CHECK=0 accepts images that are not in
# isos/SHA256SUMS (every installed file is still checked). NODISCS=1: build
# without the retail game, any variant (`make ci`; build/all.sh): into
# out/<name>-nodiscs/, which does not play.
BLOOD2SRC_ISOS ?=
NODISCS ?=
ISO_MOUNT := $(if $(BLOOD2SRC_ISOS),-v $(abspath $(BLOOD2SRC_ISOS)):/isos:ro -e BLOOD2SRC_ISOS=/isos)

DOCKER_RUN = docker run --rm --init --name $(CONTAINER) \
	-u $(shell id -u):$(shell id -g) -e HOME=/tmp/home $(if $(JOBS),-e BLOOD2SRC_JOBS=$(JOBS)) \
	$(if $(filter 1,$(NODISCS)),-e BLOOD2SRC_NODISCS=1) \
	$(if $(BLOOD2SRC_IMAGE_CHECK),-e BLOOD2SRC_IMAGE_CHECK=$(BLOOD2SRC_IMAGE_CHECK)) \
	$(if $(BLOOD2SRC_SKIP_RETAIL_CHECK),-e BLOOD2SRC_SKIP_RETAIL_CHECK=$(BLOOD2SRC_SKIP_RETAIL_CHECK)) \
	$(if $(BLOOD2SRC_ARCHIVES),-e BLOOD2SRC_ARCHIVES="$(BLOOD2SRC_ARCHIVES)") \
	-v $(CURDIR):/repo -w /repo $(ISO_MOUNT) $(IMAGE)

# Parallel compile jobs inside the build (build/build.mk); empty: one per CPU
JOBS ?=

.PHONY: all game compile test test-renderers debug modern modern-debug package check-toolchain image retail retail-list retail-ranges reference \
	art art-check progress progress-update progress-ci ci check-tools check-ext shell clean distclean help

all: game

help:
	@echo "make            the game in out/blood2-legacy-release/ (build/all.sh): the retail"
	@echo "                game's data, both games' CShell.dll, Object.lto, CRes.dll and"
	@echo "                SRes.dll (in BLOOD2L.REZ and BLOOD2NM2.REZ) and both dedicated"
	@echo "                servers, the engine, the launcher, DE_MSG.DLL and AUTORUN.EXE"
	@echo "make compile    only compile and link (src/Blood2/, src/Blood2Nm/,"
	@echo "                src/Blood2/Blood2Serv/Release*/); TARGETS=<projects> some of them"
	@echo "make test       run the game directory under Xvfb: the first level of each"
	@echo "                game (build/playtest.sh) and each dedicated server hosting"
	@echo "                a level (build/servertest.sh); GAME=<dir> another directory"
	@echo "make test-renderers  the modern build's renderers, d3d9.ren and d3d6.ren, in the"
	@echo "                menu and four levels at three screen sizes (build/test-renderers.sh;"
	@echo "                RENDERER_GAME=<dir>, default out/blood2-modern-release)"
	@echo "make debug      the same game with symbols and BLOOD2SRC_DEBUG, in out/blood2-legacy-debug/"
	@echo "make modern     the same with BLOOD2SRC_MODERN, in out/blood2-modern-release/"
	@echo "make modern-debug  both, in out/blood2-modern-debug/"
	@echo "                (none of these is ever scored; build/variant.sh)"
	@echo "make package    the archives of a game directory again (build/package.sh;"
	@echo "                PACKAGE_GAME=<dir>, default out/blood2-legacy-release): out/<name>-"
	@echo "                private.tar.gz and -public.tar.gz, with install scripts (every build"
	@echo "                does this last)"
	@echo "make retail     install the retail game, Blood II with The Nightmare Levels over it,"
	@echo "                from your two disc images in isos/ into out/retail/blood2-nm-eu/"
	@echo "                (once), and check it against build/retail-files.txt"
	@echo "make retail-list  write build/retail-files.txt again from the disc images"
	@echo "                (build/discs.py scan; only when what the install takes changes)"
	@echo "make retail-ranges  write build/retail-ranges.txt from the retail game: the"
	@echo "                zeroed game DLLs in its archives (for the install scripts)"
	@echo "make art        write the retail art the launcher is compiled with into"
	@echo "                assets/art/ again, from the retail BLOOD2.EXE"
	@echo "make art-check  check that assets/art/ is the retail art (every build with"
	@echo "                the retail game also does this)"
	@echo "make reference  copy the retail binaries and their function tables into out/reference/"
	@echo "make progress   score the build against the retail binaries; fails if a"
	@echo "                function recorded in progress/identical.txt stops matching"
	@echo "make progress-update  record the score in progress/ (the table in"
	@echo "                progress/README.md), and the hashes make progress-ci checks"
	@echo "                against in progress/hashes/"
	@echo "make progress-ci  the check without the retail game: the build against"
	@echo "                progress/hashes/ (finds no new matches)"
	@echo "make ci         what CI runs: make NODISCS=1 (the legacy release build without"
	@echo "                the retail game: no game data), then make progress-ci"
	@echo "make check-toolchain  check that ext/toolchains/ has the compilers the build uses"
	@echo "make check-ext  check that ext/openmiles/ and ext/ffmpeg/ (the modern build's"
	@echo "                open middleware, build/ext.sh) are there"
	@echo "make shell      a shell in the build container"
	@echo "make image      (re)build the docker image $(IMAGE)"
	@echo "make clean      remove out/ (and with it the installed retail game)"
	@echo "make distclean  clean, and remove the docker image too"
	@echo
	@echo "Variables: JOBS=<n> (parallel compiles; default one per CPU)"
	@echo "           BLOOD2SRC_ISOS=<dir> (your disc images, if not in isos/)"
	@echo "           BLOOD2SRC_IMAGE_CHECK=0 (accept images not in isos/SHA256SUMS)"
	@echo "           NODISCS=1 (build without the disc images: out/<name>-nodiscs/, which"
	@echo "           does not play; see make ci)"
	@echo "           COMPLETE=1, COVERED=1, ACCEPT_LOSSES=1 (make progress; progress/README.md)"
	@echo "           IMAGE_BUILD=0 (use the docker image as it is)"
	@echo "           BLOOD2SRC_ARCHIVES=\"private public\" (the archives build/package.sh writes)"

# The compilers the build uses (progress/COMPILERS.md, build/build.mk):
# Visual C++ 5.0 SP3 with its linker, librarian and MFC (the game, the
# servers, the launcher and most of the engine), Intel C/C++ 3.0 (D3D.REN
# and SOFT.REN), the DirectX 6.0 SDK, and VC6 SP6's resource compiler.
TOOLCHAIN_FILES = ext/toolchains/msvc-5.00-7303/BIN/cl.exe ext/toolchains/msvc-5.00-7303/BIN/link.exe \
	ext/toolchains/msvc-5.00-7303/BIN/lib.exe ext/toolchains/msvc-5.00-7303/MFC/LIB/nafxcw.lib \
	ext/toolchains/msvc-5.00-7303/MFC/INCLUDE/afxres.h \
	ext/toolchains/icl-3.0/BIN/icl.exe ext/toolchains/icl-3.0/BIN/mcpcom.exe \
	ext/toolchains/dxsdk-6.0/include/dplobby.h ext/toolchains/msvc-6.00-9782/Common/MSDev98/Bin/RC.EXE

game: check-tools check-toolchain retail
	$(DOCKER_RUN) bash build/all.sh

compile: check-tools check-toolchain image
	$(DOCKER_RUN) bash build/compile.sh $(TARGETS)

debug: check-tools check-toolchain retail
	$(DOCKER_RUN) bash build/variant.sh $@

# the modern build also builds OpenMiles and its Smacker player from ext/
# (build/ext.sh)
modern modern-debug: check-tools check-toolchain check-ext retail
	$(DOCKER_RUN) bash build/variant.sh $@

# The archives of a game directory (build/package.sh; every build runs it
# last): out/<name>-private.tar.gz and -public.tar.gz
PACKAGE_GAME ?= out/blood2-legacy-release
package: image
	@[ -f $(PACKAGE_GAME)/MANIFEST.txt ] || { echo "error: no $(PACKAGE_GAME)/ -- build it first (make)" >&2; exit 1; }
	$(DOCKER_RUN) bash build/package.sh $(PACKAGE_GAME) $(notdir $(PACKAGE_GAME:%-nodiscs=%))

# The runtime tests of the game directory `make` made: the first level of
# each game (build/playtest.sh), then each dedicated server hosting a level
# (build/servertest.sh). GAME=<dir> tests another (e.g. out/blood2-modern-release).
GAME ?= out/blood2-legacy-release
test: image
	$(DOCKER_RUN) bash build/test.sh $(GAME)

# The renderer regression set of the modern build (build/test-renderers.sh,
# docs/MODERN.md M-21): the menu and four levels with d3d9.ren and d3d6.ren
# at 640x480, 1280x720 and 3840x2160; out/play/renderers/.
RENDERER_GAME ?= out/blood2-modern-release
test-renderers: image
	@[ -f $(RENDERER_GAME)/d3d9.ren ] || { echo "error: no $(RENDERER_GAME)/d3d9.ren -- make modern first" >&2; exit 1; }
	$(DOCKER_RUN) bash build/test-renderers.sh $(RENDERER_GAME)

check-toolchain:
	@for f in $(TOOLCHAIN_FILES); do [ -f $$f ] || { echo "error: $$f is missing -- git submodule update --init, then build the trees (ext/toolchains/README.md)" >&2; exit 1; }; done

# IMAGE_BUILD=0: use $(IMAGE) as it is.
IMAGE_BUILD ?= 1
image:
ifeq ($(IMAGE_BUILD),0)
	@docker image inspect $(IMAGE) >/dev/null 2>&1 || \
	  { echo "error: IMAGE_BUILD=0, but there is no docker image $(IMAGE)" >&2; exit 1; }
else
	@docker build -q -t $(IMAGE) docker/ >/dev/null || \
	  { echo "error: could not build the docker image (docker/Dockerfile)" >&2; exit 1; }
endif
	@echo "== docker image $(IMAGE) ready"

# The retail game the build takes its data from (build/retail.sh): installed
# from your disc images (isos/, or BLOOD2SRC_ISOS) by build/discs.py the first
# time, checked against build/retail-files.txt every time. Nothing with
# NODISCS=1.
retail: image
ifeq ($(NODISCS),1)
	@echo "== NODISCS=1: no retail game (the build has no game data; the launcher's art is assets/art/)"
else
	@$(DOCKER_RUN) bash -c 'source build/retail.sh && retail_install && retail_verify'
endif

retail-list: image
	$(DOCKER_RUN) python3 build/discs.py scan

# build/retail-ranges.txt, written again from the retail game
# (build/discs.py ranges): only needed when what the build zeroes in it
# changes; every build with it checks the list
retail-ranges: check-tools retail
	$(DOCKER_RUN) bash -c 'source build/retail.sh && python3 build/discs.py ranges write "$$(retail_dir)"'

reference: check-tools retail
	$(DOCKER_RUN) bash build/reference.sh

# The retail art the launcher is compiled with, committed in assets/art/:
# written again from the retail BLOOD2.EXE's resources, or checked against
# them (build/art.py; every build with the retail game checks it)
art: check-tools retail
	$(DOCKER_RUN) bash -c 'source build/retail.sh && python3 build/art.py write "$$(retail_dir)"'

art-check: check-tools retail
	$(DOCKER_RUN) bash -c 'source build/retail.sh && python3 build/art.py check "$$(retail_dir)"'

# what ext/tools/evidence.py cannot ask git for in the container (the build
# image has no git)
EVIDENCE_ENV = EVIDENCE_REVISION=$(shell git rev-parse HEAD 2>/dev/null) \
	EVIDENCE_MODIFIED=$(shell git status --porcelain --untracked-files=no 2>/dev/null | wc -l) \
	EVIDENCE_SUBMODULES="$(shell git submodule status 2>/dev/null | sed 's/^ *//' | tr '\n' ';')"

# The scoreboard (build/progress.sh, progress/README.md). COMPLETE=1,
# COVERED=1: the stricter checks; ACCEPT_LOSSES=1: record a run that lost
# functions.
progress: check-tools retail
	$(DOCKER_RUN) env COMPLETE=$(COMPLETE) COVERED=$(COVERED) $(EVIDENCE_ENV) bash build/progress.sh check

progress-update: check-tools retail
	$(DOCKER_RUN) env ACCEPT_LOSSES=$(ACCEPT_LOSSES) $(EVIDENCE_ENV) bash build/progress.sh update

# Without the retail game: the build against progress/hashes/ (build/progress.sh ci)
progress-ci: check-tools image
	$(DOCKER_RUN) bash build/progress.sh ci

# What CI runs for the legacy release build (.github/workflows/ci.yml): the
# build without the retail game, then the check without it
ci:
	$(MAKE) --no-print-directory NODISCS=1 game
	$(MAKE) --no-print-directory progress-ci

check-tools:
	@[ -f ext/tools/progress.py ] || { echo "error: ext/tools/ is empty -- run git submodule update --init" >&2; exit 1; }

check-ext:
	@for d in ext/openmiles ext/ffmpeg; do \
	  [ -f $$d/LICENSE ] || [ -f $$d/LICENSE.md ] || { echo "error: $$d is empty -- the modern build's middleware is the ext/ submodules: run git submodule update --init" >&2; exit 1; }; \
	done

shell: image
	docker run --rm -it --init -u $(shell id -u):$(shell id -g) -e HOME=/tmp/home \
	  -v $(CURDIR):/repo -w /repo $(ISO_MOUNT) $(IMAGE) bash

clean:
	rm -rf out/ .build/ .wine/ src/Blood2Nm/ src/Blood2/*/Release/ src/Blood2/*/ReleaseAddOn/
	rm -f src/Blood2/*.dll src/Blood2/*.lto src/Blood2/*.lib src/Blood2/*.exp src/Blood2/*.map \
	  src/Blood2/*.cmd src/Blood2/*.rsp src/Blood2/Misc/*.lib

distclean: clean
	-docker rmi $(IMAGE)
