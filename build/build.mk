# build/build.mk -- every compile and link of the game, as one Makefile.
#
# Monolith's Visual C++ 5.0 project files (src/Blood2/*/*.dsp, the source
# release's own) as Developer Studio would build them: ext/tools/dsp2mk.py
# reads a workspace and its project files and writes the rules
# (.build/*.mk) -- every compile with the flags its project's configuration
# gives it, one source per compile, every library and link. `make -j` then
# runs the compiles of every binary at once, and a rebuild redoes only what
# changed: an object is rebuilt when its source, a header it includes
# (ext/tools/mkdeps.py finds them, also a header that the compile gives
# with /FI), or its command line changes (the line is kept in
# <object>.cmd), a binary when any of its inputs does.
#
# The release has no workspace, only its four projects. build/Blood2.dsw
# and build/Blood2Nm.dsw are ours: the same four project files, built in
# their "Release" configuration for Blood II and in their "Release AddOn"
# configuration (_ADDON) for The Nightmare Levels. A project of the second
# workspace has the name of the first's with _NM (ClientShellDLL_NM, ...):
# its objects go to ReleaseAddOn\ and its binaries to src/Blood2Nm/ (the
# game DLLs) or Blood2Serv\ReleaseAddOn\ (the dedicated server), as the
# project files say.
#
# It is run from the root of the tree being built, never from a checkout:
# build/compile.sh runs it in out/release-tree/ (src/ without its variant
# blocks, build/env.sh) and build/variant.sh in out/build-<variant>/, as
#
#   make -f build/build.mk -j<N> [target...]
#
# Targets: all (the default: the projects in WORKSPACES, below); a project
# by its workspace name; any single output.
#
# The compilers see the tree's src/ as drive S: and ext/toolchains/ as T:,
# so they see the same paths wherever the tree is.
#
# From the environment (build/variant.sh sets them; empty for the legacy
# build, whose command lines are then exactly the project files' ones):
#   BLOOD2SRC_CFLAGS   appended to every compile (/D BLOOD2SRC_MODERN, /Z7 ...)
#   BLOOD2SRC_LDFLAGS  put first on every link
#   BLOOD2SRC_RCFLAGS  put first on every resource compile

ROOT := $(CURDIR)
SHELL := /bin/bash
.SUFFIXES:
.DELETE_ON_ERROR:
MAKEFLAGS += --no-builtin-rules --no-builtin-variables
.DEFAULT_GOAL := all

ifeq ($(wildcard $(ROOT)/src/Blood2/ClientShellDLL/ClientShellDLL.dsp),)
$(error run build/build.mk from the root of a tree, as build/compile.sh does)
endif

empty :=
space := $(empty) $(empty)
comma := ,
tab := $(empty)	$(empty)
define nl


endef
# one shell word per make word, quoted: Windows paths keep their backslashes
q = $(foreach w,$(1),'$(subst ','\'',$(w))')

BLOOD2SRC_CFLAGS  ?=
BLOOD2SRC_LDFLAGS ?=
BLOOD2SRC_RCFLAGS ?=
# The modern build (build/variant.sh modern, modern-debug): its own
# objects and programs (the launchers, below; docs/MODERN.md)
MODERN := $(if $(findstring BLOOD2SRC_MODERN,$(BLOOD2SRC_CFLAGS)),1)

# The workspaces: <dsw>:<configuration, _ for a space>:<projects>.
#   build/Blood2.dsw    Blood II: CShell.dll, Object.lto, CRes.dll
#   build/Blood2Nm.dsw  The Nightmare Levels: the same projects, "Release
#                       AddOn", into src/Blood2Nm/
#   CoolServ, CoolServ_NM  the dedicated servers, BLOOD2SV.EXE and
#                       B2NMSRV.EXE (MFC, static), into the Release and
#                       ReleaseAddOn directories of Blood2Serv
#   DE_Msg              DE_MSG.DLL, the engine's messages (src/DE_Msg/,
#                       ours: not in the source release)
#   AutoRun, RegMgr     AUTORUN.EXE, the disc's autorun program (MFC,
#                       static), and the library CRegMgr that it links
#                       (src/AutoRun/, src/RegMgr/: ours)
#   OUR_LIBS            the libraries of Misc built from our source
#                       (src/LTGUIMgr/, ...) instead of the release's
#                       prebuilt copies: with Blood II's projects
#   Launcher            the launcher, BLOOD2.EXE (MFC, static; our project,
#                       src/Blood2/Launcher/), with Monolith's libraries
#                       that it links (LITHSHARED: src/lithshared/)
#   build/Engine.dsw    the engine (docs/PLAN.md, package 5): CLIENT.EXE,
#                       SERVER.DLL, D3D.REN, SOFT.REN, SOFTSND.DLL, IMA.DLL,
#                       from shogosrc's engine source (src/engine/) with
#                       Blood II's projects (src/engine-blood2/projects/)
#   build/EngineDebug.dsw  LAUNCH.DLL, a Debug build as in retail
OUR_LIBS := LTGUIMgr BareList
LITHSHARED := RegMgr DibMgr
ENGINE := Client,Server,D3DRen,SoftRen,SoftSnd,IMA
WORKSPACES := \
    build/Blood2.dsw:Release:ClientShellDLL,ObjectDLL,ClientRes,CoolServ,DE_Msg$(subst $(space),,$(foreach l,$(OUR_LIBS) $(LITHSHARED),$(comma)$(l))),Launcher,AutoRun \
    build/Blood2Nm.dsw:Release_AddOn:ClientShellDLL_NM,ObjectDLL_NM,ClientRes_NM,CoolServ_NM \
    build/Engine.dsw:Release:$(ENGINE) \
    build/EngineDebug.dsw:Debug:Launch

