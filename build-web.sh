#!/bin/sh
set -eu
mkdir -p docs
clang --target=wasm32 -I. -std=c99 -O3 -nostdlib -ffreestanding -c src/web.c -o web.o
wasm-ld --no-entry --export=search --export=parent --export=visited --export=wall web.o -o docs/navgrid.wasm
rm web.o
