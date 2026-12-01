# Prefer git's own description of the checked-out commit (exact tag, or
# <tag>-<n>-g<hash>[-dirty] between tags) since it's already the source of
# truth the release workflow tags from. Falls back to a VERSION file for
# builds without a .git directory — the release tarball ships one (written
# by the workflow from the tag it's building) so `make` still embeds a
# real version if a user extracts and rebuilds it themselves.
VERSION := $(shell git describe --tags --always --dirty 2>/dev/null || cat VERSION 2>/dev/null || echo unknown)

# Per-checkout settings from a .env file next to this Makefile (never
# committed; see .env.example), such as KERNEL_SRC for kernel-test-debug.
# Plain KEY=value lines; comments and anything else are skipped. A value
# only applies when the variable is not already set, so the command line and
# the environment still win (a plain `include .env` would override the
# environment).
ENV_FILE_VARS := $(shell sed -n 's/^\([A-Za-z_][A-Za-z0-9_]*\)=.*/\1/p' .env 2>/dev/null)
$(foreach v,$(ENV_FILE_VARS),$(if $(filter undefined default,$(origin $(v))),\
    $(eval $(v) := $(shell sed -n 's/^$(v)=//p' .env | tail -n 1))))

CXX = g++
CC  = gcc

# Compiler cache for the single-file `-c` rules below: auto-detected, and
# `make CCACHE=` turns it off. It is a launcher in front of $(CC)/$(CXX)
# rather than part of them so `make CXX=clang++` and the CC/CXX that make
# exports to CMake and kbuild stay plain compilers. Link steps and the test
# binaries' multi-source commands are not cacheable, so they call the
# compiler directly. Debug (-g) builds only share hits across worktrees when
# ccache's base_dir covers them (see docs/technical-details.md).
CCACHE ?= $(shell command -v ccache 2>/dev/null)

# Whatever compiler/linker flags the caller's environment set (e.g. makepkg's
# hardening flags), captured before this file overrides them below. make
# exports an overridden environment variable to every child process, so the
# UI's CMake build would otherwise inherit the daemon's -Werror set and fail
# on Qt's generated code, which that set is deliberately kept away from.
ENV_CXXFLAGS := $(CXXFLAGS)
ENV_LDFLAGS  := $(LDFLAGS)

PREFIX    = /usr/local
BINDIR    = $(PREFIX)/bin
SYSTEMDDIR = /etc/systemd/system
UDEVRULESDIR = /etc/udev/rules.d
# Where the 64- and 32-bit udev spoof shims go. The defaults suit Arch and
# Debian; on Fedora the 64-bit libdir is /usr/lib64 and the 32-bit one
# /usr/lib, so the RPM spec sets both.
LIBDIR    = /usr/lib
LIB32DIR  = /usr/lib32

# This project talks to the kernel through raw ioctls, configfs, and manual
# struct-packed HID reports -- exactly the code where an unnoticed implicit
# conversion, shadowed variable, or format-string slip turns into a silent
# low-level bug (or a security issue) instead of a compile error. Errors,
# not just warnings: `make` refuses to produce a binary until these are
# clean, rather than letting them quietly ship.
# -Wno-missing-field-initializers: this codebase's designated-initializer
# structs (FunctionFSDevice) deliberately list only the fields
# that need a non-zero starting value -- the C/C++ standard guarantees
# every omitted field is zero/false/null-initialized, so warning on that is
# a false positive here, not a real omission.
STRICT_WARNINGS = -Wall -Wextra -Werror -Wshadow -Wformat=2 -Wformat-security \
                   -Wnull-dereference -Wpointer-arith -Wcast-align -Wundef -Wwrite-strings \
                   -Wno-missing-field-initializers

# Stricter again for the product's own code (the daemon, ds4-ctl and the udev
# shim), not for the tests: gtest's macros trip several of these. Chosen by
# measuring the tree: every flag here is clean on it, and ones that mostly flag
# established style were left out (-Wold-style-cast: 71 C-style casts of kernel
# and libusb types; -Wswitch-enum: switches that are meant to have a default;
# -Wlogical-op: `errno == EAGAIN || errno == EWOULDBLOCK`, the portable idiom).
# Narrowing and sign changes matter here: report bytes, MAC octets and bit masks
# are exactly where an implicit conversion silently drops bits.
#
# -Wduplicated-cond is GCC's alone and -Wformat-signedness only reached Clang in
# version 19, so those two are kept when the compiler in use accepts them; an
# unknown -W option is itself an error under -Werror, which broke
# CXX=clang++ builds on older Clang.
# $(call warning_if_supported,<compiler>,<c|c++>,<flag>)
warning_if_supported = $(shell echo 'int main(void){return 0;}' | \
    $(1) -x $(2) -Werror $(3) -fsyntax-only - >/dev/null 2>&1 && echo $(3))
OPTIONAL_WARNINGS = -Wduplicated-cond -Wformat-signedness
PRODUCT_WARNINGS_BASE = -Wconversion -Wsign-conversion -Wcast-qual \
                   -Wredundant-decls -Wimplicit-fallthrough -Walloca -Wvla -Wfloat-equal
PRODUCT_WARNINGS := $(PRODUCT_WARNINGS_BASE) \
                   $(foreach w,$(OPTIONAL_WARNINGS),$(call warning_if_supported,$(CC),c,$(w)))
PRODUCT_WARNINGS_CXX := $(PRODUCT_WARNINGS_BASE) \
                   $(foreach w,$(OPTIONAL_WARNINGS),$(call warning_if_supported,$(CXX),c++,$(w))) \
                   -Wmissing-declarations -Wextra-semi \
                   -Wnon-virtual-dtor -Woverloaded-virtual \
                   -Wzero-as-null-pointer-constant -Wsuggest-override

BUILD_DIR = build
UI_BUILD_DIR = ui/build
UI_BINARY    = $(UI_BUILD_DIR)/ds4-translator-ui
# Extra CMake configure flags for the UI (the Arch package passes
# -DCMAKE_SKIP_RPATH=ON, since it ships the build-tree binary as is).
UI_CMAKE_FLAGS =

# Full HID-driver unbind + libusb raw-interrupt transport (see
# src/usb-hid-transport.* and src/hid-unbind-detect.*), the hide method
# that leaves no hidraw/input node for the physical controller at all
# (USB: fully readable via libusb; Bluetooth: driver unbind only, no live
# translation while hidden -- see set-hide-method). No longer gated behind
# a separate build flag: it's part of every build, same as the legacy
# chmod/setfacl/EVIOCGRAB method, and is the default hide_method.
ifeq ($(shell pkg-config --exists libusb-1.0 && echo yes),)
  $(error libusb-1.0 development package required (pkg-config libusb-1.0 not found))
