"""Test PC launcher against an isolated ADB stand-in."""
from pathlib import Path
import os
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
with tempfile.TemporaryDirectory() as directory:
    fake = Path(directory) / "adb"
    fake.write_text("""#!/bin/bash
set -eu
cd "$(dirname "$0")"
case $1 in
 get-state) echo device;;
 push) cp "$2" "${3##*/}";;
 pull) cp "${2##*/}" "$3"; if [ -n "${CORRUPT:-}" ]; then echo bad >> "$3"; fi;;
 shell) if [ "$2" = -t ]; then [[ "$3" == *--self-test ]] && touch ran; fi;;
 *) exit 1;;
esac
""")
    fake.chmod(0o700)
    env = dict(os.environ, PATH=directory+":"+os.environ["PATH"])
    for corrupt in ("yes", ""):
        cmd = ["python3", str(root/"firetv.py"), "--self-test"]
        result = subprocess.run(cmd, env=dict(env, CORRUPT=corrupt), capture_output=True)
        assert (result.returncode == 0) == (not corrupt), result.stderr
        assert (fake.parent/"ran").exists() == (not corrupt)
    print("PASS  ADB readback, mismatch handling and launch arguments")
