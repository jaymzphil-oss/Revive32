#!/system/bin/sh
# Run from the extracted directory, with binaries in build/ or alongside this file.
set -eu
case "$0" in */*) cd "${0%/*}";; esac
[ ! -d build ] || cd build
sdk=$(getprop ro.build.version.sdk)
case "$sdk" in ''|*[!0-9]*) echo "Use this launcher on Android." >&2; exit 1;; esac
[ "$sdk" -ge 22 ] || { echo "Android API 22 or newer required."; exit 1; }
case "$(getprop ro.product.cpu.abilist)" in
  *armeabi-v7a*) ;;
  *) echo "Device does not advertise 32-bit ARM apps."; exit 1;;
esac
features=$(grep -i -m 1 '^Features' /proc/cpuinfo 2>/dev/null || true)
case " $features " in *" neon "*) ;; *) echo "Cannot verify ARM NEON."; exit 1;; esac
target=neon
case " $features " in *" aes "*) case " $features " in *" pmull "*) target=crypto;; esac;; esac
if [ "$target" = neon ]; then
  case " $features " in *" vfpv4 "*) ;; *) echo "Cannot verify VFPv4."; exit 1;; esac
fi
echo "Selected verus-$target for Android API $sdk"
if command -v sha256sum >/dev/null 2>&1; then
  sha256sum -c SHA256SUMS || { echo "Integrity check failed. Stop and download again."; exit 1; }
elif [ "${ADB_READBACK_VERIFIED:-}" = yes ]; then
  echo "ADB host verified the files by reading them back."
else
  echo "Missing sha256sum. Use the computer launcher to verify the transfer."
  exit 1
fi
chmod 700 "./verus-$target"
"./verus-$target" --self-test
[ "${1:-}" != --self-test ] || exit 0
echo "Only mine on authorized devices. This uses electricity and generates heat."
echo "Plain TCP. Enter a public payout address only. Never enter a key or seed."
printf 'Pool hostname (no scheme or port): '
read -r host
printf 'TCP port: '
read -r port
printf 'Public payout address.worker: '
read -r account
printf 'Threads 1-4 [1]: '
read -r threads
echo "Developer donation defaults to 2% of hashing work on this pool."
echo "Recipient RYJn3QtK5k9hL6mTwaV15gFBg2tdvSjQXE"
printf 'Donation percent 0-100 (0 disables, Enter selects 2): '
read -r amount
amount=${amount:-2}
"./verus-$target" --donation-info "$amount"
case "$amount" in
  100|100.0|100.00)
    printf 'You will receive no mining work. Type DONATE to confirm: '
    read -r confirm
    [ "$confirm" = DONATE ] || { echo "Cancelled."; exit 0; };;
esac
printf 'Type START to mine or press Enter to cancel: '
read -r consent
[ "$consent" = START ] || { echo "Cancelled."; exit 0; }
echo "Press Ctrl+C to stop."
exec "./verus-$target" "$host" "$port" "$account" "${threads:-1}" "$amount"
