# Attribution and redistribution

Revive32 (VerusHash ARM32) is an independent, modified miner, supplied without warranty under [GNU GPL version 3](LICENSE). The release combines code subject to the notices below. Each upstream component retains its own license. Changes to the ARM32 port, client, packaging and tests are dated 2026-12-14. See [the source audit](docs/provenance.md) for details.

- ccminer, including scanner code credited to tpruvot (2017, GPL v3), based on the ccminer and nheqminer lineage. See the header in src/hash/hash.inc.
- Verus CLHash, copyright 2018 Michael Toutonghi, based on CLHash by Daniel Lemire and Owen Kaser (2017–2018), [Apache License 2.0](licenses/Apache-2.0). Source headers retain specific credits. The port changes vector operations and AES dispatch.
- Haraka, copyright 2016 kste, MIT. The portable implementation also shares code with the [SPHINCS+ reference implementation](https://github.com/sphincs/sphincsplus/tree/5727120140961e0e27dfc7ac5348ee9ff14fd607) distributed under [CC0 1.0](licenses/CC0-1.0.txt). The dependency notices below reproduce the attribution from haraka.h and SSE2NEON.h.
- SSE2NEON contributors, MIT. Contributor names and terms are preserved in source.
- Jansson 2.14.1 by Petri Lehtinen and contributors, [MIT and component exceptions](licenses/Jansson.txt). The configuration is specific to this port. The baseline used [Jansson 2.6](licenses/Jansson-2.6.txt).
- Android NDK r26d runtime portions, including LLVM libc++ and compiler support. The Android ZIP includes NDK-NOTICE and NDK-NOTICE.toolchain from that distribution. Device system libraries remain on Android.

Redistribute the matching source ZIP alongside the Android ZIP with equal access at no additional charge. Keep these notices, the license texts, modification dates and build scripts with the release. Recipients can modify the code and redistribute it. No endorsement by upstream projects or device manufacturers is implied.

## Haraka and SSE2NEON notices

```text
The MIT License (MIT)

Copyright (c) 2016 kste

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.

// Contributors to this work are:
//   John W. Ratcliff <jratcliffscarab@gmail.com>
//   Brandon Rowlett <browlett@nvidia.com>
//   Ken Fast <kfast@gdeb.com>
//   Eric van Beurden <evanbeurden@nvidia.com>
//   Alexander Potylitsin <apotylitsin@nvidia.com>
//   Hasindu Gamaarachchi <hasindu2008@gmail.com>
//   Jim Huang <jserv@biilabs.io>
//   Mark Cheng <marktwtn@biilabs.io>
//   Malcolm James MacLeod <malcolm@gulden.com>
//   Devin Hussey (easyaspi314) <husseydevin@gmail.com>
//   Sebastian Pop <spop@amazon.com>
//   Developer Ecosystem Engineering <DeveloperEcosystemEngineering@apple.com>
//   Danila Kutenin <danilak@google.com>
//   François Turban (JishinMaster) <francois.turban@gmail.com>
//   Pei-Hsuan Hung <afcidk@gmail.com>
//   Yang-Hao Yuan <yanghau@biilabs.io>

/*
 * sse2neon is freely redistributable under the MIT License.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
```

The Revive32 banner uses the official white Verus icon as supplied in the [Verus brand assets](https://verus.io/media/brand-assets). The Verus mark is not relicensed by this project. The surrounding art and arcade-style accent are independent artwork; no in-game assets are bundled and no endorsement is implied.
