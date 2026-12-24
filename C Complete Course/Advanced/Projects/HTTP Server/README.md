# HTTP Server

> **Level:** Advanced | **Platform:** **POSIX only: Linux, macOS, or Windows via WSL.** Uses system calls that standard Windows MinGW does not provide.

## 1. Overview

A minimal HTTP/1.0 static-file server with security checks: it parses requests, maps URLs to files below a document root, sets `Content-Type`/`Content-Length`, supports GET and HEAD, and serves each connection in its own thread.

## 2. Requirements

- Parse `METHOD target HTTP/1.x`; support GET and HEAD, answer 405 (with `Allow`) for other methods.
- Serve files only from inside the document root: block `..`, encoded traversal and symlink escapes.
- Correct status codes: 200, 400, 403, 404, 405, 431.
- Limit request size (8 KB), idle time (5 s receive timeout) and concurrency (16 connections).
- Log each request; shut down cleanly on SIGINT/SIGTERM.

## 3. Concepts Demonstrated

- TCP server sockets and `accept` loop (Module 27)
- Threads and a counting semaphore for bounded concurrency (Modules 25-26)
- Text protocol parsing (Module 10)
- Path canonicalization with `realpath`, `open(O_NOFOLLOW)`, `fstat` (Module 24)
- Secure input handling: decode once, validate after decoding, allow-lists (Module 30)
- `sigaction` without `SA_RESTART` so `accept` is interrupted (Module 25)

## 4. Files

- `main.c`

## 5. Architecture / Design

The accept loop takes a slot from a semaphore (max 16 live connections), then starts a detached thread per connection. `handle()` reads until the blank line that ends the headers (`has_header_end`), parses the request line with `sscanf` (field widths bound every `%s`), and decodes the **target exactly once** (`%XX`, rejecting malformed escapes and `%00`). Only then does `path_is_safe` run: the path must start with `/`, contain no backslash or control character and no `..` component. The path is joined to the document root, resolved with `realpath`, and the **resolved** path must still start with the document root (this defeats symlinks); the file is opened with `O_NOFOLLOW`, checked with `fstat` to be a regular file, and streamed with a send loop that handles partial writes. MIME types come from a small extension table. Every response is `HTTP/1.0` with `Connection: close` (no keep-alive, which removes request-smuggling and framing complexity).

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o http_server -pthread

mkdir -p www && echo '<h1>Hello</h1>' > www/index.html
./http_server -p 8080 -d www     # then open http://127.0.0.1:8080/ (use -p 0 to let the OS pick a port)
python3 test_http.py ./http_server   # automated test (Python 3)
```

## 7. Sample Execution


```text
GET /                                      -> HTTP/1.0 200 OK  (body 64 bytes)
GET /assets/style.css                      -> HTTP/1.0 200 OK  (body 22 bytes)
HEAD /index.html                           -> HTTP/1.0 200 OK  (body 0 bytes)
GET /nope.html                             -> HTTP/1.0 404 Not Found  (body 49 bytes)
GET /../etc/passwd                         -> HTTP/1.0 400 Bad Request  (body 51 bytes)
GET /%2e%2e/etc/passwd                     -> HTTP/1.0 400 Bad Request  (body 51 bytes)
GET /assets/../../etc/passwd               -> HTTP/1.0 400 Bad Request  (body 51 bytes)
GET /leak.txt (symlink outside root)       -> HTTP/1.0 403 Forbidden  (body 49 bytes)
GET /with%20space.txt                      -> HTTP/1.0 200 OK  (body 3 bytes)
GET /assets (directory)                    -> HTTP/1.0 403 Forbidden  (body 49 bytes)
POST /                                     -> HTTP/1.0 405 Method Not Allowed  (body 58 bytes)
malformed request line                     -> HTTP/1.0 400 Bad Request  (body 51 bytes)
bad percent escape                         -> HTTP/1.0 400 Bad Request  (body 51 bytes)
NUL byte via %00                           -> HTTP/1.0 400 Bad Request  (body 51 bytes)
oversized headers (20 KB)                  -> HTTP/1.0 431 Request Header Fields Too Large  (body 71 bytes)
headers of GET /:
  HTTP/1.0 200 OK
  Content-Type: text/html; charset=utf-8
  Content-Length: 64
  Connection: close
  Server: edu-httpd
40 concurrent requests succeeded: 40
idle connection closed by server after 5.0s (timeout protection): True
---- server log (first lines) ----
GET / -> 200 (64 bytes)
GET /assets/style.css -> 200 (22 bytes)
HEAD /index.html -> 200 (0 bytes)
GET /nope.html -> 404 (0 bytes)
GET /../etc/passwd -> 400 (0 bytes)
GET /%2e%2e/etc/passwd -> 400 (0 bytes)
```


The transcript is the output of `test_http.py`: it creates a temporary document root (with a symbolic link that points outside it), starts the server on a free port and sends normal, malformed and attack-style requests, then 40 concurrent requests and an idle connection.

## 8. Input Validation and Error Handling

The test run shows: traversal attempts (`/../etc/passwd`, `/%2e%2e/etc/passwd`, `/assets/../../etc/passwd`) get **400**; a symlink to a file outside the root gets **403**; a directory gets **403**; `POST` gets **405** with an `Allow` header; garbage and `%zz`/`%00` get **400**; a 20 KB header gets **431**; a client that connects and sends nothing is dropped after the 5 s timeout (slow-loris protection); 40 concurrent requests all succeed. Server and tests ran under ASan/UBSan without reports.

## 9. Possible Improvements

- HTTP/1.1 keep-alive, `Content-Length` bodies, `Range` requests and `If-Modified-Since`/ETag caching.
- Directory listings and index files configured per directory.
- TLS (HTTPS) via OpenSSL; HTTP/2 is a different project.
- A worker thread pool instead of a thread per connection; `epoll` event loop.
- Access log in Common Log Format and configuration file.

**This is an educational server, not production software:** no TLS, no authentication, no virtual hosts, no CGI, listens on loopback only, a thread per connection. Do not expose it to the Internet.