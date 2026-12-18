# Release testing

The rc.4 NEON binary passed 1,024 offline VerusHash 2.3 checks on an AFTT Fire TV Stick (API 22). The rc.4 crypto binary passed the same checks on an AFTSS Fire TV Stick Lite (API 28). These checks did not contact a mining pool, change the installed miners, or verify payouts.

Each of those same binary files then submitted an accepted share to the Verus pool on its matching stick with donation set to 0%. The pool also reported positive accepted share weight for the two unique test workers. These short runs did not verify payouts, sustained performance, or live donation routing.

The developer donation defaults to 2% and uses a fixed recipient. Change the percentage in the settings or set it to 0 to opt out. The miner's payout wallet is separate. See [Donation and fees](fee.md) for the full settings.

The packaged PC launcher also passed the full transfer, readback and cleanup path over ADB from Linux to both Sticks. Their existing ADB authorization remained unchanged. On a OnePlus 8 Pro, file transfer and readback worked but the launcher stopped because the kernel did not expose the expected NEON flag. Windows, macOS and first-time ADB authorization were not tested end to end.

## Earlier Android experiment, separate from the public release

The earlier rc.2 NEON binary ran on a Samsung Galaxy Core Prime (SM-G360P, Android 4.4.4/API 19, armeabi-v7a) through a separate custom app with a KitKat compatibility layer. The phone connected and hashed, but its saved logs did not record any accepted shares. The custom app is not included in this release; the public rc.4 package targets API 22 or newer.

## Original field runs, before rc.4

Astra’s December 13–14 field logs recorded 829 accepted shares and 6 rejections on the AFTT (3 h 20 min, mean local rate 76.3 kH/s), and 1,152 accepted shares and 10 rejections on the Lite (4 h 25 min, mean local rate 519.6 kH/s). Each used an earlier four-thread build. All recorded rejections were job-not-found responses. The AFTT sensor reached 85 °C; load was uncontrolled, and wall power was not measured. These are historical observations, not a speed, efficiency, heat, or earnings claim for this prerelease.

The maintainer also reports accepted shares on another older Android handset during development. We have not linked that result to an exact model and build in the available logs, so it is not listed as rc.4 validation.