endif
UNBIND_CXXFLAGS := $(shell pkg-config --cflags libusb-1.0)
UNBIND_LDFLAGS  := $(shell pkg-config --libs libusb-1.0)
UNBIND_SRC      := src/hid-unbind-detect.cpp src/usb-hid-transport.cpp src/driver-transport.cpp
UNBIND_OBJ      := $(BUILD_DIR)/hid-unbind-detect.o $(BUILD_DIR)/usb-hid-transport.o $(BUILD_DIR)/driver-transport.o

# HID-BPF replacement transport for the unbind hide method's Bluetooth
# side (see src/hid-bpf-transport.h and src/hid-bpf/hid-bpf-transport.bpf.c)
# -- USB's libusb transport above has no Bluetooth equivalent, so this
# fills that gap instead of leaving Bluetooth unbind-hidden-but-unreadable.
# Same dependency tier as libusb-1.0: hard build requirement, not optional.
ifeq ($(shell pkg-config --exists libbpf && echo yes),)
  $(error libbpf development package required (pkg-config libbpf not found))
endif
ifeq ($(shell command -v bpftool 2>/dev/null),)
  $(error bpftool not found (needed to generate vmlinux.h for the HID-BPF transport) -- try the "bpf" package)
endif
ifeq ($(shell command -v clang 2>/dev/null),)
  $(error clang not found (needed to compile src/hid-bpf/hid-bpf-transport.bpf.c))
endif
HIDBPF_CXXFLAGS := $(shell pkg-config --cflags libbpf)
HIDBPF_LDFLAGS  := $(shell pkg-config --libs libbpf)
HIDBPF_SRC      := src/hid-bpf-transport.cpp
HIDBPF_OBJ      := $(BUILD_DIR)/hid-bpf-transport.o
HIDBPF_BPF_OBJ  := $(BUILD_DIR)/hid-bpf-transport.bpf.o
HIDBPF_INSTALL_PATH := $(PREFIX)/lib/ds4-translator/hid-bpf-transport.bpf.o

# Hardening the build asks for explicitly, because whether a given toolchain
# applies it by default varies (Ubuntu's gcc does, Arch's only partly).
# -U first: some toolchains already define _FORTIFY_SOURCE, and a redefinition
# is a warning, which STRICT_WARNINGS turns into an error. FORTIFY needs
# optimisation, so the -O0 debug build leaves it out.
HARDEN_COMMON      = -fstack-protector-strong -fstack-clash-protection -fcf-protection
HARDEN_FLAGS       = $(HARDEN_COMMON) -fPIE
HARDEN_FORTIFY     = -U_FORTIFY_SOURCE -D_FORTIFY_SOURCE=2
HARDEN_LDFLAGS     = -pie -Wl,-z,relro,-z,now
HARDEN_SHARED_LDFLAGS = -Wl,-z,relro,-z,now

CXXFLAGS = -O3 $(STRICT_WARNINGS) $(PRODUCT_WARNINGS_CXX) $(HARDEN_FLAGS) $(HARDEN_FORTIFY) -std=c++17 \
           -DHID_BPF_OBJ_PATH=\"$(HIDBPF_INSTALL_PATH)\" $(UNBIND_CXXFLAGS) $(HIDBPF_CXXFLAGS)
CFLAGS   = -O3 $(STRICT_WARNINGS) $(PRODUCT_WARNINGS) $(HARDEN_FLAGS) $(HARDEN_FORTIFY) $(UNBIND_CXXFLAGS)
LDFLAGS  = -lpthread $(HARDEN_LDFLAGS) $(UNBIND_LDFLAGS) $(HIDBPF_LDFLAGS) $(ENV_LDFLAGS)

TARGET_DAEMON = $(BUILD_DIR)/ds4-translator
TARGET_CTL    = $(BUILD_DIR)/ds4-ctl
TARGET_SPOOF  = $(BUILD_DIR)/libudev-sony-spoof.so
TARGET_SPOOF32 = $(BUILD_DIR)/libudev-sony-spoof32.so

DAEMON_SRC = src/main.cpp src/translate.cpp src/calibration.cpp src/pairing.cpp src/fs-util.cpp src/functionfs-backend.c $(UNBIND_SRC) $(IPC_SRC)
# The control protocol itself: the client transport/command rules used by
# ds4-ctl and the Qt UI in ui/ (which compiles src/ipc-client.cpp into its
# own binary), plus the live-monitor STATE line format, which the daemon
# writes and both front-ends parse -- so the daemon links it too.
IPC_SRC    = src/ipc-client.cpp
CTL_SRC    = src/ctl.cpp $(IPC_SRC)
SPOOF_SRC  = src/udev-spoof.c

DAEMON_OBJ = $(BUILD_DIR)/main.o $(BUILD_DIR)/translate.o $(BUILD_DIR)/ds4t-translate.o $(BUILD_DIR)/calibration.o $(BUILD_DIR)/pairing.o $(BUILD_DIR)/fs-util.o $(BUILD_DIR)/functionfs-backend.o $(UNBIND_OBJ) $(HIDBPF_OBJ) \
             $(BUILD_DIR)/ipc-client.o
CTL_OBJ    = $(BUILD_DIR)/ctl.o $(BUILD_DIR)/ipc-client.o

all: $(TARGET_DAEMON) $(TARGET_CTL) $(TARGET_SPOOF) $(TARGET_SPOOF32) $(HIDBPF_BPF_OBJ)

# Debug build: no optimisation, debug symbols, DS4_DEBUG enabled
debug: CXXFLAGS = -O0 -g $(STRICT_WARNINGS) $(PRODUCT_WARNINGS_CXX) $(HARDEN_FLAGS) -std=c++17 -DDS4_DEBUG \
                  -DHID_BPF_OBJ_PATH=\"$(HIDBPF_INSTALL_PATH)\" $(UNBIND_CXXFLAGS) $(HIDBPF_CXXFLAGS)
debug: CFLAGS   = -O0 -g $(STRICT_WARNINGS) $(PRODUCT_WARNINGS) $(HARDEN_FLAGS) -DDS4_DEBUG $(UNBIND_CXXFLAGS)
debug: clean all
# `make -j debug` ran `clean` alongside `all`, deleting build/ under the compiles.
# Run debug's own prerequisites in order; `all`'s targets still build in parallel.
.NOTPARALLEL: debug

$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)

# The version lives in a generated header, not a -D flag on every object:
# VERSION follows `git describe --dirty`, so as a flag it changed the compile
# command of every file on each commit (no ccache hit, ever) while make never
# rebuilt main.o for it (a stale --version). FORCE re-checks it on every run;
# the file is only rewritten when the version actually changed, so its mtime
# rebuilds main.o and ctl.o exactly then.
VERSION_HEADER = $(BUILD_DIR)/ds4-version.h
$(VERSION_HEADER): FORCE | $(BUILD_DIR)
	@printf '#define DS4_VERSION "%s"\n' '$(VERSION)' > $@.tmp
	@if cmp -s $@.tmp $@; then rm -f $@.tmp; else mv -f $@.tmp $@; fi

$(BUILD_DIR)/main.o $(BUILD_DIR)/ctl.o: $(VERSION_HEADER)
$(BUILD_DIR)/main.o $(BUILD_DIR)/ctl.o: CXXFLAGS += -I$(BUILD_DIR)

