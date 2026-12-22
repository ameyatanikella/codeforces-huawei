#!/bin/bash
# x86.sh SRC OUT : build the AVX2 path with clang for x86 (runs through Rosetta)
clang++ -arch x86_64 -mavx2 -mbmi -mbmi2 -mlzcnt -mpopcnt -ffp-contract=off -O2 -std=c++20 -D__builtin_ia32_gathersiv8si=__builtin_ia32_gatherd_d256 -Wno-psabi $1 -o $2 2>&1 | grep -E " error" | head -5
