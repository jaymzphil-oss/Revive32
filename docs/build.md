# Build, verify and update

Use x86-64 Linux with Bash, GNU coreutils, binutils, g++, git, curl, unzip and Python 3.9+. The tested host is Mint 22.3 based on Ubuntu 24.04. The build uses Android NDK r26d (26.3.11579264), including its Clang, LLD, C++17 headers, Bionic stubs, libc++ and compiler runtime. Both targets use API 22. No Android Studio, Java, device libraries, private sysroot or external package registry is required. Budget 4 GB for the archive, extracted NDK and working files.

Read the [NDK terms](https://developer.android.com/ndk/downloads) before obtaining the toolchain. On Debian or Ubuntu, the host package names are bash, coreutils, binutils, g++, git, curl, unzip and python3. With these installed, from the repository root or unpacked source directory run

```bash
mkdir -p "$HOME/android-ndk-cache"
(
  cd "$HOME/android-ndk-cache" || exit 1
  curl -fL --retry 3 -o ndk.zip https://dl.google.com/android/repository/android-ndk-r26d-linux.zip &&
  echo 'eefeafe7ccf177de7cc57158da585e7af119bb7504a63604ad719e4b2a328b54  ndk.zip' | sha256sum -c - &&
  unzip -q ndk.zip
)
export ANDROID_NDK_HOME="$HOME/android-ndk-cache/android-ndk-r26d"
bash build.sh
python3 tests/verify.py
python3 tests/adb.py
g++ -std=c++17 -O2 tests/scheduler.cpp -o build/test-scheduler
./build/test-scheduler
bash tests/launcher.sh
python3 firetv.py --verify
```

Stop if any command fails. With an existing verified NDK, set ANDROID_NDK_HOME to it and skip the download.

The build compiles the JSON and Haraka C sources with Clang, then CLHash and the client with Clang++. It uses O3, disabled strict aliasing, position-independent executables, stack protection, RELRO, static C++ runtime, section collection, source path mapping and stripping. Runtime imports are Android system libraries only. The older target uses Cortex-A7 NEON/VFPv4 in ARM mode. The accelerated target uses ARMv8-A crypto instructions in AArch32. See [build.sh](../build.sh) for exact flags. Never remove the aliasing flag without repeating the reference tests.

Local build hashes are in build/SHA256SUMS. Repeat in a clean directory and compare the two executables byte for byte before approving a reproducible release. Code changes intentionally change the digests. The [historical field checksums](../BASELINE.sha256) identify earlier builds only.

## Verify the download

Check locally generated archives against dist/SHA256SUMS and downloaded archives against SHA256SUMS from the matching release. This project has no automated publishing workflow or signed build attestation.

## Release procedure

1. Use semantic versions. Increment the patch for compatible fixes, minor for features, major for incompatible interfaces. Use `-rc.N` for test versions. Update VERSION, documentation, changelog, expected hashes and [release notes](release.md) together.
2. Run the checks above and [device gates](testing.md). In a clean Git checkout, run `python3 package.py` with the same NDK. The dist directory contains matching Android and source archives plus SHA256SUMS. Verify with `(cd dist && sha256sum -c SHA256SUMS)`. Archive compression may vary by host. The ELF digests are the reproducibility targets.
3. Review the precise file list, privacy scan, donation choice and the matching corresponding source before adding any remote or release job.
4. Never retarget an existing release tag. Keep the corresponding source, notices and license texts available for each version. Confirm that downloads are accessible without signing in.

## User updates

There is no background updater. Stop the old process. Verify and extract the new Android ZIP into a new folder, run the offline check and re-enter the pool settings. Keep the last verified folder for rollback. To revert, stop the new version and start the older one. Do not use a release whose hashing version no longer matches the pool.
