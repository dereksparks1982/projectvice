#!/bin/sh
cd "$(dirname "$0")" || exit 1
g++ -std=c++20 -Wall -Wextra -Wpedantic -O2 -fno-fast-math -static-libstdc++ -static-libgcc src/main.cpp -Llib -Wl,--disable-new-dtags,-rpath,'$ORIGIN/lib' -l:libSDL2-2.0.so.0 -o ProjectVice || exit 1
