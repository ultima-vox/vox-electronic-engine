#!/bin/bash
# Sandbox build-environment restore for vox-electronic-engine (validated 2026-11-27/29).
# Idempotent: safe to re-run after a sandbox reset (~2 min warm). The host image has
# no X11/ALSA/freetype/fontconfig/pkg-config dev packages and no working apt; JUCE is
# fetched at the pinned 9.0.1 SHA and the Linux deps are built from GitHub sources.
set -e
export PATH="$HOME/.local/bin:$PATH"
mkdir -p "$HOME/.local/bin" /tmp/xenv/lib/pkgconfig /tmp/xsrc /tmp/xenv/include/X11/extensions

command -v cmake >/dev/null 2>&1 || pip3 install --break-system-packages -q cmake ninja meson
command -v meson >/dev/null 2>&1 || pip3 install --break-system-packages -q meson

# --- pkg-config shim ---------------------------------------------------------
if [ ! -x "$HOME/.local/bin/pkg-config" ]; then
cat > "$HOME/.local/bin/pkg-config" <<'EOF'
#!/usr/bin/env python3
# Minimal pkg-config shim: serves hand-authored .pc files under
# /tmp/xenv/lib/pkgconfig. Multi-package flags accumulate; version checks
# handled; dependent archives kept BEFORE their dependencies (GNU ld
# single-pass archive scan).
import sys, os, configparser
PCDIR = "/tmp/xenv/lib/pkgconfig"
def parse_pc(p):
    path = os.path.join(PCDIR, p + ".pc")
    if not os.path.exists(path):
        sys.exit(1)
    c = configparser.ConfigParser(strict=False)
    c.read_string("[top]\n" + open(path).read())
    fields = {}
    for k, v in c["top"].items():
        v = v.strip()
        v = v.replace("${includedir}", "/tmp/xenv/include")
        v = v.replace("${libdir}", "/tmp/xenv/lib")
        v = v.replace("${exec_prefix}", "/tmp/xenv")
        v = v.replace("${prefix}", "/tmp/xenv")
        fields[k.strip().lower()] = v
    return fields
def main():
    args = sys.argv[1:]
    cleaned = []
    skip = False
    for a in args:
        if skip:
            skip = False
            continue
        if a in ("--atleast-pkgconfig-version", "--atleast-version",
                 "--max-version", "--exact-version"):
            skip = True
            continue
        if a.startswith(("--atleast-version=", "--atleast-pkgconfig-version=",
                         "--max-version=", "--exact-version=")):
            continue
        cleaned.append(a)
    args = cleaned
    pkgs = [a for a in args if not a.startswith("-") and "=" not in a]
    flags_only = [a for a in args if a.startswith("--")]
    parsed = [parse_pc(p) for p in pkgs]
    out = []
    def add(s, keep_last=False):
        for tok in s.split():
            if keep_last and tok in out:
                out.remove(tok)
            if tok not in out:
                out.append(tok)
    for f in flags_only:
        if f == "--exists":
            pass
        elif f in ("--cflags", "--cflags-only-I"):
            for pc in parsed:
                add(pc.get("cflags", ""))
        elif f == "--cflags-only-other":
            pass
        elif f in ("--libs", "--libs-only-L", "--libs-only-l"):
            for pc in parsed:
                add(pc.get("libs", ""), keep_last=True)
        elif f == "--libs-only-other":
            pass
        elif f == "--modversion":
            add(" ".join(pc.get("version", "1.0") for pc in parsed))
        elif f == "--version":
            out.append("0.29.2")
        elif f.startswith("--variable="):
            var = f.split("=", 1)[1].lower()
            for pc in parsed:
                add(pc.get(var, ""))
        elif f in ("--print-errors", "--silence-errors", "--errors",
                   "--short-errors", "--keep-system-cflags",
                   "--keep-system-libs", "--list-all", "--validate",
                   "--define-variable", "--ignore-errors"):
            pass
    print(" ".join(out).strip())
if __name__ == "__main__":
    main()
EOF
chmod +x "$HOME/.local/bin/pkg-config"
fi

