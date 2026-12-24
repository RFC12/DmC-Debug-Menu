#!/bin/sh
# Needs mingw-w64 (i686). Put Ultimate ASI Loader's 32-bit dinput8.dll in build/ to build the installer too.
set -e
cd "$(dirname "$0")"; mkdir -p build
CC=i686-w64-mingw32-gcc; RC=i686-w64-mingw32-windres
(cd src && $RC recursos.rc -O coff -o ../build/menu.o)
$CC -O2 -fno-strict-aliasing -shared -static -static-libgcc -s -o build/DmC-Debug-Menu.asi src/menu.c build/menu.o -lgdi32 -luser32 -ladvapi32
[ -f build/dinput8.dll ] || exit 0
(cd installer && $RC setup.rc -O coff -o ../build/setup.o)
$CC -O2 -municode -mwindows -static -s -o build/DmC-Debug-Menu-Setup.exe installer/setup.c build/setup.o -lcomctl32 -lole32 -luuid -lshell32 -lversion -ladvapi32
