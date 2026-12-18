"""Static release checks. Does not run the miner."""
from pathlib import Path
import hashlib
import re
import subprocess

root = Path(__file__).resolve().parents[1]
build = root / "build"
expected = (build / "SHA256SUMS").read_text()
for target in ("neon", "crypto"):
    file = build / ("verus-" + target)
    data = file.read_bytes()
    assert data[:6] == b"\x7fELF\x01\x01" and data[16:20] == b"\x03\x00\x28\x00"
    assert b"/system/bin/linker\x00" in data
    assert hashlib.sha256(data).hexdigest() + "  " + file.name in expected
    assert not any(x in data for x in [b"/home/", b"libc++_shared.so", b"PRIVATE KEY", b"stratum+tcp://", b"@gmail.com"])
    dynamic = subprocess.check_output(["readelf", "-d", file], text=True)
    assert set(re.findall(r"Shared library: \[(.*?)\]", dynamic)) <= {"libc.so", "libdl.so", "libm.so"}
    print("PASS ", file.name, "ARM ELF32 PIE, linker, dependencies and digest")
