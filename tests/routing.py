"""Check recipient isolation and failover on a loopback-only Stratum simulator."""
import contextlib
import json
import select
import socket
import subprocess
import sys
import tempfile
import time

command = sys.argv[1:]
if not command:
    sys.exit("Pass a miner executable, optionally preceded by its emulator.")
developer = "RYJn3QtK5k9hL6mTwaV15gFBg2tdvSjQXE"
user = "test.worker"
easy = "0f" + 31*"ff"
idle = 32*"00"


def send(s, **data):
    s.sendall(json.dumps(data).encode()+b"\n")


class Account:
    def __init__(self, server, stack, address, mode):
        self.address = address
        self.dev = address == developer
        self.name = "donation-job" if self.dev else "my-job"
        self.prefix = "abcd1234" if self.dev else "4321dcba"
        self.payload = "0900000000010000" + ("aa" if self.dev else "bb")*273
        self.sock = stack.enter_context(server.accept()[0])
        self.sock.settimeout(30)
        self.stream = stack.enter_context(self.sock.makefile("rb"))
        assert self.read()["method"] == "mining.subscribe"
        auth = self.read()
        assert auth["method"] == "mining.authorize"
        assert auth["params"] == [address, "x"], auth
        send(self.sock, id=1, result=[[], self.prefix])
        send(self.sock, id=2, result=mode!="denied")
        if mode=="denied":
            return
        self.set_target("bad" if mode=="bad" else idle)
        if mode!="bad":
            send(self.sock,method="mining.notify",params=[
                self.name,"04000000","","","","00000000","",True,self.payload])

    def read(self):
        return json.loads(self.stream.readline(16384))

    def set_target(self, target):
        send(self.sock,method="mining.set_target",params=[target])

    def check_share(self):
        self.set_target(easy)
        hit = self.read()
        assert hit["method"]=="mining.submit"
        params = hit["params"]
        assert params[:4]==[self.address,self.name,"00000000","0"*56]
        suffix = params[4][-30:]
        assert params[4][:-30] == ("fd4005"+self.payload).ljust(2664,"0")
        assert suffix[:8]==self.prefix and int(suffix[18:20],16)==int(self.dev)
        self.set_target(idle)
        send(self.sock,id=hit["id"],result=True)


def check(value, mode, threads):
    with contextlib.ExitStack() as stack:
        server = stack.enter_context(socket.socket())
        server.bind(("127.0.0.1",0))
        server.listen()
        server.settimeout(15)
        args = ["127.0.0.1",str(server.getsockname()[1]),user,str(threads)]
        if value is not None:
            args.append(value)
        out = stack.enter_context(tempfile.TemporaryFile(mode="w+t"))
        proc = subprocess.Popen(command+args,stdout=out,stderr=out)
        try:
            main = Account(server,stack,developer if value=="100" else user,"ok")
            if value in ("0","100"):
                assert not select.select([server],[],[],0.2)[0], "unexpected extra connection"
            else:
                donation = Account(server,stack,developer,mode)
                if mode=="ok":
                    donation.check_share()
                elif mode=="disconnect":
                    donation.sock.shutdown(socket.SHUT_RDWR)
                time.sleep(.12)
            main.check_share()
            main.set_target("bad")
            assert proc.wait(timeout=20)==4
            out.seek(0)
            log = out.read()
            assert "Developer donation %.2f%%" % float(value or "2") in log
            assert (developer in log)==(value!="0")
            if value!="100":
                assert "[user] accepted 10" in log
            if mode=="ok" and value!="0":
                assert "[developer] accepted 10" in log
            if mode!="ok":
                assert "User gets all work" in log
            print("PASS ",value or "default",mode,"threads",threads,flush=True)
        finally:
            if proc.poll() is None:
                proc.kill()
                proc.wait()


for args in [(None,"ok",4),("0","ok",1),("100","ok",1),("37.25","ok",1),
             ("2","denied",1),("2","bad",1),("2","disconnect",4)]:
    check(*args)
