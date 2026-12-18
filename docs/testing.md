# Release testing

The rc.4 NEON binary passed 1,024 offline VerusHash 2.3 checks on an AFTT Fire TV Stick (API 22). The rc.4 crypto binary passed the same checks on an AFTSS Fire TV Stick Lite (API 28). These checks did not contact a mining pool, change the installed miners, or verify payouts.

The Verus pool accepted shares from the release binaries on both matching Sticks with donation disabled. These tests did not measure payouts, sustained performance, or live donation routing.

The developer donation defaults to 2% and uses a fixed recipient. Change the percentage in the settings or set it to 0 to opt out. The miner's payout wallet is separate. See [Donation and fees](fee.md) for the full settings.

The packaged PC launcher also passed the full transfer, readback and cleanup path over ADB from Linux to both Sticks. Their existing ADB authorization remained unchanged. On a OnePlus 8 Pro, file transfer and readback worked but the launcher stopped because the kernel did not expose the expected NEON flag. Windows, macOS and first-time ADB authorization were not tested end to end.

## Earlier Android phone runs

These are archived development runs, not a compatibility claim for rc.4.

| Device | Android | Build and setup | Result |
| --- | --- | --- | --- |
| Samsung Galaxy Core Prime (SM-G360P) | 4.4.4 / API 19 | Earlier rc.2 NEON binary, using a separate local KitKat compatibility app | The pool accepted shares. |
| 4060W | 6.0.1 / API 23 | rc.2 NEON, direct ADB launch and Wi-Fi pool connection | The pool accepted shares. |
| A571VL | 5.1.1 / API 22 | rc.2 NEON, direct run; separate Termux:Boot and SSH reboot test | The pool accepted shares in the direct run. The separate reboot test verified Termux:Boot restarted SSH and the miner. |

The separate KitKat app is not included. The public rc.4 ZIP requires at least API 22, support for 32-bit ARM apps, and the CPU features listed in the [README](../README.md).

## Earlier Fire TV field tests

The pool accepted shares from earlier builds on the AFTT and AFTSS Lite. These historical results do not establish performance, efficiency, heat, or earnings for the current prerelease.
