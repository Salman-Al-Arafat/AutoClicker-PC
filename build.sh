#!/bin/sh
# Build AutoClicker.exe with MinGW-w64.
# Requires autoclicker.ico and the Inter TTFs in src/ (see README.md).
set -e
cd "$(dirname "$0")/src"
x86_64-w64-mingw32-windres autoclicker.rc -O coff -o autoclicker_res.o
x86_64-w64-mingw32-gcc -O2 -Wall -Wextra -mwindows -static -o ../AutoClicker.exe \
  autoclicker.c autoclicker_res.o \
  -luser32 -lgdi32 -lcomctl32 -lcomdlg32 -lgdiplus -lshell32 -lm
echo "Built ../AutoClicker.exe"