# ---------------------------------------------------------------------------
# Wine and the toolchains
export WINEDEBUG := -all
export WINEDLLOVERRIDES := mscoree,mshtml=
WINE := wine
PFX := $(ROOT)/.wine/drives

# The evidence (progress/COMPILERS.md): every binary is Visual C++ 5.0,
# linked by link 5.10 (build 7287 where the linker writes a Rich row), with
# VC5's libcmt.lib and cvtres 5.00.1668. ext/toolchains/ has VC5 with
# Visual Studio 97 SP3 (msvc-5.00-7303: c2 11.00.7303, link 5.10.7303,
# cvtres 5.00.1668): its compiler, linker, librarian, headers and
# libraries. It has no resource compiler; rc writes no Rich row, and VC6
# SP6's (msvc-6.00-9782, as our other projects') is used. The DirectX SDK
# comes first on the paths: DirectX 6.0, as the release's readme says
# (dplobby.h), and as the retail images' import rows show (the 8034 rows:
# DirectX 6.0's ddraw.lib, dsound.lib, dplayx.lib are lib 5.12.8034).
TC      := $(ROOT)/ext/toolchains
V5      := $(TC)/msvc-5.00-7303
DXSDK   := $(TC)/dxsdk-6.0
CL      := $(V5)/BIN/cl.exe
LINK    := $(V5)/BIN/link.exe
LIBEXE  := $(V5)/BIN/lib.exe
RC      := $(TC)/msvc-6.00-9782/Common/MSDev98/Bin/RC.EXE

# The linker with Microsoft's C runtime. When the linker folds identical
# functions into one copy (/OPT:ICF), it sorts them with the C runtime's
# qsort and keeps the copy that qsort puts first among the equal ones.
# Wine's msvcrt.dll sorts equal elements into a different order, so under
# Wine the kept copies, and the address of each function after them, are
# not retail's (found for shogosrc). The toolchain has Microsoft's
# msvcrt.dll beside link.exe; every link and lib loads it in place of
# Wine's.
LINK_ENV := WINEDLLOVERRIDES='mscoree,mshtml=;msvcrt=n'

# Windows paths: src/ is S:, ext/toolchains/ T:, the rest Z:
wz = z:$(subst /,\,$(1))
ws = $(if $(filter $(ROOT)/src $(ROOT)/src/%,$(1)),s:$(subst /,\,$(patsubst $(ROOT)/src%,%,$(1))),$(if $(filter $(TC) $(TC)/%,$(1)),t:$(subst /,\,$(patsubst $(TC)%,%,$(1))),$(call wz,$(1))))

# The environment of a tool run. src/blood2src/ (the project's own headers)
# is on every compiler's include path, last.
ENV_GAME := WINEPREFIX=$(PFX) WINEPATH='$(call ws,$(V5))\BIN' \
    INCLUDE='$(call ws,$(DXSDK))\include;$(call ws,$(V5))\INCLUDE;$(call ws,$(V5))\MFC\INCLUDE;$(call ws,$(ROOT)/src/blood2src)' \
    LIB='$(call ws,$(DXSDK))\lib;$(call ws,$(V5))\LIB;$(call ws,$(V5))\MFC\LIB'

# The prefix: made the first time, then only checked; every tool run waits
# for it (an order-only prerequisite, so it causes no rebuild).
$(PFX)/.ready:
	@echo "   WINE prefix $(@D)"
	@mkdir -p $(@D) && export WINEPREFIX=$(@D) && { $(WINE) wineboot -i >/dev/null 2>&1; \
	  for v in TEMP TMP; do $(WINE) reg add 'HKCU\Environment' /v $$v /t REG_SZ /d 'C:\windows\temp' /f >/dev/null 2>&1; done; \
	  wineserver -w; } && test -f $(@D)/system.reg && touch $@
.PHONY: wine-drives FORCE
# The prefix's wineserver starts here, one time, before any tool runs, and
# stays 60 s after its last program (-p60). When parallel tools start it
# themselves, a build in a new prefix can stop with every process at 0 %
# CPU (shogosrc found this three times; not after this change). Exit
# status 2: a wineserver of the prefix runs already, which is correct.
wine-drives: $(PFX)/.ready
	@ln -sfn $(ROOT)/src $(PFX)/dosdevices/s:
	@ln -sfn $(TC) $(PFX)/dosdevices/t:
	@WINEPREFIX=$(PFX) wineserver -p60 || [ $$? = 2 ]

