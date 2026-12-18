#!/usr/bin/env bash
# Stand-ins for Android shell utilities. Never contacts a pool.
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
cp start.sh "$tmp/"
cd "$tmp"
cat >getprop <<'SCRIPT'
#!/bin/sh
case "$1" in
  ro.build.version.sdk) echo 28;;
  ro.product.cpu.abilist) echo armeabi-v7a,armeabi;;
esac
SCRIPT
printf '#!/bin/sh\necho "Features : $FEATURES"\n' >grep
for t in neon crypto; do
  printf '#!/bin/sh\necho "mock-%s $*"\n' "$t" > "verus-$t"
done
chmod +x getprop grep
sha256sum verus-neon verus-crypto > SHA256SUMS
export PATH="$tmp:$PATH" FEATURES="neon vfpv4"
sh start.sh --self-test | /usr/bin/grep -q 'mock-neon --self-test'
export FEATURES="neon vfpv4 aes pmull"
for value in "" 0 0.01 5 99.99; do
    result=$(printf 'pool.test\n1234\ntest.worker\n\n%s\nSTART\n' "$value" | sh start.sh)
    [[ "$result" == *"mock-crypto pool.test 1234 test.worker 1 ${value:-2}"* ]]
done
result=$(printf 'pool.test\n1234\ntest.worker\n1\n100.0\nSTART\n' | sh start.sh)
[[ "$result" == *'Cancelled.'* ]]
result=$(printf 'pool.test\n1234\ntest.worker\n1\n100\nDONATE\nSTART\n' | sh start.sh)
[[ "$result" == *'test.worker 1 100'* ]]
result=$(printf 'pool.test\n1234\ntest.worker\n1\n2\n\n' | sh start.sh)
[[ "$result" == *'Cancelled.'* ]]
if FEATURES=none sh start.sh --self-test; then exit 1; fi
echo tamper >> verus-neon
if sh start.sh --self-test 2>/dev/null; then exit 1; fi
echo 'PASS  target selection, consent, default threads and tamper rejection'
