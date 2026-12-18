# Source and licensing audit

## What was reused

The full field source directory matched [monkins1010/ccminer, ARM commit 68ba262](https://github.com/monkins1010/ccminer/tree/68ba26261385f3b4a579d33fbcde551b0d90c079) in a recursive comparison excluding Git metadata. This distribution includes only the relevant components. The [Oink70 optimization checkout](https://github.com/Oink70/CCminer-ARM-optimized/tree/9ea69fdfc74564315a07f9f910ea701a2da9bb50) and [legacy 2.2 builds](https://github.com/Oink70/ccminer-verus/releases) are separate experiments. Their binaries and unrelated CUDA, Windows and config files are excluded.

| Release files | Origin and change |
|---|---|
| src/hash/hash.inc | ccminer verus/verusscan.cpp lines 6–16, 23–29 and 101–211, with original attribution restored. Retains upstream key generation, half hash, v9 selection and key repair. Uses portable keyed Haraka for all 32 output bytes and initializes constants once. |
| src/hash/clhash.cpp, verus_clhash.h | ccminer verus/verus_clhash_portable.cpp and header. Uses the AArch32 multiplication wrapper and the shared AES implementation. Retains [Verus CLHash](https://github.com/VerusCoin/VerusCoin) and [original CLHash](https://github.com/lemire/clhash/commit/934da700a2a54d8202929a826e2763831bd43cf7) notices. |
| src/hash/SSE2NEON.h | Upstream bundled MIT translation layer. Permit ARM architecture 7 and later, omit GCC-only target pragma, add AArch32 vmull.p64 assembly, single aligned AES lookup table with rotated XORs and portable array initialization. |
| src/hash/haraka.c and headers | ccminer verus/haraka_portable.c using the shared AES round. Headers from the same tree. haraka.h carries kste's MIT terms. The portable file lacks an individual license header. Its constants, sponge and round code closely match the [2018 SPHINCS+ reference](https://github.com/sphincs/sphincsplus/blob/5727120140961e0e27dfc7ac5348ee9ff14fd607/ref/haraka.c) under [CC0](../licenses/CC0-1.0.txt). The combined client retains the upstream GPL and MIT notices. |
| vendor/jansson | [Jansson 2.14.1](https://github.com/akheron/jansson/tree/ed5cae4ed0621ef409510f94270c9f8f263736d0), replacing the field tree's 2.6. C sources except optional dtoa.c, headers, Android config with nesting capped at 32, Android build configuration, urandom enabled. |
| src/miner.cpp | Local Stratum client derived from the field AFTT client. One connection per active account, one submitting thread per connection and up to four hashing workers. Uses separate per-account key schedules, disjoint nonce spaces, 512-hash batches, generation checks and bounded queues. src/donation.h adds configurable scheduling with user fallback. Adds DNS, account and port validation, full writes, monotonic timing, offline self-test, explicit version and fee, bounded parsing and minimal pool output. |
| Build, launch, tests | Local NDK build replaces line extraction, device libraries, CRT patch and abort shim. No SSH server, boot service, package disabling or remote monitoring. Reference tests fetch VerusCoin separately. No reference library is linked. |

## Where this fits

The algorithm and version-9 path already exist upstream. The upstream ARM tree also has a multi-nonce engine and Android build instructions. This project uses its smaller single-nonce primitives with a separate client, two native Android ARM32 binaries, including a non-crypto A7 path, and a foreground TV launcher. The historical Lite build used a barrier and 8192 hashes per worker. This candidate uses the AFTT scheduling design for both targets. Its performance impact on Lite needs measurement.

[VerusMiner](https://github.com/pangz-lab/verus_miner-release) also advertises VerusHash 2.3 for Android. [Primo ARM Miner](https://github.com/PrimoLab/primo-arm-miner) documents ARM optimizations and a Verus fee. Neither comparison establishes uniqueness, exclusive rights or a speed advantage. The defensible claim is measured operation of these specific field builds on two 32-bit Fire OS installations.

## Commercial limits

The scanner explicitly states GPL v3. The upstream license file includes GPLv3 and Apache 2.0 texts. We use **GPL-3.0-only for the combined work**, preserving individual terms in [NOTICE](../NOTICE.md). This is a conservative distribution choice. No exclusive or proprietary license is implied.

[GPLv3 sections 4–6 and 10](https://opensource.org/license/gpl-3.0) permit commercial copies and paid support while protecting recipients' modification and redistribution rights. Mark changes with dates, retain notices, give the license and supply complete corresponding source at equal access with no extra charge when offering binaries online. Include scripts needed to build and install. Review installation-information obligations before bundling with hardware. Do not impose a mandatory royalty, anti-fork clause or restriction on removal of fee logic. Apache 2.0 is [compatible in this direction](https://apache.org/licenses/GPL-compatibility.html). Preserve [Apache notices and change markings](https://www.apache.org/licenses/LICENSE-2.0), MIT notices and runtime terms.

This is a technical source audit. Commercial redistributors should review their own obligations and branding. No exclusive rights or endorsement are claimed.
