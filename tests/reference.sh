#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
work=$(mktemp -d)
trap 'rm -rf -- "$work"' EXIT
cp vector.cpp "$work/"
git clone --quiet https://github.com/VerusCoin/verushash-node.git "$work/ref"
cd "$work/ref"
git checkout -q 93d6775bd28b4bc9ff2008925344b7fc96da97df
flags=(-O2 -fno-strict-aliasing -msse4.2 -maes -mpclmul -DENABLE_VERUS_ISA -Ishims -I.)
gcc "${flags[@]}" -c crypto/*.c
g++ "${flags[@]}" -std=c++17 ../vector.cpp crypto/*.cpp *.o -lsodium -o ../reference
../reference
