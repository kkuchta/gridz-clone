#!/usr/bin/env bash
# Builds qemu-system-ppc 10.0.13 into harness/work/qemu/ with qemu-deterministic-input.patch:
#
# 1. ui/input.c: stock QEMU drops input sent while the VM is paused. The harness
#    pauses the guest on every 60 Hz tick and injects that tick's input while it is
#    paused, so each input lands at an exact instruction count.
# 2. accel/tcg/icount-common.c: under record/replay with -icount sleep=off, stock
#    QEMU never delivers queued input or disk events to the guest.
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
cd "$src"
[ -f build/build.ninja ] || ./configure --target-list=ppc-softmmu --prefix="$prefix" \
  --disable-docs --disable-werror --disable-gtk --disable-sdl --disable-opengl --enable-vnc --enable-pixman
make -j"$(nproc)" >/dev/null
make install >/dev/null
echo "Patched QEMU: $prefix/bin/qemu-system-ppc"