FORCE:

$(TARGET_DAEMON): $(DAEMON_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TARGET_CTL): $(CTL_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)

$(TARGET_SPOOF): $(SPOOF_SRC) | $(BUILD_DIR)
	$(CC) -O3 -fPIC -shared $(STRICT_WARNINGS) $(PRODUCT_WARNINGS) $(HARDEN_COMMON) $(HARDEN_FORTIFY) $(HARDEN_SHARED_LDFLAGS) $(ENV_LDFLAGS) -o $@ $< -ldl -lpthread

$(TARGET_SPOOF32): $(SPOOF_SRC) | $(BUILD_DIR)
	$(CC) -m32 -O3 -fPIC -shared $(STRICT_WARNINGS) $(PRODUCT_WARNINGS) $(HARDEN_COMMON) $(HARDEN_FORTIFY) $(HARDEN_SHARED_LDFLAGS) $(ENV_LDFLAGS) -o $@ $< -ldl -lpthread


# -MMD -MP: each object also depends on the headers it includes (src/,
# kernel/ and the module's uAPI), so changing one rebuilds what uses it -- an
# ABI bump in include/uapi/ds4t.h must never leave a stale daemon behind.
$(BUILD_DIR)/%.o: src/%.cpp | $(BUILD_DIR)
	$(CCACHE) $(CXX) $(CXXFLAGS) -MMD -MP -c -o $@ $<

