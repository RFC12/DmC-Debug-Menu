#!/bin/sh
# Needs mingw-w64 (i686). Builds DmC-Debug-Menu.asi in the repository root.
set -e
cd "$(dirname "$0")/src"
i686-w64-mingw32-windres recursos.rc -O coff -o recursos.o
i686-w64-mingw32-gcc -O2 -shared -static -static-libgcc -s -o ../DmC-Debug-Menu.asi menu.c recursos.o -lgdi32 -luser32 -ladvapi32
rm recursos.o
