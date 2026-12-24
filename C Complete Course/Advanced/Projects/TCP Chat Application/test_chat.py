"""Automated test for the TCP chat: starts ./server on a free port, drives it with raw sockets and the C client.
Usage: python3 test_chat.py [path/to/server] [path/to/client]     (Python 3, POSIX)"""
import socket, subprocess, time, sys, os, signal, re
SERVER = sys.argv[1] if len(sys.argv) > 1 else "./server"
CLIENT = sys.argv[2] if len(sys.argv) > 2 else "./client"
srv=subprocess.Popen([SERVER,"0"],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True,bufsize=1)
import atexit; atexit.register(lambda: srv.kill())
line=srv.stdout.readline(); port=int(re.search(r":(\d+)",line).group(1))
def conn():
    s=socket.create_connection(("127.0.0.1",port)); s.settimeout(1.0); return s
def rd(s,wait=0.25):
    time.sleep(wait); data=b""
    try:
        while True:
            d=s.recv(4096)
            if not d: break
            data+=d
            s.settimeout(0.15)
    except Exception: pass
    s.settimeout(1.0); return data.decode().splitlines()
def tx(s,t): s.sendall((t+"\n").encode())
log=[]
def show(who,lines):
    for l in lines: log.append(f"{who:>6} <- {l}")
a=conn(); show("alice",rd(a)); 
tx(a,"bad nick!"); show("alice",rd(a)); tx(a,"alice"); show("alice",rd(a))
b=conn(); show("bob",rd(b)); tx(b,"alice"); show("bob",rd(b)); tx(b,"bob"); show("bob",rd(b)); show("alice",rd(a))
tx(a,"hello everyone"); show("bob",rd(b)); tx(b,"hi alice"); show("alice",rd(a))
tx(b,"/who"); show("bob",rd(b))
# partial line delivery: send in two pieces
b.sendall(b"split "); time.sleep(0.1); b.sendall(b"message\n"); show("alice",rd(a))
tx(b,"/quit"); show("alice",rd(a))
c=conn(); rd(c); c.sendall(b"x"*600); time.sleep(0.3)
try: closed=(c.recv(100)==b"")
except ConnectionResetError: closed=True
except Exception: closed=False
log.append(f"overlong line (600 bytes, no newline): connection closed by server = {closed}")
# C client piped
p=subprocess.run([CLIENT,"127.0.0.1",str(port)],input="carol\nhello from the C client\n/who\n",capture_output=True,text=True,timeout=10)
for l in p.stdout.splitlines(): log.append(f"C client <- {l}")
show("alice",rd(a))
srv.send_signal(signal.SIGTERM); out,_=srv.communicate(timeout=5)
print("\n".join(log)); print("---- server log ----"); print(line.strip().replace(str(port),"PORT")); print(out.replace(str(port),"PORT"),end="")
print("server exit code:",srv.returncode)
