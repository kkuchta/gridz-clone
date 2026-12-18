#!/usr/bin/env bash
# Builds qemu-system-ppc 10.0.13 into harness/work/qemu/ with qemu-deterministic-input.patch:
#
# 1. ui/input.c: stock QEMU drops input sent while the VM is paused. The harness
#    pauses the guest on every 60 Hz tick and injects that tick's input while it is
#    paused, so each input lands at an exact instruction count.
# 2. accel/tcg/icount-common.c: under record/replay with -icount sleep=off, stock
#    QEMU never delivers queued input or disk events to the guest.
#
# With qemu-960x720.patch and a one-word change to the Mac OS video driver
# (qemu_vga.ndrv), a machine started with -g 960x720 offers 960x720, the size of
# Gridz's screen mode 6. Stock QEMU's EDID can't name 960x720 and the driver's mode
# tables lack it, so the driver's unused 640x350 slot becomes 960x720, and QEMU sets
# that slot's EDID bit only for -g 960x720. Other machines see no change.
set -euo pipefail
here="$(cd "$(dirname "$0")" && pwd)"
ver=10.0.13
src="$here/work/qemu-src"
prefix="$here/work/qemu"
mkdir -p "$here/work"
if [ ! -f "$src/.harness-patched" ]; then
  [ -f "$here/work/qemu-$ver.tar.xz" ] || curl -sSL -o "$here/work/qemu-$ver.tar.xz" "https://download.qemu.org/qemu-$ver.tar.xz"
  rm -rf "$src" && mkdir -p "$src"
  tar -xJf "$here/work/qemu-$ver.tar.xz" -C "$src" --strip-components=1
  patch -d "$src" -p1 < "$here/qemu-deterministic-input.patch"
  touch "$src/.harness-patched"
fi
if [ ! -f "$src/.harness-patched-960" ]; then
  patch -d "$src" -p1 < "$here/qemu-960x720.patch"
  touch "$src/.harness-patched-960"
fi
cd "$src"
[ -f build/build.ninja ] || ./configure --target-list=ppc-softmmu --prefix="$prefix" \
  --disable-docs --disable-werror --disable-gtk --disable-sdl --disable-opengl --enable-vnc --enable-pixman
make -j"$(nproc)" >/dev/null
make install >/dev/null
python3 - "$prefix/share/qemu/qemu_vga.ndrv" <<'PY'
import struct, sys
p = sys.argv[1]
d = bytearray(open(p, "rb").read())
old, new = struct.pack(">II", 640, 350), struct.pack(">II", 960, 720)
if d[0x41dc:0x41e4] == old:
    d[0x41dc:0x41e4] = new
    open(p, "wb").write(d)
elif d[0x41dc:0x41e4] != new:
    sys.exit("qemu_vga.ndrv: no 640x350 mode at 0x41dc to replace")
PY
echo "Patched QEMU: $prefix/bin/qemu-system-ppc"
