# Security and responsible use

Only run this miner on authorized devices. The preview uses unauthenticated, unencrypted Stratum TCP and accepts work from the configured server. A compromised network or pool could redirect work, observe addresses or interrupt mining. Avoid untrusted networks. The address is visible in process arguments on systems that allow inspection. Supply only a public receiving address and optional worker name.

The default developer donation sends a second, public account to the same pool. Set it to 0 to disable this connection. The launcher does not save settings. It requires foreground consent, and the executable can also be invoked manually. No auto-start, elevated permissions, remote-control daemon or automatic download is installed. Restrict ADB to a trusted private network and disable debugging when finished.

For a security issue, use GitHub private vulnerability reporting if available or contact a maintainer privately. Include version, checksum, model, API level and minimal sanitized reproduction steps. Never attach a seed, keys, wallet configuration, host keys, serial number or full logs. The current candidate is the only version under active evaluation.