$(BUILD_DIR)/%.o: src/%.c | $(BUILD_DIR)
	$(CCACHE) $(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

# The kernel module's report translation, shared with the daemon so both
# speak every DS4/DualSense format from one copy (see ds4t-translate.h).
$(BUILD_DIR)/ds4t-translate.o: kernel/ds4t-translate.c | $(BUILD_DIR)
	$(CCACHE) $(CC) $(CFLAGS) -MMD -MP -c -o $@ $<

-include $(wildcard $(BUILD_DIR)/*.d)

# Machine-generated (kernel BTF -> C types) for the HID-BPF transport's
# CO-RE relocations -- deliberately not tracked in git (huge, and only
# needed at build time; libbpf resolves actual field offsets against
# whatever kernel BTF is present on the machine that *loads* the
# program, not this one, so building here and running elsewhere is
# fine as long as that machine also exposes /sys/kernel/btf/vmlinux).
$(BUILD_DIR)/vmlinux.h: | $(BUILD_DIR)
	bpftool btf dump file /sys/kernel/btf/vmlinux format c > $@

# clang (not $(CC)/$(CXX)) targeting the BPF backend directly -- this is
# not a native object file. -D__TARGET_ARCH_x86 hardcodes this project's
# only tested/supported arch, same as the rest of the build.
# Warnings are errors for the BPF object too. vmlinux.h is generated from the
# running kernel's BTF and differs on every kernel, so it is a system header
# (-isystem, whose warnings Clang suppresses): its forward declarations that
# declare nothing are not ours to fix, while src/hid-bpf/ is held to the rules.
BPF_WARNINGS = -Wall -Wextra -Werror

$(HIDBPF_BPF_OBJ): src/hid-bpf/hid-bpf-transport.bpf.c src/hid-bpf/hid_bpf.h \
                   src/hid-bpf/hid_bpf_helpers.h src/hid-bpf/hid_report_descriptor_helpers.h \
                   $(BUILD_DIR)/vmlinux.h | $(BUILD_DIR)
	clang -O2 -g -target bpf -D__TARGET_ARCH_x86 $(BPF_WARNINGS) \
	    -isystem $(BUILD_DIR) -I src/hid-bpf -c $< -o $@

clean:
	rm -rf $(BUILD_DIR)
	rm -rf $(UI_BUILD_DIR)
	$(MAKE) -C kernel clean 2>/dev/null || true

# Kernel module (kernel/). Deliberately kept out of `all`: it needs the
# running kernel's headers, which the daemon itself does not.
kernel:
	$(MAKE) -C kernel

kernel-check:
	$(MAKE) -C kernel check

# Strict build (every warning an error), checkpatch, sparse if installed and
# the Clang static analyzer on a Clang-built kernel.
kernel-lint:
	$(MAKE) -C kernel lint

# Everything static, warnings as errors: the daemon's strict build (both
# variants), clang-tidy, and the kernel module's lint. Needs the tools those
# use (clang-tidy, kernel headers; sparse and a Clang kernel for the full set).
lint: all debug tidy kernel-lint

# Loads the module in a throwaway virtme-ng VM against a uhid fake pad.
kernel-test: kernel
	tests/kernel/run-vm.sh

# The same suites on a debug kernel (KASAN, lockdep, kmemleak, failslab; see
# tests/kernel/debug.config), built by virtme-ng from a kernel source tree:
#   make kernel-test-debug KERNEL_SRC=~/src/linux
# or with KERNEL_SRC=~/src/linux in .env, just `make kernel-test-debug`.
# The first build takes a while; later ones are incremental.
# A leading ~ is expanded here: shells leave the one in KERNEL_SRC=~/... alone.
KERNEL_SRC_DIR = $(patsubst ~%,$(HOME)%,$(KERNEL_SRC))
kernel-test-debug:
	@test -n "$(KERNEL_SRC)" || { echo "kernel-test-debug: set KERNEL_SRC to a kernel source tree (on the command line or in .env)" >&2; exit 2; }
	@# vng only applies a fragment to a tree with no .config yet; merge it into
	@# an existing one, so a change to debug.config reaches a built tree too.
	cd "$(KERNEL_SRC_DIR)" && if [ -f .config ]; then \
		scripts/kconfig/merge_config.sh -m .config "$(CURDIR)/tests/kernel/debug.config" && \
		$(MAKE) olddefconfig && vng --build; \
	else \
		vng --build -f "$(CURDIR)/tests/kernel/debug.config"; \
	fi
	tests/kernel/check-config.sh "$(KERNEL_SRC_DIR)/.config" tests/kernel/debug.config
	KERNEL_DIR="$(KERNEL_SRC_DIR)" tests/kernel/run-vm.sh

# Qt 6 settings GUI (ui/). Deliberately kept out of `all`: it needs Qt 6 +
# CMake, which the daemon itself does not, so a plain `make` still builds the
# daemon on a machine without them. `install` does include it -- use
# `install-cli` there instead.
# Always delegated: CMake already does its own up-to-date checking, so
# there is nothing for make to track here.
ui:
	CXXFLAGS='$(ENV_CXXFLAGS)' LDFLAGS='$(ENV_LDFLAGS)' \
	    cmake -S ui -B $(UI_BUILD_DIR) -DCMAKE_BUILD_TYPE=Release \
	    $(if $(CCACHE),-DCMAKE_CXX_COMPILER_LAUNCHER=$(CCACHE)) $(UI_CMAKE_FLAGS)
	CXXFLAGS='$(ENV_CXXFLAGS)' LDFLAGS='$(ENV_LDFLAGS)' \
	    cmake --build $(UI_BUILD_DIR) -j$(shell nproc)

# The .desktop file is not cosmetic: the desktop portal looks the app up by
# it, and without it every launch logs "App info not found for
# 'ds4-translator-ui'". No autostart entry is installed: the tray applet is
# off by default and the settings window writes ~/.config/autostart itself
# when the user turns "Start the applet on login" on.
install-ui: stage-ui
ifdef SUDO_USER
	chown -R $(SUDO_USER):$(SUDO_USER) $(UI_BUILD_DIR)
endif

# File copies only, into $(DESTDIR) -- shared by install-ui and the Arch
# package's package() step, which must not touch the running system.
stage-ui: ui
	install -D -m 755 $(UI_BINARY) $(DESTDIR)$(BINDIR)/ds4-translator-ui
	install -D -m 644 ds4-translator-ui.desktop \
	    $(DESTDIR)/usr/share/applications/ds4-translator-ui.desktop

uninstall-ui:
	rm -f $(DESTDIR)$(BINDIR)/ds4-translator-ui
	rm -f $(DESTDIR)/usr/share/applications/ds4-translator-ui.desktop
	# Older versions installed this; removed here so an upgrade+uninstall
	# does not leave a system-wide autostart entry behind.
	rm -f $(DESTDIR)/etc/xdg/autostart/ds4-translator-applet.desktop

# Same thing for the current user only -- no root needed.
USER_BINDIR      = $(HOME)/.local/bin
USER_APPDIR      = $(HOME)/.local/share/applications
USER_AUTOSTART   = $(HOME)/.config/autostart

install-ui-user: ui
	install -D -m 755 $(UI_BINARY) $(USER_BINDIR)/ds4-translator-ui
	install -D -m 644 ds4-translator-ui.desktop \
	    $(USER_APPDIR)/ds4-translator-ui.desktop
	update-desktop-database $(USER_APPDIR) 2>/dev/null || true

uninstall-ui-user:
	rm -f $(USER_BINDIR)/ds4-translator-ui
	rm -f $(USER_APPDIR)/ds4-translator-ui.desktop
	rm -f $(USER_AUTOSTART)/ds4-translator-applet.desktop
	update-desktop-database $(USER_APPDIR) 2>/dev/null || true

# Everything: daemon, CLI and the Qt settings UI. `install-cli` below is the
# same thing without the UI, for machines with no Qt 6 / CMake (the UI is the
# only part that needs them) or where a GUI has no place at all.
install: install-cli install-ui

install-cli: stage-cli
	systemd-sysusers /usr/lib/sysusers.d/ds4-translator.conf
	udevadm control --reload-rules
	udevadm trigger
	systemctl daemon-reload
	systemctl enable ds4-translator.service
	systemctl restart ds4-translator.service
ifdef SUDO_USER
	chown -R $(SUDO_USER):$(SUDO_USER) $(BUILD_DIR)
endif

# File copies only, into $(DESTDIR) -- see stage-ui. The unit file hardcodes
# /usr/local/bin, so it is rewritten for whatever $(BINDIR) is in effect.
stage-cli: all
	install -D -m 755 $(TARGET_DAEMON) $(DESTDIR)$(BINDIR)/$(notdir $(TARGET_DAEMON))
	install -D -m 755 $(TARGET_CTL) $(DESTDIR)$(BINDIR)/$(notdir $(TARGET_CTL))
	install -D -m 755 $(TARGET_SPOOF) $(DESTDIR)$(LIBDIR)/$(notdir $(TARGET_SPOOF))
	install -D -m 755 $(TARGET_SPOOF32) $(DESTDIR)$(LIB32DIR)/$(notdir $(TARGET_SPOOF32))
	install -D -m 755 rebind-unbound-controllers.sh $(DESTDIR)$(BINDIR)/rebind-unbound-controllers.sh
	install -d $(DESTDIR)$(SYSTEMDDIR)
	sed 's|/usr/local/bin|$(BINDIR)|g' ds4-translator.service > $(DESTDIR)$(SYSTEMDDIR)/ds4-translator.service
	chmod 644 $(DESTDIR)$(SYSTEMDDIR)/ds4-translator.service
	install -D -m 644 72-ds4-translator-hide.rules $(DESTDIR)$(UDEVRULESDIR)/72-ds4-translator-hide.rules
	install -D -m 644 ds4-ctl.1 $(DESTDIR)/usr/share/man/man1/ds4-ctl.1
	install -D -m 644 ds4-ctl-completion.bash $(DESTDIR)/usr/share/bash-completion/completions/ds4-ctl
	install -D -m 644 ds4-ctl.fish $(DESTDIR)/usr/share/fish/vendor_completions.d/ds4-ctl.fish
	install -D -m 644 _ds4-ctl $(DESTDIR)/usr/share/zsh/site-functions/_ds4-ctl
	install -D -m 644 ds4-translator.sysusers $(DESTDIR)/usr/lib/sysusers.d/ds4-translator.conf
	install -D -m 644 $(HIDBPF_BPF_OBJ) $(DESTDIR)$(HIDBPF_INSTALL_PATH)

# The kernel module's sources as a DKMS tree (the ds4-translator-dkms package).
# Self-contained: ds4t.h is copied next to the sources, because the Kbuild
# include path into ../include/uapi only exists in the repository.
DKMS_VERSION ?= $(PKGVER)
DKMS_SRCDIR   = $(DESTDIR)/usr/src/ds4-translator-$(DKMS_VERSION)
stage-dkms:
	install -d $(DKMS_SRCDIR)
	install -m 644 kernel/Kbuild kernel/Makefile kernel/ds4t-*.c kernel/ds4t-*.h \
	    include/uapi/ds4t.h $(DKMS_SRCDIR)/
	sed 's|@VERSION@|$(DKMS_VERSION)|' kernel/dkms.conf.in > $(DKMS_SRCDIR)/dkms.conf
	chmod 644 $(DKMS_SRCDIR)/dkms.conf

# Package version shared by the Arch, Debian and RPM packages, none of which
# allows '-' in the upstream version:
#   v0.6.0-7-g32cad17-dirty -> 0.6.0.r7.g32cad17.dirty
PKGVER := $(shell echo '$(VERSION)' | sed -e 's/^v//' -e 's/-\([0-9]*\)-g/.r\1.g/' -e 's/-/./g')

# $(call pkg_tree,<dir>): copies the working tree (uncommitted changes
# included, so what you test is what you package) to
# <dir>/ds4-translator-$(PKGVER), plus a VERSION file since the copy has no
# .git. The starting point of arch-pkg, deb-pkg and rpm-pkg.
define pkg_tree
	rm -rf $(1)/ds4-translator-$(PKGVER)
	mkdir -p $(1)/ds4-translator-$(PKGVER)
	git ls-files -co --exclude-standard -z | grep -zv '^\.claude/' | \
	    xargs -0 cp --parents -t $(1)/ds4-translator-$(PKGVER)
	echo '$(VERSION)' > $(1)/ds4-translator-$(PKGVER)/VERSION
endef

# $(call pkg_tarball,<dir>): pkg_tree, turned into
# <dir>/ds4-translator-$(PKGVER).tar.gz (the copy itself is removed).
define pkg_tarball
	$(call pkg_tree,$(1))
	tar -czf $(1)/ds4-translator-$(PKGVER).tar.gz -C $(1) ds4-translator-$(PKGVER)
	rm -rf $(1)/ds4-translator-$(PKGVER)
endef

# Optional GPG key (fingerprint or ID) that deb-repo and rpm-repo sign the
# repository metadata (and the RPMs) with; unsigned when empty. Needs the key
# in the caller's keyring.
REPO_SIGN_KEY ?=

# Installable Arch Linux package(s), built by makepkg from a snapshot of the
# working tree. Produces three split packages in $(ARCH_PKG_DIR): ds4-translator
# (daemon + CLI), ds4-translator-ui and ds4-translator-dkms (kernel module). Install with
#   sudo pacman -U build/arch/ds4-translator-*.pkg.tar.zst
# Must run as a regular user -- makepkg refuses to run as root.
ARCH_PKG_DIR = $(BUILD_DIR)/arch

# Optional GPG key (fingerprint or ID) to sign the packages and the repository
# database with; unsigned when empty. Needs the key in the caller's keyring.
ARCH_SIGN_KEY ?=
ARCH_SIGN_FLAGS = $(if $(ARCH_SIGN_KEY),--sign --key $(ARCH_SIGN_KEY))

arch-pkg:
	@if [ "$$(id -u)" -eq 0 ]; then echo "arch-pkg: run as a regular user, not root (makepkg refuses root)." >&2; exit 1; fi
	@command -v makepkg >/dev/null || { echo "arch-pkg: makepkg not found -- this target needs an Arch-based system." >&2; exit 1; }
	rm -rf $(ARCH_PKG_DIR)
	$(call pkg_tarball,$(ARCH_PKG_DIR))
	sed 's|@PKGVER@|$(PKGVER)|' packaging/arch/PKGBUILD.in > $(ARCH_PKG_DIR)/PKGBUILD
	cp packaging/arch/ds4-translator.install $(ARCH_PKG_DIR)/
	cd $(ARCH_PKG_DIR) && makepkg -f --cleanbuild $(ARCH_SIGN_FLAGS)
	@echo
	@echo "Packages built in $(ARCH_PKG_DIR):"
	@ls -1 $(ARCH_PKG_DIR)/*.pkg.tar.*
	@echo "Install with: sudo pacman -U $(ARCH_PKG_DIR)/ds4-translator-*.pkg.tar.zst"

# Turns the packages `arch-pkg` built into a pacman repository named
# "ds4-translator" in the same directory (see packaging/arch/README.md).
# repo-add leaves ds4-translator.db/.files as symlinks to the .tar.zst
# files; static hosts such as GitHub release assets can't serve symlinks, so
# they are replaced with real copies.
arch-repo:
	@command -v repo-add >/dev/null || { echo "arch-repo: repo-add not found -- this target needs pacman's tools." >&2; exit 1; }
	@ls $(ARCH_PKG_DIR)/*.pkg.tar.zst >/dev/null 2>&1 || { echo "arch-repo: no packages in $(ARCH_PKG_DIR) -- run 'make arch-pkg' first." >&2; exit 1; }
	cd $(ARCH_PKG_DIR) && rm -f ds4-translator.db* ds4-translator.files* && \
	    repo-add $(ARCH_SIGN_FLAGS) ds4-translator.db.tar.zst *.pkg.tar.zst && \
	    rm ds4-translator.db ds4-translator.files && \
	    cp ds4-translator.db.tar.zst ds4-translator.db && \
	    cp ds4-translator.files.tar.zst ds4-translator.files
	if [ -n "$(ARCH_SIGN_KEY)" ]; then \
	    cd $(ARCH_PKG_DIR) && rm -f ds4-translator.db.sig ds4-translator.files.sig && \
	    cp ds4-translator.db.tar.zst.sig ds4-translator.db.sig && \
	    cp ds4-translator.files.tar.zst.sig ds4-translator.files.sig; \
	fi

# Debian/Ubuntu packages for the release this machine runs (see
# packaging/debian/README.md), built by dpkg-buildpackage from a snapshot of
# the working tree into $(DEB_PKG_DIR)/pool/<suite>/, the layout deb-repo
# expects. Install the build dependencies first with apt-get build-dep (the
# README shows how). Releases whose Qt is older than 6.5 (Ubuntu 24.04) build
# without the UI package:
#   DEB_BUILD_PROFILES=noui make deb-pkg
DEB_PKG_DIR = $(BUILD_DIR)/deb
# The apt suite: the release's codename (trixie, noble, ...).
DEB_SUITE ?= $(shell . /etc/os-release 2>/dev/null && echo "$$VERSION_CODENAME")
# Appended to the Debian revision, so each release's packages have their own
# file names: 0.7.0-1~debian13, 0.7.0-1~ubuntu24.04.
DEB_SUITE_TAG ?= $(shell . /etc/os-release 2>/dev/null && echo "$$ID$$VERSION_ID")
DEB_VERSION = $(PKGVER)-1~$(DEB_SUITE_TAG)
# The changelog entry's date is the commit's, so rebuilding a tag gives the
# same packages.
DEB_DATE := $(shell git log -1 --format=%aD 2>/dev/null || date -R)
DEB_SRC_DIR = $(DEB_PKG_DIR)/src/ds4-translator-$(PKGVER)

deb-pkg:
	@command -v dpkg-buildpackage >/dev/null || { echo "deb-pkg: dpkg-buildpackage not found -- this target needs a Debian-based system (dpkg-dev)." >&2; exit 1; }
	@test -n "$(DEB_SUITE)" -a -n "$(DEB_SUITE_TAG)" || { echo "deb-pkg: set DEB_SUITE and DEB_SUITE_TAG (not found in /etc/os-release)." >&2; exit 1; }
	rm -rf $(DEB_PKG_DIR)/src $(DEB_PKG_DIR)/pool/$(DEB_SUITE)
	$(call pkg_tree,$(DEB_PKG_DIR)/src)
	cp -r packaging/debian $(DEB_SRC_DIR)/debian
	rm -f $(DEB_SRC_DIR)/debian/changelog.in $(DEB_SRC_DIR)/debian/README.md $(DEB_SRC_DIR)/debian/make-repo.sh
	sed -e 's|@VERSION@|$(DEB_VERSION)|' -e 's|@SUITE@|$(DEB_SUITE)|' -e 's|@DATE@|$(DEB_DATE)|' \
	    packaging/debian/changelog.in > $(DEB_SRC_DIR)/debian/changelog
	cd $(DEB_SRC_DIR) && dpkg-buildpackage -b -us -uc
	mkdir -p $(DEB_PKG_DIR)/pool/$(DEB_SUITE)
	mv $(DEB_PKG_DIR)/src/*.deb $(DEB_PKG_DIR)/pool/$(DEB_SUITE)/
	@echo
	@echo "Packages built in $(DEB_PKG_DIR)/pool/$(DEB_SUITE):"
	@ls -1 $(DEB_PKG_DIR)/pool/$(DEB_SUITE)/
	@echo "Install with: sudo apt install ./$(DEB_PKG_DIR)/pool/$(DEB_SUITE)/ds4-translator_*.deb"

# Turns every suite under $(DEB_PKG_DIR)/pool/ into an apt repository
# (dists/<suite>/...) in $(DEB_PKG_DIR), signed with REPO_SIGN_KEY if set.
deb-repo:
	packaging/debian/make-repo.sh $(DEB_PKG_DIR) $(REPO_SIGN_KEY)

# Fedora packages (see packaging/rpm/README.md), built by rpmbuild from a
# snapshot of the working tree into $(RPM_PKG_DIR)/RPMS/. Install the build
# dependencies first with dnf builddep (the README shows how).
RPM_PKG_DIR = $(BUILD_DIR)/rpm
# The %changelog date (the commit's, as for deb-pkg), which rpmbuild also
# uses as SOURCE_DATE_EPOCH.
RPM_DATE := $(shell git log -1 --format=%ad --date=format:'%a %b %d %Y' 2>/dev/null || date +'%a %b %d %Y')

rpm-pkg:
	@command -v rpmbuild >/dev/null || { echo "rpm-pkg: rpmbuild not found -- install rpm-build." >&2; exit 1; }
	rm -rf $(RPM_PKG_DIR)
	$(call pkg_tarball,$(RPM_PKG_DIR)/SOURCES)
	mkdir -p $(RPM_PKG_DIR)/SPECS
	sed -e 's|@PKGVER@|$(PKGVER)|g' -e 's|@DATE@|$(RPM_DATE)|' \
	    packaging/rpm/ds4-translator.spec.in > $(RPM_PKG_DIR)/SPECS/ds4-translator.spec
	rpmbuild -bb --define '_topdir $(abspath $(RPM_PKG_DIR))' $(RPM_PKG_DIR)/SPECS/ds4-translator.spec
	@echo
	@echo "Packages built in $(RPM_PKG_DIR)/RPMS:"
	@ls -1 $(RPM_PKG_DIR)/RPMS/*/*.rpm
	@echo "Install with: sudo dnf install $(RPM_PKG_DIR)/RPMS/*/*.rpm"

# Turns the packages rpm-pkg built into a dnf repository in
# $(RPM_PKG_DIR)/repo, the packages and repodata signed with REPO_SIGN_KEY if
# set.
rpm-repo:
	packaging/rpm/make-repo.sh $(RPM_PKG_DIR) $(RPM_PKG_DIR)/repo $(REPO_SIGN_KEY)


# ------------------------------------------------------------------- tests
# GoogleTest suites under tests/. Everything here runs unprivileged on a
# machine with no controller attached (CI runners included): the suites cover
# the pure logic and the IPC/CLI surface, never real hardware. They are built
# with the same STRICT_WARNINGS as the product so test code is linted too.
TEST_BUILD_DIR = $(BUILD_DIR)/tests
GTEST_CXXFLAGS := $(shell pkg-config --cflags gtest 2>/dev/null)
GTEST_LDFLAGS  := $(shell pkg-config --libs gtest_main 2>/dev/null || echo -lgtest -lgtest_main)
TEST_CXXFLAGS  = -O1 -g $(STRICT_WARNINGS) -std=c++17 -Isrc $(GTEST_CXXFLAGS)
# Narrow the run to matching test names, e.g. GTEST_FILTER='*Sanity*'.
GTEST_FILTER ?= *
GTEST_ARGS    = --gtest_filter='$(GTEST_FILTER)' --gtest_output=xml:$(TEST_BUILD_DIR)/$(notdir $@).xml

# kernel/ds4t-translate.c is the module's own translation, built here as plain
# C so the unit tests can hold it to the daemon's src/translate.cpp.
KTRANSLATE_SRC = kernel/ds4t-translate.c
KTRANSLATE_OBJ = $(TEST_BUILD_DIR)/ds4t-translate.o
KTRANSLATE_OBJ_SAN = $(TEST_BUILD_DIR)/ds4t-translate-san.o
$(KTRANSLATE_OBJ): $(KTRANSLATE_SRC) kernel/ds4t-translate.h
	@mkdir -p $(TEST_BUILD_DIR)
	$(CCACHE) $(CC) -O1 -g $(PRODUCT_WARNINGS) -c -o $@ $<
$(KTRANSLATE_OBJ_SAN): $(KTRANSLATE_SRC) kernel/ds4t-translate.h
	@mkdir -p $(TEST_BUILD_DIR)
	$(CCACHE) $(CC) -O1 -g $(PRODUCT_WARNINGS) -fsanitize=address,undefined -fno-sanitize-recover=undefined -c -o $@ $<

UNIT_TEST_BIN = $(TEST_BUILD_DIR)/unit-tests
UNIT_TEST_SRC = $(wildcard tests/unit/*.cpp)
# hid-unbind-detect.cpp needs write_hid_driver_sysfs from main.cpp; the stub
# stands in so it links without the daemon.
UNIT_LIB_SRC  = src/ipc-client.cpp src/stick-coverage.cpp src/translate.cpp src/calibration.cpp src/pairing.cpp src/fs-util.cpp src/hid-unbind-detect.cpp tests/stubs/hid_driver_sysfs_stub.cpp

$(UNIT_TEST_BIN): $(UNIT_TEST_SRC) $(UNIT_LIB_SRC) $(KTRANSLATE_OBJ) $(wildcard src/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -Ikernel -o $@ $(UNIT_TEST_SRC) $(UNIT_LIB_SRC) $(KTRANSLATE_OBJ) $(GTEST_LDFLAGS) -lpthread

test-unit: $(UNIT_TEST_BIN)
	$(UNIT_TEST_BIN) $(GTEST_ARGS)

# Fake-libusb transport tests; see the rules further down.
USB_TEST_SRC = tests/component/test_usb_transport.cpp tests/stubs/libusb_stub.cpp \
               src/usb-hid-transport.cpp tests/stubs/hid_driver_sysfs_stub.cpp
USB_TEST_BIN = $(TEST_BUILD_DIR)/usb-transport-tests

# Same unit suites under ASan+UBSan: memory/UB bugs in the parsers fail the run.
SAN_TEST_BIN = $(TEST_BUILD_DIR)/unit-tests-san
$(SAN_TEST_BIN): $(UNIT_TEST_SRC) $(UNIT_LIB_SRC) $(KTRANSLATE_OBJ_SAN) $(wildcard src/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -Ikernel -fsanitize=address,undefined -fno-sanitize-recover=undefined \
	    -fno-omit-frame-pointer -o $@ $(UNIT_TEST_SRC) $(UNIT_LIB_SRC) $(KTRANSLATE_OBJ_SAN) $(GTEST_LDFLAGS) -lpthread

test-sanitize: $(SAN_TEST_BIN) $(USB_TEST_BIN)-san
	$(SAN_TEST_BIN) $(GTEST_ARGS)
	$(USB_TEST_BIN)-san $(GTEST_ARGS)

COMPONENT_TEST_BIN = $(TEST_BUILD_DIR)/component-tests
COMPONENT_TEST_SRC = tests/component/test_ipc_transport.cpp tests/component/test_driver_transport.cpp
COMPONENT_LIB_SRC  = src/ipc-client.cpp src/driver-transport.cpp
$(COMPONENT_TEST_BIN): $(COMPONENT_TEST_SRC) $(COMPONENT_LIB_SRC) $(wildcard src/*.h include/uapi/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -o $@ $(COMPONENT_TEST_SRC) $(COMPONENT_LIB_SRC) $(GTEST_LDFLAGS) -lpthread

# udev-spoof.so against a stub libudev (see tests/stubs/libudev_stub.c): the
# shim dlopen()s libudev.so.1, so the stub is put first on LD_LIBRARY_PATH.
SPOOF_STUB_DIR  = $(TEST_BUILD_DIR)/udev-stub
SPOOF_TEST_BIN  = $(TEST_BUILD_DIR)/spoof-tests
$(SPOOF_STUB_DIR)/libudev.so.1: tests/stubs/libudev_stub.c
	@mkdir -p $(SPOOF_STUB_DIR)
	$(CC) -fPIC -shared -Wl,-soname,libudev.so.1 -o $@ $<

$(SPOOF_TEST_BIN): tests/component/test_udev_spoof.cpp $(TARGET_SPOOF)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -o $@ tests/component/test_udev_spoof.cpp \
	    -L$(BUILD_DIR) -l:libudev-sony-spoof.so -Wl,-rpath,$(abspath $(BUILD_DIR)) $(GTEST_LDFLAGS) -lpthread

# usb-hid-transport.cpp against a fake libusb (tests/stubs/libusb_stub.cpp)
# instead of -lusb-1.0. Built three ways: plain, ASan+UBSan and TSan, since the
# bug class it guards (M3: closing a handle under an in-flight transfer) is a
# memory/thread-safety one.
$(USB_TEST_BIN): $(USB_TEST_SRC) $(wildcard src/*.h tests/stubs/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -o $@ $(USB_TEST_SRC) $(GTEST_LDFLAGS) -lpthread
$(USB_TEST_BIN)-san: $(USB_TEST_SRC) $(wildcard src/*.h tests/stubs/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -fsanitize=address,undefined -fno-sanitize-recover=undefined \
	    -fno-omit-frame-pointer -o $@ $(USB_TEST_SRC) $(GTEST_LDFLAGS) -lpthread
$(USB_TEST_BIN)-tsan: $(USB_TEST_SRC) $(wildcard src/*.h tests/stubs/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -fsanitize=thread -o $@ $(USB_TEST_SRC) $(GTEST_LDFLAGS) -lpthread

# The FunctionFS data endpoints (kernel AIO, IN staging, the queued OUT read)
# against pipes standing in for them; the backend is C, so it is compiled on
# its own.
FFS_TEST_BIN = $(TEST_BUILD_DIR)/functionfs-aio-tests
FFS_TEST_OBJ = $(TEST_BUILD_DIR)/functionfs-backend.o
$(FFS_TEST_OBJ): src/functionfs-backend.c $(wildcard src/*.h) kernel/ds4t-translate.h
	@mkdir -p $(TEST_BUILD_DIR)
	$(CCACHE) $(CC) -O1 -g $(PRODUCT_WARNINGS) -c -o $@ $<
$(FFS_TEST_BIN): tests/component/test_functionfs_aio.cpp $(FFS_TEST_OBJ) $(KTRANSLATE_OBJ)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -o $@ $^ $(GTEST_LDFLAGS) -lpthread

test-component: $(COMPONENT_TEST_BIN) $(SPOOF_TEST_BIN) $(SPOOF_STUB_DIR)/libudev.so.1 $(USB_TEST_BIN) $(FFS_TEST_BIN)
	$(COMPONENT_TEST_BIN) $(GTEST_ARGS)
	$(FFS_TEST_BIN) $(GTEST_ARGS)
	LD_LIBRARY_PATH=$(SPOOF_STUB_DIR) $(SPOOF_TEST_BIN) $(GTEST_ARGS)
	$(USB_TEST_BIN) $(GTEST_ARGS)

# Performance budgets on the per-report hot paths; prints measured ns/op.
PERF_TEST_BIN = $(TEST_BUILD_DIR)/perf-tests
$(PERF_TEST_BIN): tests/perf/bench_protocol.cpp src/ipc-client.cpp src/translate.cpp $(KTRANSLATE_OBJ) $(wildcard src/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CXX) $(TEST_CXXFLAGS) -O2 -o $@ tests/perf/bench_protocol.cpp src/ipc-client.cpp src/translate.cpp $(KTRANSLATE_OBJ) $(GTEST_LDFLAGS) -lpthread

test-perf: $(PERF_TEST_BIN)
	$(PERF_TEST_BIN) $(GTEST_ARGS)

# libFuzzer over the text parsers, the uevent reader and the kernel module's
# binary report translation (needs clang). FUZZ_SECONDS bounds each target;
# crashing inputs are left in $(TEST_BUILD_DIR)/fuzz-crashes.
FUZZ_SECONDS ?= 30
FUZZ_TARGETS = parsers uevent kernel_translate
FUZZ_LIB_SRC = src/ipc-client.cpp src/hid-unbind-detect.cpp tests/stubs/hid_driver_sysfs_stub.cpp
FUZZ_SANITIZE = -fsanitize=address,undefined -fno-sanitize-recover=undefined
# ds4t-translate.c is C, so it is built on its own with coverage
# instrumentation (fuzzer-no-link) and linked into every target.
KTRANSLATE_OBJ_FUZZ = $(TEST_BUILD_DIR)/ds4t-translate-fuzz.o
$(KTRANSLATE_OBJ_FUZZ): $(KTRANSLATE_SRC) kernel/ds4t-translate.h
	@mkdir -p $(TEST_BUILD_DIR)
	$(CCACHE) clang -g -O1 -fsanitize=fuzzer-no-link $(FUZZ_SANITIZE) -c -o $@ $<
$(TEST_BUILD_DIR)/fuzz-%: tests/fuzz/fuzz_%.cpp $(FUZZ_LIB_SRC) $(KTRANSLATE_OBJ_FUZZ) $(wildcard src/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	clang++ -g -O1 -std=c++17 -Isrc -Ikernel -fsanitize=fuzzer $(FUZZ_SANITIZE) \
	    -o $@ $< $(FUZZ_LIB_SRC) $(KTRANSLATE_OBJ_FUZZ)

test-fuzz: $(addprefix $(TEST_BUILD_DIR)/fuzz-,$(FUZZ_TARGETS))
	@mkdir -p $(TEST_BUILD_DIR)/fuzz-crashes
	@set -e; for t in $(FUZZ_TARGETS); do \
	    mkdir -p $(TEST_BUILD_DIR)/fuzz-corpus-$$t; \
	    echo "== fuzzing $$t for $(FUZZ_SECONDS)s"; \
	    $(TEST_BUILD_DIR)/fuzz-$$t -max_total_time=$(FUZZ_SECONDS) \
	        -artifact_prefix=$(TEST_BUILD_DIR)/fuzz-crashes/ $(TEST_BUILD_DIR)/fuzz-corpus-$$t; \
	done

# Unit + component transport suites under ThreadSanitizer: guards the shared
# client code against data races (the udev shim and daemon are covered by
# docs/security-findings.md instead).
TSAN_UNIT_BIN = $(TEST_BUILD_DIR)/unit-tests-tsan
$(TSAN_UNIT_BIN): $(UNIT_TEST_SRC) tests/component/test_ipc_transport.cpp $(UNIT_LIB_SRC) $(KTRANSLATE_SRC) $(wildcard src/*.h)
	@mkdir -p $(TEST_BUILD_DIR)
	$(CCACHE) $(CC) -O1 -g $(PRODUCT_WARNINGS) -fsanitize=thread -c -o $(TEST_BUILD_DIR)/ds4t-translate-tsan.o $(KTRANSLATE_SRC)
	$(CXX) $(TEST_CXXFLAGS) -Ikernel -fsanitize=thread -o $@ $(UNIT_TEST_SRC) tests/component/test_ipc_transport.cpp \
	    $(UNIT_LIB_SRC) $(TEST_BUILD_DIR)/ds4t-translate-tsan.o $(GTEST_LDFLAGS) -lpthread

test-tsan: $(TSAN_UNIT_BIN) $(USB_TEST_BIN)-tsan
	$(TSAN_UNIT_BIN) $(GTEST_ARGS)
	$(USB_TEST_BIN)-tsan $(GTEST_ARGS)

# CBMC bounded proofs of kernel/ds4t-translate.c (tests/cbmc): memory safety
# for every input up to the stated bounds, plus functional properties. Needs
# cbmc, goto-cc and goto-instrument; not part of `make test` for that reason.
# Narrow the run with CBMC_PROOFS='crc32 merge_output_spec'.
CBMC_PROOFS ?= $(patsubst tests/cbmc/proof_%.c,%,$(wildcard tests/cbmc/proof_*.c))
test-cbmc:
	@command -v cbmc >/dev/null || { echo "test-cbmc: cbmc not found" >&2; exit 1; }
	CBMC_OUT=$(abspath $(TEST_BUILD_DIR))/cbmc tests/cbmc/run.sh $(CBMC_PROOFS)

# Hardening flags, systemd unit, udev rules, workflows, shell scripts, secrets.
# clang-tidy over the daemon, the way .github/workflows/lint.yml runs it: the
# checks and WarningsAsErrors come from .clang-tidy, so any finding fails.
TIDY_CXXFLAGS = -std=c++17 -Isrc $(UNBIND_CXXFLAGS) $(HIDBPF_CXXFLAGS) -I$(BUILD_DIR)
TIDY_CFLAGS   = -Isrc $(UNBIND_CXXFLAGS)
tidy: $(VERSION_HEADER)
	@command -v clang-tidy >/dev/null || { echo "tidy: clang-tidy not found" >&2; exit 1; }
	set -e; for f in src/*.cpp; do echo "=== $$f"; clang-tidy --quiet "$$f" -- $(TIDY_CXXFLAGS); done
	set -e; for f in src/*.c; do echo "=== $$f"; clang-tidy --quiet "$$f" -- $(TIDY_CFLAGS); done

test-security-static: all
	tests/security/static_checks.sh $(BUILD_DIR)

test-smoke: all
	tests/smoke/smoke.sh $(BUILD_DIR)

# bash/fish/zsh completion scripts against the built ds4-ctl; a shell that is
# not installed is skipped.
test-completion: all
	tests/completion/test_completion.sh $(BUILD_DIR)

# Real daemon + ds4-ctl against a scratch dir (see paths.h); skips itself if a
# production daemon is running on this machine.
test-integration: all
	tests/integration/test_daemon_ctl.sh $(BUILD_DIR)
	tests/integration/test_daemon_security.sh $(BUILD_DIR)

# The hwtest runner (tools/hwtest) is Python: its tests need neither hardware
# nor root. Lint it with `ruff check tools/hwtest tests/hwtest`.
test-hwtest:
	python3 -m unittest discover -s tests/hwtest

test: test-unit test-component test-smoke test-completion test-integration test-security-static test-hwtest

# Mirrors install: removes the UI too. uninstall-cli leaves it in place.
uninstall: uninstall-ui uninstall-cli

uninstall-cli:
	systemctl disable --now ds4-translator.service || true
	rm -f $(DESTDIR)$(BINDIR)/$(notdir $(TARGET_DAEMON))
	rm -f $(DESTDIR)$(BINDIR)/$(notdir $(TARGET_CTL))
	rm -f $(DESTDIR)$(LIBDIR)/$(notdir $(TARGET_SPOOF))
	rm -f $(DESTDIR)$(LIB32DIR)/$(notdir $(TARGET_SPOOF32))
	rm -f $(DESTDIR)$(BINDIR)/rebind-unbound-controllers.sh
	rm -f $(DESTDIR)$(SYSTEMDDIR)/ds4-translator.service
	rm -f $(DESTDIR)$(UDEVRULESDIR)/72-ds4-translator-hide.rules
	rm -f $(DESTDIR)/usr/share/man/man1/ds4-ctl.1
	rm -f $(DESTDIR)/usr/share/bash-completion/completions/ds4-ctl
	rm -f $(DESTDIR)/usr/share/fish/vendor_completions.d/ds4-ctl.fish
	rm -f $(DESTDIR)/usr/share/zsh/site-functions/_ds4-ctl
	rm -f $(DESTDIR)/usr/lib/sysusers.d/ds4-translator.conf
	rm -f $(DESTDIR)$(HIDBPF_INSTALL_PATH)
	udevadm control --reload-rules
	udevadm trigger
	systemctl daemon-reload

.PHONY: FORCE all debug clean install install-cli stage-cli uninstall uninstall-cli \
        ui install-ui stage-ui uninstall-ui install-ui-user uninstall-ui-user arch-pkg arch-repo \
        deb-pkg deb-repo rpm-pkg rpm-repo \
        kernel kernel-check kernel-lint kernel-test kernel-test-debug stage-dkms tidy lint \
        test test-unit test-perf test-fuzz test-component test-smoke test-completion test-integration test-sanitize test-tsan test-cbmc test-security-static test-hwtest