# --- gperf (fontconfig meson needs it; no distro package available) ----------
if [ ! -x "$HOME/.local/bin/gperf" ]; then
  [ -d /tmp/xsrc/gnu_gperf ] || git clone -q --depth 1 https://github.com/gitGNU/gnu_gperf.git /tmp/xsrc/gnu_gperf
  mkdir -p /tmp/xenv/bin
  (cd /tmp/xsrc/gnu_gperf/src && cat > config.h <<'EOF'
#define PACKAGE "gperf"
#define PACKAGE_VERSION "3.1"
#define VERSION "3.1"
#define STDC_HEADERS 1
#define HAVE_MEMSET 1
#define HAVE_STRLEN 1
#define HAVE_STRCMP 1
#define HAVE_STRCHR 1
#define HAVE_MALLOC 1
#define HAVE_REALLOC 1
#define HAVE_EXIT 1
#define RETSIGTYPE void
EOF
  g++ -O2 -std=c++17 -I. -I../lib -DHAVE_CONFIG_H -o /tmp/xenv/bin/gperf version.cc positions.cc options.cc keyword.cc keyword-list.cc input.cc bool-array.cc hash-table.cc search.cc output.cc main.cc ../lib/getline.cc ../lib/hash.cc ../lib/getopt.c ../lib/getopt1.c)
  cp /tmp/xenv/bin/gperf "$HOME/.local/bin/gperf"
fi

# --- JUCE 9.0.1 shallow clone + Linux-off patches (pinned SHA e18f7f50...) ---
if [ ! -d /tmp/juce-shallow/modules ]; then
  git clone -q --depth 1 --branch 9.0.1 https://github.com/juce-framework/JUCE.git /tmp/juce-shallow
fi
J=/tmp/juce-shallow/modules
sed -i '169s/JUCE_ALSA 1/JUCE_ALSA 0/' $J/juce_audio_devices/juce_audio_devices.h
sed -i -e '88s/JUCE_USE_XRANDR 1/JUCE_USE_XRANDR 0/' -e '99s/JUCE_USE_XINERAMA 1/JUCE_USE_XINERAMA 0/' \
       -e '107s/JUCE_USE_XSHM 1/JUCE_USE_XSHM 0/' -e '122s/JUCE_USE_XCURSOR 1/JUCE_USE_XCURSOR 0/' \
       -e '132s/JUCE_USE_XINPUT 1/JUCE_USE_XINPUT 0/' $J/juce_gui_basics/juce_gui_basics.h
sed -i '152s/#define JUCE_USE_CURL 1/#define JUCE_USE_CURL 0/' $J/juce_core/juce_core.h

# --- X11 headers (compile-time only; JUCE dlopens the libraries at runtime) --
[ -d /tmp/xsrc/x11proto ]  || git clone -q --depth 1 https://github.com/freedesktop-unofficial-mirror/xorg__proto__x11proto.git /tmp/xsrc/x11proto
[ -d /tmp/xsrc/xorgproto ] || git clone -q --depth 1 https://github.com/Unilang/xorg-xorgproto.git /tmp/xsrc/xorgproto
[ -d /tmp/xsrc/libX11 ]    || git clone -q --depth 1 https://github.com/freedesktop-unofficial-mirror/xorg__lib__libX11.git /tmp/xsrc/libX11
for f in X.h Xatom.h Xdefs.h Xfuncproto.h Xmd.h Xosdefs.h Xthreads.h keysym.h keysymdef.h XF86keysym.h DECkeysym.h HPkeysym.h Sunkeysym.h ap_keysym.h Xalloca.h Xarch.h Xfuncs.h Xos.h; do
  [ -f /tmp/xenv/include/X11/$f ] && continue
  src=/tmp/xsrc/x11proto/$f; [ -f "$src" ] || src=/tmp/xsrc/xorgproto/include/X11/$f
  cp "$src" /tmp/xenv/include/X11/$f
done
[ -f /tmp/xenv/include/X11/Xpoll.h ] || { cp /tmp/xsrc/x11proto/Xpoll.h.in /tmp/xenv/include/X11/Xpoll.h; sed -i 's/@USE_POLL@/1/g' /tmp/xenv/include/X11/Xpoll.h; }
if grep -q "@" /tmp/xenv/include/X11/Xfuncproto.h 2>/dev/null; then sed -i 's/@NARROWPROTO@//; s/@FUNCPROTO@//' /tmp/xenv/include/X11/Xfuncproto.h; fi
for f in Xlib.h Xresource.h Xutil.h XKBlib.h cursorfont.h Xcms.h Xlocale.h Xregion.h ImUtil.h Xlibint.h Xlib-xcb.h; do
  [ -f /tmp/xenv/include/X11/$f ] || cp /tmp/xsrc/libX11/include/X11/$f /tmp/xenv/include/X11/$f
