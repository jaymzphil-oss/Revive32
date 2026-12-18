# Revive32

**Native VerusHash 2.3 mining for Android devices that can run 32-bit ARM apps.**

The project is the 32-bit port. The Fire Sticks are two devices we used to prove it works on a live pool.

[Download the Android ZIP](https://github.com/jaymzphil-oss/Revive32/releases/download/v0.1.0-rc.4/Revive32-0.1.0-rc.4-android.zip) · [Verify with SHA256SUMS](https://github.com/jaymzphil-oss/Revive32/releases/download/v0.1.0-rc.4/SHA256SUMS) · [Android setup](#android-phone-or-an-existing-termux-installation) · [Fire Stick setup](#fire-tv-stick-from-a-computer) · [All release files](https://github.com/jaymzphil-oss/Revive32/releases/tag/v0.1.0-rc.4)

**Tested from Linux:** Fire TV Stick AFTT and Fire TV Stick Lite AFTSS. Both got shares accepted by the Verus pool. Windows and macOS setup have not been verified end to end.

**Also mined on older phones during development:** Astra’s notes record accepted shares from three phones on earlier builds: 77 on an A571VL (Android 5.1.1), 12 on a Galaxy Core Prime (Android 4.4.4), and 2 on a 4060W (Android 6.0.1). The A571VL also restarted mining and SSH through Termux:Boot in a separate reboot test. The Core Prime needed a separate KitKat app that isn’t included. These are historical runs, not rc.4 phone tests. [See the device results](docs/testing.md#earlier-android-phone-runs).

![Revive32: 32-bit ARM](brand/revive32.png)

The unchanged binaries identify themselves as `VerusHash ARM32` and keep their original executable names, `verus-neon` and `verus-crypto`.

**VerusHash 2.3 for 32-bit Android and Fire TV Stick**

## What the 32-bit port does

- **Two native 32-bit builds.** One uses NEON on eligible older processors without hardware crypto instructions; the other uses AES and PMULL when the processor exposes both. Neither executable needs a 64-bit Android operating system.
- **One launcher, based on CPU features.** The launcher checks what the operating system and processor support and selects the appropriate build. The package runs in the foreground, with no root, app installation, or boot service required.
- **Reproducible executables.** A clean rebuild matched both release binaries byte for byte. The source, build instructions, and [upstream attribution](docs/provenance.md) are available.

**Prerelease · v0.1.0-rc.4**

Start with [Fire TV from a computer](#fire-tv-stick-from-a-computer) or [Android with Termux](#android-phone-or-an-existing-termux-installation) after checking the [requirements](#before-you-start). The ZIP includes both binaries and launchers. No root, automatic startup, telemetry or background updater. The PC launcher was tested end to end from Linux on both Fire TV models below, with existing ADB authorization. Windows/macOS and first-time ADB authorization were not verified. Some phones that advertise 32-bit apps can still be rejected if their kernel does not expose the expected NEON flags; do not bypass this check.

**2% developer donation by default.** Enter `0` to disable it, or choose 0–100% in steps of 0.01%. The miner assigns the selected share of hash work to `RYJn3QtK5k9hL6mTwaV15gFBg2tdvSjQXE` on your pool. At 100% your account receives no work. Actual pool rewards vary. [How it works and how to opt out](docs/fee.md).

> Mining uses electricity, produces heat and can reduce device life. Use only equipment and networks you have permission to use. Start with one thread, keep the device ventilated and stop if it overheats, throttles, freezes or reboots. This build does not automatically stop at a temperature limit. Earnings may be less than electricity costs.

## Pick your device

| Device | System | Selected executable | Evidence |
|---|---|---|---|
| Fire TV Stick AFTT, Cortex-A7 | Fire OS, API 22, 32-bit | verus-neon | Offline self-test passed and the live Verus pool accepted a share |
| Fire TV Stick Lite AFTSS, Cortex-A53 | API 28, 32-bit userspace | verus-crypto | Offline self-test passed and the live Verus pool accepted a share |
| Other ARM Android phones or TV devices | API 22+, armeabi-v7a | Automatic selection | Experimental, test first |

The launcher checks for NEON and either VFPv4 or AES plus PMULL. Both files are ELF32. A 64-bit processor can run the crypto variant when its OS supports 32-bit apps and exposes the instructions. ARM64-only Android, x86, non-NEON ARM, desktop Linux, iOS and non-Android Fire TV systems are outside this release. There is no APK.

## Before you start

1. Get a **public receiving address** for VRSC from your own wallet. Never enter a seed phrase, private key, exchange password or pool dashboard password.
2. Ask your pool for its VerusHash 2.3 **plain TCP** host and port. This client supports IPv4, a four-byte subscription prefix, `mining.set_target` and merged-mining solution version 9. Mixed allocations use two logins to the same pool. Check that the pool permits this. The pool password is the literal `x`. TLS-only ports and other job formats will fail. Plain TCP exposes the account and allows network tampering. Use a trusted network and pool.
3. Use the Android ZIP for this prerelease, or build locally following the [build instructions](docs/build.md).
4. Check the ZIP before extracting it. In your downloads folder run the command for your computer. Compare all 64 characters with the Android line in SHA256SUMS. Stop if different. Checksums detect changed files. For an additional check, see [build provenance](docs/build.md#verify-the-download).

```sh
# Linux
sha256sum Revive32-0.1.0-rc.4-android.zip
# macOS
shasum -a 256 Revive32-0.1.0-rc.4-android.zip
# Windows PowerShell
Get-FileHash .\Revive32-0.1.0-rc.4-android.zip -Algorithm SHA256
```

## Fire TV Stick from a computer

No root, Termux or permanent installation is required for this route. Use the same trusted private Wi-Fi network for both devices. This mode is designed for supervised use while connected.

1. Extract the Android ZIP. Install [Python 3.9 or later](https://www.python.org/downloads/) and [Android Platform Tools](https://developer.android.com/tools/releases/platform-tools/). Put the extracted platform-tools folder on your PATH. Open a terminal inside the extracted miner folder. On Windows use `py -3` instead of `python3`. Check that `adb version` works.
2. On Fire TV open **Settings → My Fire TV → About**. If Developer Options is hidden, select the device name seven times and go back. Under **Developer Options** turn on **ADB Debugging**. Find the IP under **About → Network**. [Amazon's illustrated instructions](https://developer.amazon.com/docs/fire-tv/connecting-adb-to-device) cover device variations.
3. Replace DEVICE_IP below with that address. Accept the debugging prompt on the TV only for your own computer. The device must appear as `device`, not `unauthorized`.

```sh
adb connect DEVICE_IP:5555
adb devices
python3 firetv.py --self-test
```

4. Look for **PASS**. Start the interactive launcher. If multiple devices appear, add `--serial DEVICE_IP:5555` to both Python commands.

```sh
python3 firetv.py
```

5. Enter the pool host without `stratum+tcp://`, then the port, then your public address with an optional worker suffix such as `.tv1`. Press Enter for one thread. Choose the developer percentage (Enter for 2%, 0 to disable). Check the displayed split. At 100% confirm **DONATE**. Type **START** to begin. Leave the terminal open. Wait for `authorized`, a job and a rate. An `accepted` reply is stronger evidence that the pool is crediting shares. Check your pool dashboard too.
6. Press **Ctrl+C** to stop. The launcher attempts to remove only its own temporary directory. If the connection dropped, reconnect and verify the process has stopped or restart the Stick. Run `adb disconnect DEVICE_IP:5555` and disable ADB debugging. Never expose ADB to the internet.

## Android phone or an existing Termux installation

On Android 7+ get [Termux from an official source](https://github.com/termux/termux-app#installation). Android 5 and 6 have [limited support](https://github.com/termux/termux-app/wiki/Termux-on-android-5-or-6). Prefer the computer method there. Do not mix APK sources.

1. Save the Android ZIP in Downloads. In Termux, run `termux-setup-storage` and allow access. Run `pkg install unzip coreutils` if needed.
2. Verify the ZIP digest as above using `sha256sum ~/storage/downloads/Revive32-0.1.0-rc.4-android.zip`. Extract into the private home directory. Android commonly blocks execution in shared storage.

```sh
cd ~
unzip ~/storage/downloads/Revive32-0.1.0-rc.4-android.zip
cd Revive32-0.1.0-rc.4-android
sh start.sh --self-test
sh start.sh
```

3. Use the prompts above. **Ctrl+C** stops mining. To uninstall, stop it and delete only the extracted version folder. Nothing is installed at boot.


## Field performance

The original four-thread clients averaged **76.3 kH/s on AFTT** and **519.6 kH/s on Lite** in separate multi-hour sessions. The AFTT sensor reached **85°C**. These are historical observations. Candidate performance, power efficiency and sustained reliability remain unmeasured. [Method, rejects and test coverage](docs/testing.md).

## Share your test results

[Open a device report](https://github.com/jaymzphil-oss/Revive32/issues/new?template=device.yml). Older Android phones are welcome for compatibility reports if they support 32-bit ARM apps and run Android 5.1/API 22 or newer. Termux is recommended on Android 7 or newer.

For any future device report, include the model, Android API, selected executable and self-test result. If you tried mining, include the thread count and measurement interval. Remove addresses, network details and device IDs. Never post private keys or full logs.

## Troubleshooting

| Symptom | What to check |
|---|---|
| No device, rejected connection | Check Wi-Fi isolation, IP, debugging prompt and the selected serial. Try the Termux route if the firmware blocks ADB. |
| Permission denied | Extract into Termux home. If firmware prohibits ADB execution, keep its safeguards intact and try Termux. |
| Unsupported CPU or illegal instruction | Stop. Check API, ABI and CPU flags. Never force the crypto binary. |
| API 22 linker warnings | Some older linkers report unused entries or DT_FLAGS_1. Continue only if the offline test passes. A missing symbol is a failure. |
| Code 1 or 2 | Check account characters, port 1–65535 and threads 1–4. Enter 0–100 with up to two decimal places for donation. Verify host spelling, IPv4 DNS and connectivity. |
| Code 3, 4, 8, 10 or 11 | Missing fields, invalid hex, malformed JSON, invalid job or unsupported solution. Confirm pool protocol and TCP port. |
| Developer unavailable | With a mixed allocation, user work continues. The developer session retries in 60 seconds. |
| Code 9 | Pool authorization failed. Verify address, worker syntax and the pool's password requirements. |
| Code 5, 6, 7, 13 or alarm exit | Send, receive or progress timed out, or the pool disconnected. Check connectivity and restart manually. |
| Code 14 or checksum failure | Stop. Download again from the verified source and report the build digest and model. |
| Rate but no shares | Difficulty and luck affect intervals. Check the pool's worker page, watch for rejection, lower threads if overloaded. |
| Heat, unstable TV or lost connection | Stop mining and let it cool. Check power supply, airflow and Wi-Fi. Do not disable thermal protection. |

## Project information

[Build and update](docs/build.md) · [Tests](docs/testing.md) · [Source and license audit](docs/provenance.md) · [Change log](CHANGELOG.md) · [Security](SECURITY.md) · [License](LICENSE) · [Notices](NOTICE.md)

The program banner and pool identifier retain the technical name VerusHash ARM32 for compatibility with the underlying protocol.

Independent software distributed under GPL-3.0-only with component notices. No warranty. No affiliation with Amazon, VerusCoin, Termux or upstream miner authors.