# ---------------------------------------------------------------------------
# The machinery
#
# Every output's command is a variable, cmd_<output>, that the rule runs and
# keeps in <output>.cmd. An output whose command differs from the kept one
# is rebuilt (FORCE): a changed flag, a file added to a link.
cmd_changed = $(call str_ne,$(strip $(cmd_$(1))),$(strip $(file <$(1).cmd)),FORCE)
str_ne = $(if $(subst x$(1),,x$(2))$(subst x$(2),,x$(1)),$(3))

OBJECTS :=
DEPSPEC :=
TOOLS :=

# $(call compile,<object>,<working dir>,<source as spelled>,<env>,<exe>,<flags>,<prefix>)
# One compile: `<exe> <flags> <source> $(BLOOD2SRC_CFLAGS)` in <working dir>
# (the variant flags last: /Oy- must follow the /O2 that implies /Oy).
# The first compile of a project's /YX chain deletes the precompiled header
# first (PCH_RESET_<object>, from ext/tools/dsp2mk.py): the chain starts
# from none, as a Rebuild All does.
define compile
OBJECTS += $(1)
cmd_$(1) := cd $(2) && $(if $(PCH_RESET_$(1)),rm -f '$(PCH_RESET_$(1))' && )$(4) $(WINE) $(5) $(call q,$(6) $(3) $(BLOOD2SRC_CFLAGS))
DEPSPEC += $(subst $(space),|,$(1)$(tab)$(2)$(tab)$(3)$(tab)$(strip $(6)))
$(1): $$(call cmd_changed,$(1)) | $(7)
endef

# $(call tool,<output>,<prerequisites>,<command>): any other build step
define tool
cmd_$(1) := $(3)
$(1): $$(call cmd_changed,$(1)) $(2)
TOOLS += $(1)
endef

# $(call rcfile,<res>,<project dir>,<rc as spelled>,<rc in the tree>,<flags>)
# What the script can include ext/tools/mkdeps.py finds, as it finds a
# compile's headers.
define rcfile
DEPSPEC += $(subst $(space),|,$(1)$(tab)$(2)$(tab)$(3)$(tab)$(strip $(BLOOD2SRC_RCFLAGS) $(5)))
$(call tool,$(1),$(4) | wine-drives,\
    cd $(2) && $(ENV_GAME) $(WINE) $(RC) $(BLOOD2SRC_RCFLAGS) $(call q,$(5) $(3)))
endef

# $(call library,<lib>,<project dir>,<flags>,<objects>,<objects as the project dir sees them>,<env>,<lib.exe>)
define library
$(call tool,$(1),$(4) | wine-drives,\
    cd $(2) && { printf '%s\n' $(call q,$(3) $(subst /,\,$(5))) > $(1:%=$(ROOT)/%).rsp; } && \
    $(6) $(LINK_ENV) $(WINE) $(7) '@$(call ws,$(ROOT)/$(1)).rsp')
endef

# $(call binary,<dll or exe>,<project dir>,<flags>,<prerequisites>,<inputs as the project dir sees them>,
#   <the libraries' precompiled-header objects, as the project dir sees them>,<env>,<link.exe>)
# Through a response file, as Developer Studio links; with a map beside it.
# Every link waits for the prebuilt libraries (below), which the projects
# name only through /libpath and the headers' #pragma comment(lib).
# Links in one Wine prefix run one at a time (LINK_LOCK): two links at once
# can take the same temporary file name and one stops with LNK1104
# ("cannot open file C:\windows\temp\lnk3"), as avp2src found.
Z7 := $(findstring /Z7,$(BLOOD2SRC_CFLAGS))
LINK_LOCK := flock $(PFX)/../link.lock
define binary
$(call tool,$(1),$(4) | wine-drives prebuilt,\
    cd $(2) && { printf '%s\n' $(call q,$(BLOOD2SRC_LDFLAGS) $(3) /map:$(call ws,$(ROOT)/$(basename $(1))).map $(subst /,\,$(5) $(if $(Z7),$(6)))) > $(1:%=$(ROOT)/%).rsp; } && \
    $(7) $(LINK_ENV) $(LINK_LOCK) $(WINE) $(8) '@$(call ws,$(ROOT)/$(1)).rsp')
endef

# $(call custom,<outputs>,<input>,<project dir>,<commands>): a source's
# custom build step, its commands run by cmd.exe (the release has none)
define custom
$(1) &: $(2) | wine-drives
	@echo "   GEN  $(1)"
	@cd $(3) && $(ENV_GAME) $(WINE) cmd /c $(call q,$(4)) >/dev/null
endef

