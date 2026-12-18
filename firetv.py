"""Launch from an authorized ADB terminal. No background service or boot changes."""
import argparse
import hashlib
from pathlib import Path
import secrets
import shutil
import subprocess
import sys
import tempfile

root = Path(__file__).resolve().parent
files = root / "build" if (root / "build").is_dir() else root


def check():
    entries = (files / "SHA256SUMS").read_text().splitlines()
    expected = {"verus-neon", "verus-crypto"}
    for line in entries:
        digest, name = line.split()
        if name not in expected or hashlib.sha256((files / name).read_bytes()).hexdigest() != digest:
            raise SystemExit("Unexpected file or checksum mismatch. Download a fresh copy.")
        expected.remove(name)
    if expected:
        raise SystemExit("Incomplete checksum file.")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--serial", help="device ID or connected IP:port from adb devices")
    parser.add_argument("--self-test", action="store_true", help="check compatibility and exit")
    parser.add_argument("--verify", action="store_true", help="check local files only")
    args = parser.parse_args()
    check()
    print("Both ARM32 binaries verified.", flush=True)
    if args.verify:
        return
    adb = shutil.which("adb")
    if not adb:
        sys.exit("Install Android SDK Platform Tools and add adb to PATH.")
    cmd = [adb]
    if args.serial:
        cmd.extend(["-s", args.serial])
    if subprocess.check_output(cmd + ["get-state"], text=True).strip() != "device":
        sys.exit("Connect and authorize one device first.")
    dest = "/data/local/tmp/verus-" + secrets.token_hex(8)
    subprocess.run(cmd + ["shell", "umask 077 && mkdir " + dest], check=True)
    try:
        with tempfile.TemporaryDirectory() as tmp:
            for path in [files / "verus-neon", files / "verus-crypto", files / "SHA256SUMS", root / "start.sh"]:
                remote = dest + "/" + path.name
                local = Path(tmp) / path.name
                subprocess.run(cmd + ["push", str(path), remote], check=True)
                subprocess.run(cmd + ["pull", remote, str(local)], check=True)
                if local.read_bytes() != path.read_bytes():
                    sys.exit("ADB transfer mismatch. Stopped before execution.")
        script = "cd " + dest + " && export ADB_READBACK_VERIFIED=yes && exec sh ./start.sh"
        if args.self_test:
            script += " --self-test"
        subprocess.run(cmd + ["shell", "-t", script], check=True)
    finally:
        subprocess.run(cmd + ["shell", "rm", "-rf", dest], check=False)


if __name__ == "__main__":
    try:
        main()
    except KeyboardInterrupt:
        sys.exit("Interrupted. Check the device if the ADB link was lost.")
    except (OSError, ValueError, subprocess.CalledProcessError) as error:
        sys.exit("Launch failed. " + str(error))
