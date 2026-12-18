"""Exercise a miner command against an isolated fake pool on loopback."""
import json
import socket
import subprocess
import sys

if len(sys.argv) < 2:
    sys.exit("Usage: python3 tests/stratum.py COMMAND [ARGS...]")
command = sys.argv[1:]
prefix = "a1b2c3d4"
solution = "0900000000010000" + "aa"*64 + "bb"*209
account = "test.worker"
target = "00" + "ff"*31


def check(case, expected, threads="1"):
    with socket.socket() as server:
        server.bind(("127.0.0.1", 0))
        server.listen()
        server.settimeout(15)
        port = str(server.getsockname()[1])
        proc = subprocess.Popen(command + ["127.0.0.1", port, account, threads, "0"],
                                stdout=subprocess.PIPE, text=True)
        try:
            sock, _ = server.accept()
            sock.settimeout(20)
            with sock, sock.makefile("rb") as stream:
                def send(obj):
                    sock.sendall(json.dumps(obj).encode() + b"\n")

                def read():
                    return json.loads(stream.readline(16384))

                assert read()["method"] == "mining.subscribe"
                auth = read()
                assert auth["method"] == "mining.authorize" and auth["params"] == [account, "x"]
                send(dict(id=1, result=[[], prefix]))
                send(dict(id=2, result=case != "denied"))
                if case != "denied":
                    send(dict(method="mining.set_target", params=["zz" if case == "bad hex" else target]))
                if case in ("v8", "v10", "valid"):
                    version = {"v8":"08", "v10":"0a", "valid":"09"}[case]
                    params = ["job", "04000000", "", "", "", "00000000", "", True, version + solution[2:]]
                    send(dict(method="mining.notify", params=params))
                if case == "valid":
                    hit = read()
                    assert hit["method"] == "mining.submit" and hit["id"] == 10
                    fields = hit["params"]
                    assert fields[:4] == [account, "job", "00000000", "0"*56]
                    result = fields[4]
                    assert len(result) == 2694
                    assert result[:-30] == ("fd4005"+solution).ljust(2664, "0")
                    assert result[-30:-22] == prefix and int(result[-14:-12],16) < int(threads)
                    send(dict(id=10, result=True))
                    send(dict(method="mining.set_target", params=["bad"]))
                output, _ = proc.communicate(timeout=15)
                assert proc.returncode == expected, (proc.returncode, output)
                if case == "valid":
                    assert "accepted 10" in output
                print("PASS ", case, "threads=" + threads)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()


for name, code in [("denied",9), ("bad hex",4), ("v8",11), ("v10",11), ("valid",4)]:
    check(name, code)
check("valid", 4, "4")