# ---------------------------------------------------------------------------
# The prebuilt libraries
#
# The release ships StdLith, LTGUIMgr, GameSpyMgr and BareList as binaries
# only, in Misc\ beside their headers (progress/reference/Misc/, as it
# came). Until each is built here (docs/PLAN.md, package 4), the links take
# them from there, into src/Blood2/Misc/, where the projects' /libpath
# finds them.
PREBUILT_DIR := progress/reference/Misc
PREBUILT := $(filter-out $(OUR_LIBS:%=src/Blood2/Misc/%.lib),\
    $(patsubst $(PREBUILT_DIR)/%,src/Blood2/Misc/%,$(wildcard $(PREBUILT_DIR)/*.lib)))
$(PREBUILT): src/Blood2/Misc/%.lib: $(PREBUILT_DIR)/%.lib
	@cp $< $@
.PHONY: prebuilt
prebuilt: $(PREBUILT)

# The game's client links LTGUIMgr.lib and BareList.lib, and the server
# objects BareList.lib, only through their headers' #pragma comment(lib):
# named on the links too (ext/tools/dsp2mk.py, XLIBS_), so that the
# scoreboard reads them. Retail's layout is the same either way: the
# libraries' members are the first that the link pulls in from a library,
# LTGUIMgr's before BareList's.
XLIBS_ClientShellDLL    := src/Blood2/Misc/LTGUIMgr.lib src/Blood2/Misc/BareList.lib
XLIBS_ClientShellDLL_NM := src/Blood2/Misc/LTGUIMgr.lib src/Blood2/Misc/BareList.lib
XLIBS_ObjectDLL         := src/Blood2/Misc/BareList.lib
XLIBS_ObjectDLL_NM      := src/Blood2/Misc/BareList.lib

# ---------------------------------------------------------------------------
# The launcher (BLOOD2.EXE; our project, src/Blood2/Launcher/Launcher.dsp)
#
# VC5 SP3 and its MFC, as the dedicated servers. Monolith's libraries
# (src/lithshared/: RegMgr, DibMgr) are VC5 SP3 too (progress/COMPILERS.md).
# The workspace's project dependencies (build/Blood2.dsw) put them on the
# link line, and their headers name them with #pragma comment(lib): LIB
# below finds them. The linker puts their objects after the C run time, at
# the retail addresses. Miles' import libraries go in
# out/build/launcher/: mss32.lib (LIB /DEF: the import descriptor) and
# mss32dec.lib (ext/tools/mkimplib.py: the decorated names that BLOOD2.EXE
# imports, _AIL_startup@0 and so on), named in this order on the link line.
# The art (res/) is the retail BLOOD2.EXE's, which is committed in
# assets/art/launcher/ (build/art.py: read out of the retail image by
# ext/tools/rsrc2rc.py) and copied into res/. Thus a build without the
# retail game (NODISCS=1) compiles the same launcher.
LAUNCHER_DIR  := src/Blood2/Launcher
LAUNCHER_LIB  := out/build/launcher
LITHSHARED_LIBS := $(foreach l,$(LITHSHARED),src/lithshared/$(l)/Release/$(l).lib)
ENV_Launcher  := WINEPREFIX=$(PFX) WINEPATH='$(call ws,$(V5))\BIN' \
    INCLUDE='$(call ws,$(DXSDK))\include;$(call ws,$(V5))\INCLUDE;$(call ws,$(V5))\MFC\INCLUDE' \
    LIB='$(call ws,$(DXSDK))\lib;$(call ws,$(V5))\LIB;$(call ws,$(V5))\MFC\LIB;$(call ws,$(ROOT)/$(LAUNCHER_LIB))$(subst $(space),,$(foreach l,$(LITHSHARED),;$(call ws,$(ROOT)/src/lithshared/$(l)/Release)))'
# (assets/art/ is linked into the release tree and a variant's: build/env.sh,
# build/variant.sh)
LAUNCHER_ART  := assets/art/launcher

# B-1 (docs/MODERN.md): in the modern build the launcher's objects make
# three programs. The project's output, BLOOD2.EXE (Blood2.exe in the game
# directory), starts Blood II directly, as if "Launch Blood2" had been
# clicked; Blood2NM.exe (below) starts The Nightmare Levels directly; and
# Blood2Launcher.exe (below) is the launcher. src/modern/launcher/
# b1_entry.cpp, compiled three times (B1_DIRECT 1, 2 and 0), has the
# WinMain of each. The legacy build links none of these objects. (As
# shogosrc's M-1, which has two programs.)
B1_CL := /nologo /MT /W3 /GX /O2 /D WIN32 /D NDEBUG /D _WINDOWS
b1_obj = $(LAUNCHER_DIR)/Release/b1_$(1).obj
XLIBS_Launcher := $(if $(MODERN),$(call b1_obj,blood2))

# ---------------------------------------------------------------------------
# The engine (build/Engine.dsw, build/EngineDebug.dsw; docs/ENGINE.md)
#
# The source is shogosrc's (src/engine/, imported as it is); the projects are
# Blood II's (src/engine-blood2/projects/). The compilers
# (progress/COMPILERS.md):
#  - CLIENT.EXE (/O2 /G5), SERVER.DLL (/O1 /G5), SOFTSND.DLL, IMA.DLL,
#    LAUNCH.DLL and the libraries they link: VC5 SP3, the default (CL,
#    ENV_GAME). Shogo's are the hybrid VC6 compiler; Blood II's are not.
#  - D3D.REN and SOFT.REN: Intel C/C++ 3.0 (icl-3.0), with the per-file flags
#    of shogosrc's d3d.dsp and soft.dsp. It has no headers of its own: VC5
#    SP3's, with -Qvc5 from its configuration file (build/icl30.cfg). Its
#    libm.lib gives floor, ceil and modf. VC5's link.exe links them.
ICL30 := $(TC)/icl-3.0
ENV_ICL30 := WINEPREFIX=$(PFX) ICLCFG='$(call ws,$(ROOT)/build/icl30.cfg)' WINEPATH='$(call ws,$(ICL30))\BIN;$(call ws,$(V5))\BIN' \
    INCLUDE='$(call ws,$(DXSDK))\include;$(call ws,$(V5))\INCLUDE' \
    LIB='$(call ws,$(DXSDK))\lib;$(call ws,$(ICL30))\LIB;$(call ws,$(V5))\LIB'
$(foreach p,D3DRen SoftRen,$(eval CL_$(p) := $(ICL30)/BIN/icl.exe)$(eval ENV_$(p) := $(ENV_ICL30)))
# LAUNCH.DLL: retail is an incremental Debug link (a table of jumps starts
# .text). dsp2mk.py leaves /debug out of every link; the linker reads it
# from its LINK environment variable.
ENV_Launch := LINK=/debug $(ENV_GAME)
# DSndMgr.lib (SOFTSND.DLL): shogosrc's project, without BLOOD2. cl reads
# more options from its CL environment variable: Blood II's form of
# dsndmgr.cpp (__FILE__ on C:, not D:) needs BLOOD2.
ENV_DSndMgr := CL=/DBLOOD2 $(ENV_GAME)
# RezMgr.lib (CLIENT.EXE, SERVER.DLL): the same. Blood II's form of
# rezmgr.cpp has the TRACE of CRezDir::Load, not the TRACE of
# CRezMgr::OpenAdditional: the place of dprintf.obj in the link.
ENV_EngineRezMgr := CL=/DBLOOD2 $(ENV_GAME)
# StdLith.lib: CMoArray::_DeleteAndDestroyArray has no test of m_pArray in
# Blood II (Client 0x40b000).
ENV_EngineStdLith := CL=/DBLOOD2 $(ENV_GAME)
# Miles' import libraries for CLIENT.EXE, as shogosrc links Client.exe (the
# imports of the two are the same): the launcher's mss32dec.lib (the
# decorated names) and mss32.lib (the import descriptor), and
# mss32old.lib: _AIL_set_3D_sample_distances@20, the older decoration of
# one function. Client.dsp names them first on its link line (the order of
# the retail import directory); their directories go on LIB here (the
# second LIB= replaces the one of ENV_GAME).
ENGINE_LIB := out/build/engine
ENV_Client := $(ENV_GAME) LIB='$(call ws,$(DXSDK))\lib;$(call ws,$(V5))\LIB;$(call ws,$(V5))\MFC\LIB;$(call ws,$(ROOT)/$(LAUNCHER_LIB));$(call ws,$(ROOT)/$(ENGINE_LIB))'
ENGINE_PROJ := src/engine-blood2/projects
# M-5 .. M-8 (docs/MODERN.md, from shogosrc): D3D.REN's modern display
# code (src/engine/d3d/d3d_modern.cpp: the mode list, the window kinds,
# 32-bit colour, the texture filters). Only the modern build compiles and
# links it (below); the shared files call it from their LITHTECH_MODERN
# blocks.
XLIBS_D3DRen := $(if $(MODERN),$(ENGINE_PROJ)/D3DRen/Release/d3d_modern.obj)

DEPDIR := $(ROOT)/.build
$(shell mkdir -p $(DEPDIR))
PROJECTS :=
WANTED :=
DSP2MK := python3 ext/tools/dsp2mk.py --drive s=src
# $(call workspace,<dsw>,<configuration>,<projects, comma-separated>)
define workspace
DSP_OK := $$(shell $(DSP2MK) $(1) "$(2)" $(DEPDIR)/$(basename $(notdir $(1))).mk $(subst $(comma), ,$(3)) 2>$(DEPDIR)/dsp2mk-$(basename $(notdir $(1))).log && echo ok)
ifneq ($$(DSP_OK),ok)
$$(error ext/tools/dsp2mk.py failed on $(1): $$(file <$(DEPDIR)/dsp2mk-$(basename $(notdir $(1))).log))
endif
include $(DEPDIR)/$(basename $(notdir $(1))).mk
WANTED += $(subst $(comma), ,$(3))
endef
$(foreach w,$(WORKSPACES),$(eval $(call workspace,$(word 1,$(subst :, ,$(w))),$(subst _, ,$(word 2,$(subst :, ,$(w)))),$(word 3,$(subst :, ,$(w))))))

.PHONY: all game
all game: $(WANTED)

# AUTORUN.EXE takes regmgr.lib only as a default library (regmgr.h's
# #pragma comment(lib)), from its /libpath: named on the link, the library
# would come before MFC and the C run time, and retail has it after them.
# Thus its link only waits for the library.
$(P_AutoRun_OUT): $(P_RegMgr_OUT)

# ---------------------------------------------------------------------------
# The launcher's inputs that are not in git (above)
MSS32_DECORATED := $(shell sed -n "s/^ *\(AIL_[A-Za-z0-9_]*@[0-9]*\) *$$/_\1/p" $(LAUNCHER_DIR)/libs/mss32.def)
$(eval $(call tool,$(LAUNCHER_LIB)/mss32.lib,$(LAUNCHER_DIR)/libs/mss32.def | wine-drives,\
    cd $(LAUNCHER_DIR) && $(ENV_Launcher) $(LINK_ENV) $(WINE) $(LIBEXE) /nologo /machine:i386 '/def:libs\mss32.def' \
    '/out:$(call ws,$(ROOT)/$(LAUNCHER_LIB))\mss32.lib' >/dev/null))
$(eval $(call tool,$(LAUNCHER_LIB)/mss32dec.lib,$(LAUNCHER_DIR)/libs/mss32.def,\
    python3 ext/tools/mkimplib.py --keep-decoration $(LAUNCHER_LIB)/mss32dec.lib mss32.dll $(MSS32_DECORATED) >/dev/null))
$(eval $(call tool,$(LAUNCHER_DIR)/res/art.stamp,$(sort $(wildcard $(LAUNCHER_ART)/*)),\
    mkdir -p $(LAUNCHER_DIR)/res && \
    cp $(LAUNCHER_ART)/* $(LAUNCHER_DIR)/res/ && touch $(LAUNCHER_DIR)/res/art.stamp))
$(LAUNCHER_DIR)/Release/Blood2.res: $(LAUNCHER_DIR)/res/art.stamp
$(LAUNCHER_DIR)/Release/BLOOD2.EXE: $(LAUNCHER_LIB)/mss32.lib $(LAUNCHER_LIB)/mss32dec.lib $(LITHSHARED_LIBS)

# B-1: the modern build's launcher programs (above). Blood2Launcher.exe and
# Blood2NM.exe have the link line and the inputs of BLOOD2.EXE, with their
# own entry object in place of the direct start of Blood II.
ifneq ($(MODERN),)
$(foreach d,blood2:1 nightmares:2 launcher:0,$(eval $(call compile,$(call b1_obj,$(word 1,$(subst :, ,$(d)))),$(LAUNCHER_DIR),..\..\modern\launcher\b1_entry.cpp,$(ENV_Launcher),$(CL),$(B1_CL) /D B1_DIRECT=$(word 2,$(subst :, ,$(d))) /FoRelease\b1_$(word 1,$(subst :, ,$(d))).obj /c,wine-drives)))
B1_LIBS := kernel32.lib user32.lib gdi32.lib winspool.lib comdlg32.lib advapi32.lib shell32.lib nafxcw.lib libcmt.lib comctl32.lib winmm.lib mss32dec.lib mss32.lib /nologo /subsystem:windows /machine:I386
B1_INPUTS = $(P_Launcher_OBJS) $(LAUNCHER_DIR)/Release/Blood2.res $(LITHSHARED_LIBS) $(call b1_obj,$(1))
B1_WINPUTS = $(subst /,\,$(patsubst $(LAUNCHER_DIR)/%,%,$(P_Launcher_OBJS) $(LAUNCHER_DIR)/Release/Blood2.res)) $(subst /,\,$(patsubst src/%,../../%,$(LITHSHARED_LIBS))) Release\b1_$(1).obj
$(eval $(call binary,$(LAUNCHER_DIR)/Release/Blood2Launcher.exe,$(LAUNCHER_DIR),$(B1_LIBS) /out:Release/Blood2Launcher.exe,$(call B1_INPUTS,launcher),$(call B1_WINPUTS,launcher),,$(ENV_Launcher),$(LINK)))
$(eval $(call binary,$(LAUNCHER_DIR)/Release/Blood2NM.exe,$(LAUNCHER_DIR),$(B1_LIBS) /out:Release/Blood2NM.exe,$(call B1_INPUTS,nightmares),$(call B1_WINPUTS,nightmares),,$(ENV_Launcher),$(LINK)))
$(LAUNCHER_DIR)/Release/Blood2Launcher.exe $(LAUNCHER_DIR)/Release/Blood2NM.exe: $(LAUNCHER_LIB)/mss32.lib $(LAUNCHER_LIB)/mss32dec.lib
Launcher: $(LAUNCHER_DIR)/Release/Blood2Launcher.exe $(LAUNCHER_DIR)/Release/Blood2NM.exe
endif

# The engine's inputs that are not in git (above)
$(eval $(call tool,$(ENGINE_LIB)/mss32old.lib,ext/tools/mkimplib.py,\
    python3 ext/tools/mkimplib.py --keep-decoration $(ENGINE_LIB)/mss32old.lib mss32.dll _AIL_set_3D_sample_distances@20 >/dev/null))
# IMA.DLL's import libraries (imusic25.dll, msynth25.dll): LIB /DEF gives
# the hints that retail has, into the project's Release directory.
IMA_DEFS := src/engine/ima/libs
$(foreach l,imusic25 msynth25,$(eval $(call tool,$(ENGINE_PROJ)/IMA/Release/$(l).lib,$(IMA_DEFS)/$(l).def | wine-drives,\
    cd $(IMA_DEFS) && $(ENV_GAME) $(LINK_ENV) $(WINE) $(LIBEXE) /nologo /machine:i386 '/def:$(l).def' \
    '/out:$(call ws,$(ROOT)/$(ENGINE_PROJ))\IMA\Release\$(l).lib' >/dev/null)))
$(P_IMA_OUT): $(ENGINE_PROJ)/IMA/Release/imusic25.lib $(ENGINE_PROJ)/IMA/Release/msynth25.lib
# D3D.REN names the engine's StdLith.lib by its path on the link line (as
# shogosrc's d3d.dsp does), not as a dependency of the workspace
$(P_D3DRen_OUT): $(P_EngineStdLith_OUT)
# M-5 .. M-8: d3d_modern.obj (above), with icl-3.0 and the project's flags
ifneq ($(MODERN),)
$(eval $(call compile,$(ENGINE_PROJ)/D3DRen/Release/d3d_modern.obj,$(ENGINE_PROJ)/D3DRen,..\..\..\engine\d3d\d3d_modern.cpp,$(ENV_D3DRen),$(CL_D3DRen),/nologo /MT /W3 /O1 /D WIN32 /D NDEBUG /D _WINDOWS /D BLOOD2 /FoRelease\d3d_modern.obj /c,wine-drives))
# M-21 (docs/MODERN.md, from shogosrc): d3d9.ren, the modern build's
# Direct3D 9 renderer. It is D3D.REN's source compiled again with
# /D LITHTECH_D3D9: the same files (shogosrc's d3d files without
# lmsurfaces.cpp, lmworld.cpp and lmclip.cpp, and the Blood II files of
# src/engine-blood2/d3d/), compiler (icl-3.0), environment and flags.
# build/mkd3d9.py writes these rules from the D3DRen rules. The objects go
# to src/engine-blood2/projects/D3D9Ren/Release/. src/engine/d3d9/ has the
# DirectDraw 6 and Direct3D 6 objects that do the work with Direct3D 9:
# ddemu.cpp includes the DirectX 6 headers, as D3D.REN's files;
# d9_device.cpp only the DirectX 9 headers (ext/toolchains/dxsdk-9.0; the
# two sets have the same names). d3d9.ren loads d3d9.dll when it runs: it
# imports neither ddraw.dll nor d3d9.dll.
D3D9_PROJ := $(ENGINE_PROJ)/D3D9Ren
D3D9_CL := /nologo /MT /W3 /O1 /D WIN32 /D NDEBUG /D _WINDOWS /D BLOOD2 /D LITHTECH_D3D9
ENV_D3D9DX := WINEPREFIX=$(PFX) ICLCFG='$(call ws,$(ROOT)/build/icl30.cfg)' WINEPATH='$(call ws,$(ICL30))\BIN;$(call ws,$(V5))\BIN' \
    INCLUDE='$(call ws,$(TC)/dxsdk-9.0)\Include;$(call ws,$(V5))\INCLUDE'
D3D9_MK_OK := $(shell python3 build/mkd3d9.py $(DEPDIR)/Engine.mk $(DEPDIR)/d3d9.mk && echo ok)
ifneq ($(D3D9_MK_OK),ok)
$(error build/mkd3d9.py failed)
endif
include $(DEPDIR)/d3d9.mk
$(eval $(call compile,$(D3D9_PROJ)/Release/d3d_modern.obj,$(ENGINE_PROJ)/D3DRen,..\..\..\engine\d3d\d3d_modern.cpp,$(ENV_D3DRen),$(CL_D3DRen),$(D3D9_CL) /Fo..\D3D9Ren\Release\d3d_modern.obj /c,wine-drives))
$(eval $(call compile,$(D3D9_PROJ)/Release/ddemu.obj,$(ENGINE_PROJ)/D3DRen,..\..\..\engine\d3d9\ddemu.cpp,$(ENV_D3DRen),$(CL_D3DRen),$(D3D9_CL) /Fo..\D3D9Ren\Release\ddemu.obj /c,wine-drives))
$(eval $(call compile,$(D3D9_PROJ)/Release/d9_device.obj,$(ENGINE_PROJ)/D3DRen,..\..\..\engine\d3d9\d9_device.cpp,$(ENV_D3D9DX),$(CL_D3DRen),$(D3D9_CL) /Fo..\D3D9Ren\Release\d9_device.obj /c,wine-drives))
$(eval $(call rcfile,$(D3D9_PROJ)/Release/d3d9.res,$(ENGINE_PROJ)/D3DRen,..\..\..\engine\d3d9\d3d9.rc,src/engine/d3d9/d3d9.rc,/l 0x409 /d NDEBUG /fo..\D3D9Ren\Release\d3d9.res))
D3D9_INPUTS := $(P_D3D9Ren_TWINS) $(addprefix $(D3D9_PROJ)/Release/,d3d_modern.obj ddemu.obj d9_device.obj d3d9.res)
D3D9_LINK := dxguid.lib winmm.lib kernel32.lib user32.lib gdi32.lib ..\..\..\engine\lib\StdLith\Release\StdLith.lib /nologo /subsystem:windows /dll /machine:I386 /out:..\D3D9Ren\Release\d3d9.ren /def:..\..\..\engine\d3d9\d3d9.def
$(eval $(call binary,$(D3D9_PROJ)/Release/d3d9.ren,$(ENGINE_PROJ)/D3DRen,$(D3D9_LINK),$(D3D9_INPUTS) src/engine/d3d9/d3d9.def,$(patsubst $(ENGINE_PROJ)/%,../%,$(D3D9_INPUTS)),,$(ENV_D3DRen),$(LINK)))
$(D3D9_PROJ)/Release/d3d9.ren: $(P_EngineStdLith_OUT)
D3DRen: $(D3D9_PROJ)/Release/d3d9.ren
endif
# CLIENT.EXE names Miles' import libraries on its link line (Client.dsp;
# ENV_Client puts their directories on LIB)
$(P_Client_OUT): $(LAUNCHER_LIB)/mss32dec.lib $(ENGINE_LIB)/mss32old.lib $(LAUNCHER_LIB)/mss32.lib

# ---------------------------------------------------------------------------
# The rules all compiles and tools share

dups := $(strip $(foreach o,$(sort $(OBJECTS)),$(if $(word 2,$(filter $(o),$(OBJECTS))),$(o))))
ifneq ($(dups),)
$(error two sources compile to one object: $(dups))
endif

# Under Wine, a compile that uses a precompiled header now and then dies
# with C1001 (an internal compiler error) or C1060 ("out of heap space")
# while other compiles run; the same compile run again succeeds, and gives
# the same object. Those two are retried, up to three tries in all (said so
# in the log); any other error fails the build at once.
$(OBJECTS):
	@echo "   CC   $@"
	@mkdir -p $(@D) && rm -f $@
	@for try in 1 2 3; do \
	  out=$$( { $(cmd_$@); } 2>&1 ); rc=$$?; \
	  if [ $$rc = 0 ] || [ $$try = 3 ] || ! grep -qE 'error C10(01|60)' <<< "$$out"; then printf '%s\n' "$$out"; break; fi; \
	  echo "   CC   $@: $$(grep -oE 'error C10(01|60)' <<< "$$out" | head -1), compiling it again"; rm -f $@; \
	done; exit $$rc
	@test -f $@ || { echo "error: $@ was not built" >&2; exit 1; }
	@printf '%s\n' '$(subst ','\'',$(cmd_$@))' > $@.cmd

$(TOOLS):
	@echo "   GEN  $@"
	@mkdir -p $(@D) && rm -f $@
	@$(cmd_$@)
	@test -f $@ || { echo "error: $@ was not built" >&2; exit 1; }
	@printf '%s\n' '$(subst ','\'',$(cmd_$@))' > $@.cmd

FORCE:

# Header dependencies (ext/tools/mkdeps.py), brought up to date on every run
$(file >$(DEPDIR)/deps.spec,$(subst |, ,$(subst $(space),$(nl),$(DEPSPEC))))
DEPS_OK := $(shell python3 ext/tools/mkdeps.py $(DEPDIR)/deps.spec $(DEPDIR)/deps.mk && echo ok)
ifneq ($(DEPS_OK),ok)
$(error ext/tools/mkdeps.py failed)
endif
include $(DEPDIR)/deps.mk

# ---------------------------------------------------------------------------
# SRes.dll: the release has no project for it ("The SRES for Blood 2 is
# basically a dummy file", its readme). Each game's retail SRes.dll is a
# byte-identical copy of its CRes.dll.
src/Blood2/SRes.dll: src/Blood2/CRes.dll
	@echo "   GEN  $@" && cp $< $@
src/Blood2Nm/SRes.dll: src/Blood2Nm/CRes.dll
	@echo "   GEN  $@" && cp $< $@
.PHONY: ServerRes ServerRes_NM
ServerRes: src/Blood2/SRes.dll
ServerRes_NM: src/Blood2Nm/SRes.dll
all game: ServerRes ServerRes_NM
