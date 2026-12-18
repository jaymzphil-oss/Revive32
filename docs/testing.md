# Release testing

The rc.4 NEON binary passed 1,024 offline VerusHash 2.3 checks on an AFTT Fire TV Stick (API 22). The rc.4 crypto binary passed the same checks on an AFTSS Fire TV Stick Lite (API 28). These checks did not contact a mining pool, change the installed miners, or verify payouts.

Each of those same binary files then submitted an accepted share to the Verus pool on its matching stick with donation set to 0%. The pool also reported positive accepted share weight for the two unique test workers. These short runs did not verify payouts, sustained performance, or live donation routing.

The developer donation defaults to 2% and uses a fixed recipient. Change the percentage in the settings or set it to 0 to opt out. The miner's payout wallet is separate. See [Donation and fees](fee.md) for the full settings.

The packaged PC launcher also passed the full transfer, readback and cleanup path over ADB from Linux to both Sticks. Their existing ADB authorization remained unchanged. On a OnePlus 8 Pro, file transfer and readback worked but the launcher stopped because the kernel did not expose the expected NEON flag. Windows, macOS and first-time ADB authorization were not tested end to end.

## Earlier Android phone runs

These are archived development runs, not a compatibility claim for rc.4.

| Device | Android | Build and setup | Result |
| --- | --- | --- | --- |
| Samsung Galaxy Core Prime (SM-G360P) | 4.4.4 / API 19 | Earlier rc.2 NEON binary, using a separate local KitKat compatibility app | 12 accepted, 0 rejected after the first reboot, per the development handoff. Later captures were separate sessions. |
| 4060W | 6.0.1 / API 23 | rc.2 NEON, four threads, direct Wi-Fi pool connection | 2 accepted shares, per the mobile testing handoff. |
| A571VL | 5.1.1 / API 22 | rc.2 NEON, four threads; direct run and separate Termux:Boot + SSH reboot run | 77 accepted and 0 rejected in the direct session before it exited with code 8. In the separate reboot test, Termux:Boot started SSH and the miner, the pool authorized it, and the first sample reached 37.2 kH/s before any shares were submitted. |

The separate KitKat app is not included. The public rc.4 ZIP requires at least API 22, support for 32-bit ARM apps, and the CPU features listed in the [README](../README.md).

## Original field runs, before rc.4

Astra’s December 13–14 field logs recorded 829 accepted shares and 6 rejections on the AFTT (3 h 20 min, mean local rate 76.3 kH/s), and 1,152 accepted shares and 10 rejections on the Lite (4 h 25 min, mean local rate 519.6 kH/s). Each used an earlier four-thread build. All recorded rejections were job-not-found responses. The AFTT sensor reached 85 °C; load was uncontrolled, and wall power was not measured. These are historical observations, not a speed, efficiency, heat, or earnings claim for this prerelease.
