"""Automated test for the HTTP server: builds a temporary document root, starts the server on a free port and sends
normal, malformed and attack-style requests. Usage: python3 test_http.py [path/to/http_server]   (Python 3, POSIX)"""
import socket, subprocess, re, time, threading, signal, os, tempfile, sys
SERVER = sys.argv[1] if len(sys.argv) > 1 else "./http_server"
tmp = tempfile.mkdtemp(prefix="httpd_test_")
root = os.path.join(tmp, "www"); os.makedirs(os.path.join(root, "assets"))
open(os.path.join(root, "index.html"), "w").write("<html><body><h1>Hello from the C HTTP server</h1></body></html>\n")
open(os.path.join(root, "assets", "style.css"), "w").write("body { color: #222; }\n")
open(os.path.join(root, "with space.txt"), "w").write("ok\n")
open(os.path.join(tmp, "secret_outside.txt"), "w").write("secret-outside\n")
os.symlink(os.path.join(tmp, "secret_outside.txt"), os.path.join(root, "leak.txt"))
srv=subprocess.Popen([SERVER,"-p","0","-d",root],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True,bufsize=1)
import atexit; atexit.register(lambda: srv.kill())
port=int(re.search(r":(\d+)/",srv.stdout.readline()).group(1))
def raw(data,timeout=3):
    s=socket.create_connection(("127.0.0.1",port)); s.settimeout(timeout)
    s.sendall(data); out=b""
    try:
        while True:
            d=s.recv(65536)
            if not d: break
            out+=d
    except socket.timeout: out+=b"[timeout]"
    except ConnectionResetError: pass
    s.close(); return out
def status(resp): return resp.split(b"\r\n",1)[0].decode(errors="replace")
cases=[
 ("GET /", b"GET / HTTP/1.0\r\n\r\n"),
 ("GET /assets/style.css", b"GET /assets/style.css HTTP/1.1\r\nHost: x\r\n\r\n"),
 ("HEAD /index.html", b"HEAD /index.html HTTP/1.0\r\n\r\n"),
 ("GET /nope.html", b"GET /nope.html HTTP/1.0\r\n\r\n"),
 ("GET /../etc/passwd", b"GET /../etc/passwd HTTP/1.0\r\n\r\n"),
 ("GET /%2e%2e/etc/passwd", b"GET /%2e%2e/etc/passwd HTTP/1.0\r\n\r\n"),
 ("GET /assets/../../etc/passwd", b"GET /assets/../../etc/passwd HTTP/1.0\r\n\r\n"),
 ("GET /leak.txt (symlink outside root)", b"GET /leak.txt HTTP/1.0\r\n\r\n"),
 ("GET /with%20space.txt", b"GET /with%20space.txt HTTP/1.0\r\n\r\n"),
 ("GET /assets (directory)", b"GET /assets HTTP/1.0\r\n\r\n"),
 ("POST /", b"POST / HTTP/1.0\r\nContent-Length: 0\r\n\r\n"),
 ("malformed request line", b"BANANA\r\n\r\n"),
 ("bad percent escape", b"GET /%zz HTTP/1.0\r\n\r\n"),
 ("NUL byte via %00", b"GET /index.html%00.png HTTP/1.0\r\n\r\n"),
 ("oversized headers (20 KB)", b"GET / HTTP/1.0\r\nX: "+b"a"*20000+b"\r\n\r\n"),
]
rows=[]
for name,req in cases:
    r=raw(req); rows.append((name,status(r),len(r.split(b"\r\n\r\n",1)[1]) if b"\r\n\r\n" in r else 0))
for n,s_,b in rows: print(f"{n:<42} -> {s_}  (body {b} bytes)")
r=raw(b"GET / HTTP/1.0\r\n\r\n"); print("headers of GET /:\n  "+"\n  ".join(r.split(b"\r\n\r\n")[0].decode().split("\r\n")))
# concurrency: 40 parallel requests
ok=[0]; lock=threading.Lock()
def worker():
    if b"200 OK" in raw(b"GET /assets/style.css HTTP/1.0\r\n\r\n"):
        with lock: ok[0]+=1
ts=[threading.Thread(target=worker) for _ in range(40)]; [t.start() for t in ts]; [t.join() for t in ts]
print("40 concurrent requests succeeded:", ok[0])
# slow client: connects, sends nothing -> closed by server after the receive timeout (5s)
t0=time.time(); s=socket.create_connection(("127.0.0.1",port)); s.settimeout(8)
try: d=s.recv(10)
except Exception as e: d=b"?"
print("idle connection closed by server after %.1fs (timeout protection): %s"%(time.time()-t0, d==b""))
srv.send_signal(signal.SIGTERM)
try: out,_=srv.communicate(timeout=5)
except Exception: srv.kill(); out=""
print("---- server log (first lines) ----"); print("\n".join(out.splitlines()[:6]))
