# Developer donation

**The default is 2% of hash work. Enter 0 to disable it.** The sole developer receiving address is `RYJn3QtK5k9hL6mTwaV15gFBg2tdvSjQXE`. Both accounts use the pool and port you choose. No private key, balance access or transfer from your wallet is involved.

## Set your percentage

The Fire TV and Termux launchers display the address and ask for a percentage before mining starts. Press Enter for 2%, enter a number from 0 to 100 with up to two decimal places, or cancel. Use a decimal point and omit the percent sign. The launcher shows the split and waits for START. At 100%, it also requires DONATE because you receive no work. Settings are requested on every launch and never stored by the launcher.

For direct invocation the optional final argument is the percentage. Replace HOST, PORT and ACCOUNT with your pool details and use the executable matching your CPU. Supplying 100 on the command line explicitly requests full donation. Direct commands run without the interactive prompts.

```sh
./verus-neon --donation-info 2
./verus-neon HOST PORT ACCOUNT 1        # default 2%
./verus-neon HOST PORT ACCOUNT 1 0      # all work for you
./verus-neon HOST PORT ACCOUNT 1 1.25   # donate 1.25%
```

| Setting | Pool sessions | If the developer session fails |
|---|---|---|
| 0% | User only. No developer login or connection. | No effect |
| Above 0% and below 100% | User first, then developer on the same IPv4 endpoint | Missed batches go to the user. Retry after 60 seconds. |
| 100% | Developer only. The user account is never sent. | Stop with a connection or protocol error. |

The primary session must be authorized and have a supported job and target before hashing begins. If it fails, the miner exits. Use only pools that permit the selected number of connections and pay to the submitted addresses. Pools may impose minimum payouts, difficulty changes, fees or per-IP limits. Both logins are visible to the selected pool. Plain TCP provides no server authentication or transport privacy.

## Accounting

The [scheduler](../src/donation.h) assigns 512 hashes at a time across all workers. Each assignment adds the configured number of basis points to a running total. At 10,000 the developer gets one batch if ready, and 10,000 is subtracted either way. At the default, this schedules batch 50, 100, 150 and so on. Skipped slots are never recovered later. Starting a new process resets the counter. Brief runs, work in progress, unavailable sessions and interrupted connections can affect the observed split.

Each session has its own login, job, nonce prefix, targets, key schedules, queue and share responses. The log labels submissions and pool replies by account. Every 15 seconds it shows completed hashes, effective developer percentage, skipped developer hashes and accepted/rejected response counts. A rejected developer share is not retried under the user's identity. Pools credit accepted shares according to their own rules. **A 2% work target does not guarantee 2% of rewards.**

The [scheduler tests](../tests/scheduler.cpp) cover all 10,001 settings. The [loopback tests](../tests/routing.py) check account isolation and developer failures with synthetic jobs. Production-pool testing on both listed Fire TV Sticks confirmed accepted shares at 0% donation. Donation routing was checked only on the local simulator; live donation routing and payouts were not verified.
