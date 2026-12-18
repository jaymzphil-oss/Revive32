# Change log

## 0.1.0-rc.4

- Rename the project and release packages to Revive32. Mining binaries and donation behavior are unchanged.

## 0.1.0-rc.2 · 2026-12-14

First testing release under the project’s former name. The two executables are unchanged from the verified ARM32 candidate.

- Change the default developer donation from zero to 2% of hash work. Enter 0 to opt out or choose up to 100% in 0.01% steps.
- Display the receiving address and allocation before launch. Direct invocations without a percentage now select 2%.
- Isolate account jobs and submissions on the same pool. If the optional session fails, give missed batches to the user.
- Add per-account counters and scheduling, failover and launcher tests.

## Earlier development build · 0.1.0-rc.1

- Package two native ARM32 targets with the same API 22 minimum and a statically linked C++ runtime.
- Share the independent batch scheduler, support one to four threads, validate inputs, handle partial writes and bound JSON depth.
- Add a VerusCoin-derived offline check, integrity manifests, TV and Termux launchers, loopback tests and draft-only automation.
- Developer fee remains 0%. No live developer allocation.

## Original field builds

Archived Lite and AFTT v3 field clients, historical build scripts and checksums. Both original executables reproduced byte for byte.
