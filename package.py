"""Write matching source and Android ZIPs from a clean checked-out release tree."""
from pathlib import Path
import hashlib
import os
import subprocess
import zipfile

root = Path(__file__).resolve().parent
os.chdir(root)
if subprocess.check_output(["git", "status", "--porcelain"]):
    raise SystemExit("Commit reviewed inputs before packaging.")
subprocess.run(["python3", "tests/verify.py"], check=True)
ndk = Path(os.environ["ANDROID_NDK_HOME"])
version = Path("VERSION").read_text().strip()
prefix = "Revive32-" + version
out = root / "dist"
out.mkdir(exist_ok=True)
tracked = subprocess.check_output(["git", "ls-files", "-z"]).decode().rstrip("\0").split("\0")
source = {name: Path(name) for name in tracked}
runtime = {name: path for name, path in source.items()
           if name in {"README.md", "start.sh", "firetv.py", "LICENSE", "VERSION", "NOTICE.md",
                       "BASELINE.sha256", "SECURITY.md", "CHANGELOG.md", "brand/revive32.png"}
           or name.startswith(("docs/", "licenses/"))}
for name in ("verus-crypto", "verus-neon", "SHA256SUMS"):
    runtime[name] = Path("build") / name
for notice in ("NOTICE", "NOTICE.toolchain"):
    runtime["licenses/NDK-" + notice] = ndk / notice


def write(kind, entries):
    name = prefix + "-" + kind
    path = out / (name + ".zip")
    with zipfile.ZipFile(path, "w") as archive:
        for key, file in sorted(entries.items()):
            info = zipfile.ZipInfo(name + "/" + key, (2026, 1, 1, 0, 0, 0))
            info.create_system = 3
            info.external_attr = (0o100755 if os.access(file, os.X_OK) else 0o100644) << 16
            archive.writestr(info, file.read_bytes(), compress_type=zipfile.ZIP_DEFLATED, compresslevel=9)
    return hashlib.sha256(path.read_bytes()).hexdigest() + "  " + path.name


lines = [write("android", runtime), write("source", source)]
(out / "SHA256SUMS").write_text("\n".join(lines) + "\n")
print(*lines, sep="\n")
