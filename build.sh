#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")"
export LC_ALL=C
root=$PWD
ndk=$(realpath "${ANDROID_NDK_HOME:?Set ANDROID_NDK_HOME to Android NDK r26d}")
grep -qx 'Pkg.Revision = 26.3.11579264' "$ndk/source.properties"
bin=$ndk/toolchains/llvm/prebuilt/linux-x86_64/bin
version=$(cat VERSION)
[[ $version =~ ^[0-9]+\.[0-9]+\.[0-9]+(-rc\.[0-9]+)?$ ]]
mkdir -p build
build_target() (
  target=$1
  case $target in
    neon) api=22; cpu=(-mcpu=cortex-a7 -mfpu=neon-vfpv4 -marm);;
    crypto) api=22; cpu=(-march=armv8-a+crypto -mfpu=crypto-neon-fp-armv8);;
    *) exit 2;;
  esac
  tmp=$(mktemp -d "$root/build/obj.XXXXXXXX")
  trap 'rm -rf -- "$tmp"' EXIT
  cd "$tmp"
  flags=(--target=armv7a-linux-androideabi$api "${cpu[@]}" -O3 -fPIE -ffunction-sections
    -fdata-sections -fno-strict-aliasing -flax-vector-conversions=all -fstack-protector-strong
    -D_FORTIFY_SOURCE=2 -ffile-prefix-map="$root"=. -ffile-prefix-map="$ndk"=ndk
    -I"$root/src/hash" -I"$root/vendor/jansson" -DHAVE_CONFIG_H=1)
  "$bin/clang" "${flags[@]}" -c "$root"/vendor/jansson/*.c "$root/src/hash/haraka.c"
  "$bin/clang++" "${flags[@]}" -std=c++17 -fno-exceptions -fno-rtti \
    -DAPP_VERSION="\"$version\"" -DAPP_TARGET="\"$target\"" -c "$root/src/hash/clhash.cpp" "$root/src/miner.cpp"
  "$bin/clang++" "${flags[@]}" -static-libstdc++ -pie -Wl,--hash-style=sysv -Wl,-z,relro,-z,now,--gc-sections,--build-id=sha1 \
    *.o -o program
  "$bin/llvm-strip" -o "$root/build/verus-$target" program
  "$bin/llvm-readelf" -h program | grep -E 'Class:|Machine:'
)
build_target neon
build_target crypto
(cd build && sha256sum verus-neon verus-crypto > SHA256SUMS && cat SHA256SUMS)
