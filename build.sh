#!/bin/sh
cd "$(dirname "$0")" || exit 1
obj="$(mktemp "${TMPDIR:-/tmp}/projectvice-box2d.XXXXXX")" || exit 1
trap 'rm -f "$obj"' EXIT HUP INT TERM
cc -std=c17 -O2 -DNDEBUG -ffunction-sections -fdata-sections -Ivendor/box2d/include -Ivendor/box2d/src -c vendor/box2d/src/distance.c -o "$obj" || exit 1
output=ProjectVice
set --
if [ "${TRACY:-0}" = 1 ]; then
 output=ProjectVice-tracy
 set -- -DTRACY_ENABLE -DTRACY_ONLY_LOCALHOST -DTRACY_NO_BROADCAST vendor/tracy/public/TracyClient.cpp -pthread -ldl
fi
g++ -std=c++20 -Wall -Wextra -Wpedantic -O2 -fno-fast-math -Ivendor/box2d/include -Ivendor/clipper2/include -static-libstdc++ -static-libgcc src/main.cpp "$obj" "$@" -Llib -Wl,--gc-sections,--disable-new-dtags,-rpath,'$ORIGIN/lib' -l:libSDL2-2.0.so.0 -o "$output" || exit 1
