# Release testing

The rc.4 NEON binary passed 1,024 offline VerusHash 2.3 checks on an AFTT Fire TV Stick (API 22). The rc.4 crypto binary passed the same checks on an AFTSS Fire TV Stick Lite (API 28). These checks did not contact a mining pool, change the installed miners, or verify payouts.

Each of those same binary files then submitted an accepted share to the Verus pool on its matching stick with donation set to 0%. The pool also reported positive accepted share weight for the two unique test workers. These short runs did not verify payouts, sustained performance, or live donation routing.

The developer donation defaults to 2% and uses a fixed recipient. Change the percentage in the settings or set it to 0 to opt out. The miner's payout wallet is separate. See [Donation and fees](fee.md) for the full settings.