done
[ -f /tmp/xenv/include/X11/XlibConf.h ] || cp /tmp/xsrc/libX11/include/X11/XlibConf.h.in /tmp/xenv/include/X11/XlibConf.h
cp -n /tmp/xsrc/xorgproto/include/X11/extensions/*.h /tmp/xenv/include/X11/extensions/ 2>/dev/null || true
cat > /tmp/xtest.c <<'EOF'
#include <X11/Xlib.h>
#include <X11/Xutil.h>
#include <X11/Xresource.h>
#include <X11/XKBlib.h>
#include <X11/cursorfont.h>
#include <X11/Xatom.h>
#include <X11/Xlocale.h>
int main(void){Display* d=0;(void)d;return 0;}
EOF
gcc -fsyntax-only -I/tmp/xenv/include /tmp/xtest.c

# --- static PIC libs (plugins link these into .so; must be -fPIC) ------------
[ -d /tmp/xsrc/expat ]      || git clone -q --depth 1 --branch R_2_6_4    https://github.com/libexpat/libexpat.git     /tmp/xsrc/expat
[ -d /tmp/xsrc/freetype ]   || git clone -q --depth 1 --branch VER-2-13-3 https://github.com/freetype/freetype.git   /tmp/xsrc/freetype
[ -d /tmp/xsrc/fontconfig ] || git clone -q --depth 1 --branch 2.15.0     https://github.com/fontconfig/fontconfig.git /tmp/xsrc/fontconfig
if [ ! -f /tmp/xenv/lib/libexpat.a ]; then
  cmake -S /tmp/xsrc/expat/expat -B /tmp/xsrc/expat-build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DEXPAT_BUILD_DOCS=OFF \
    -DEXPAT_BUILD_TESTS=OFF -DEXPAT_BUILD_TOOLS=OFF -DCMAKE_INSTALL_PREFIX=/tmp/xenv > /dev/null
  ninja -C /tmp/xsrc/expat-build install > /dev/null
fi
if [ ! -f /tmp/xenv/lib/libfreetype.a ]; then
  cmake -S /tmp/xsrc/freetype -B /tmp/xsrc/freetype-build -G Ninja -DCMAKE_BUILD_TYPE=Release \
    -DBUILD_SHARED_LIBS=OFF -DCMAKE_POSITION_INDEPENDENT_CODE=ON -DFT_DISABLE_ZLIB=TRUE \
    -DFT_DISABLE_BZIP2=TRUE -DFT_DISABLE_PNG=TRUE -DFT_DISABLE_HARFBUZZ=TRUE \
    -DFT_DISABLE_BROTLI=TRUE -DCMAKE_INSTALL_PREFIX=/tmp/xenv > /dev/null
  ninja -C /tmp/xsrc/freetype-build install > /dev/null
fi
cat > /tmp/xenv/lib/pkgconfig/fontconfig.pc <<'EOF'
prefix=/tmp/xenv
Name: fontconfig
Description: fontconfig (sandbox static)
Version: 2.15.0
Cflags: -I/tmp/xenv/include
Libs: -L/tmp/xenv/lib -lfontconfig -lexpat -lfreetype
EOF
cat > /tmp/xenv/lib/pkgconfig/alsa.pc <<'EOF'
prefix=/tmp/xenv
Name: alsa
Description: ALSA stub (sandbox, JUCE_ALSA=0)
Version: 1.2.0
Libs:
Cflags:
EOF
if [ ! -f /tmp/xenv/lib/libfontconfig.a ]; then
  rm -rf /tmp/xsrc/fc-build
  LIBRARY_PATH=/tmp/xenv/lib meson setup /tmp/xsrc/fc-build /tmp/xsrc/fontconfig \
    --default-library static --buildtype release -Dprefix=/tmp/xenv -Ddoc=disabled \
    -Dtests=disabled -Dnls=disabled -Dcache-build=disabled > /tmp/fc-cfg.log 2>&1
  meson compile -C /tmp/xsrc/fc-build > /tmp/fc-build.log 2>&1
  meson install -C /tmp/xsrc/fc-build > /tmp/fc-install.log 2>&1
  cp "$(find /tmp/xenv -name libfontconfig.a | head -1)" /tmp/xenv/lib/
fi

pkg-config --exists fontconfig alsa freetype2 expat
echo SANDBOX-ENV-OK
