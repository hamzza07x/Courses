# TCP Chat Application

> **Level:** Advanced | **Platform:** **POSIX only: Linux, macOS, or Windows via WSL.** Uses system calls that standard Windows MinGW does not provide.

## 1. Overview

A multi-user chat room over TCP: one single-threaded server multiplexes all clients with `poll()`; the client multiplexes the keyboard and the socket with `poll()` too.

## 2. Requirements

- Line-based text protocol (`protocol.h`), nicknames of 1-16 letters/digits/underscore, unique per server.
- Broadcast of messages, join/leave notices, `/who` and `/quit` commands.
- Handle partial lines (TCP is a byte stream) with a per-client buffer.
- Disconnect misbehaving clients (lines over 512 bytes) and limit clients to 32.
- The server must not block on a slow or dead client and must shut down cleanly on SIGINT/SIGTERM.

## 3. Concepts Demonstrated

- Sockets: `socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv` (Module 27)
- I/O multiplexing with `poll` (Module 27)
- Protocol framing and per-connection buffers (Modules 27, 30)
- `getaddrinfo` for the client (Module 27)
- Signal-safe shutdown flag (Module 25)
- Input validation of network data (Module 30)

## 4. Files

- `client.c`
- `server.c`
- `protocol.h`

## 5. Architecture / Design

**Server:** one `poll` loop over the listening socket and all client sockets. Each `Client` has a 512-byte input buffer; `recv` appends bytes, then complete lines (up to `\n`) are extracted, handled and removed with `memmove`. The first line is the nickname (validated against an allow-list and checked for uniqueness); later lines are chat or `/` commands. `send_line` uses `MSG_DONTWAIT | MSG_NOSIGNAL`, so a slow reader loses messages instead of stalling everyone, and `SIGPIPE` is ignored. Clients are removed by swapping the last client into their slot, iterating **backwards** so the swap is safe. **Client:** `poll` on stdin and the socket; EOF on stdin does `shutdown(SHUT_WR)` and keeps reading until the server closes.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic server.c -o server
gcc -std=c17 -Wall -Wextra -Wpedantic client.c -o client

./server 5000            # terminal 1 (port 0 = let the OS choose and print it)
./client 127.0.0.1 5000  # terminals 2, 3, ...: first line you type is your nickname
python3 test_chat.py ./server ./client   # automated test (Python 3)
```

## 7. Sample Execution


```text
 alice <- * connected. Enter a nickname:
 alice <- * invalid nickname (1-16 letters, digits or _). Try again.
 alice <- * welcome alice, 1 user(s) online. Commands: /who /quit
   bob <- * connected. Enter a nickname:
   bob <- * nickname 'alice' is taken. Try again.
   bob <- * welcome bob, 2 user(s) online. Commands: /who /quit
 alice <- * bob joined the chat
   bob <- <alice> hello everyone
 alice <- <bob> hi alice
   bob <- * online: alice, bob
 alice <- <bob> split message
 alice <- * bob left the chat
overlong line (600 bytes, no newline): connection closed by server = True
C client <- * connected. Enter a nickname:
C client <- * welcome carol, 2 user(s) online. Commands: /who /quit
C client <- * online: alice, carol
C client <- [connection closed by server]
 alice <- * carol joined the chat
 alice <- <carol> hello from the C client
 alice <- * carol left the chat
---- server log ----
[server] listening on 127.0.0.1:PORT
[server] alice joined
[server] bob joined
[server] alice: hello everyone
[server] bob: hi alice
[server] bob: split message
[server] bob left (quit)
[server] unnamed connection closed (line too long)
[server] carol joined
[server] carol: hello from the C client
[server] carol left (disconnected)
[server] shutting down
server exit code: 0
```


The transcript is the output of `test_chat.py`, which starts the server on a free port (shown as `PORT`), connects Alice and Bob with raw sockets, a third connection that sends an over-long line, and the C client piped from standard input. It exercises nickname validation and uniqueness, broadcast, `/who`, `/quit`, a message split across two TCP segments, and the line-length limit. Left column: who received the line.

## 8. Input Validation and Error Handling

Every byte from the network is untrusted: invalid or duplicate nicknames are refused with an explanation, lines are capped at `MAX_LINE`, an over-long line closes the connection, empty lines are ignored and embedded `\r` is stripped. The server binds to **127.0.0.1 only**; before exposing it you must add authentication and encryption (TLS), rate limiting and a connection timeout for clients that never send a nickname.

## 9. Possible Improvements

- TLS with OpenSSL/LibreSSL or BearSSL and a certificate.
- Private messages (`/msg nick text`), rooms/channels, nickname change, message history.
- Non-blocking sockets with per-client output queues instead of dropping messages when a peer is slow.
- `epoll`/`kqueue` for thousands of connections; a thread pool for CPU-heavy work.
- IPv6 and `getaddrinfo` on the server side; binary length-prefixed protocol.

**Limits:** plain text, no encryption or authentication, loopback only, messages may be dropped for slow readers, one server process (no persistence). Windows needs Winsock (`WSAStartup`, `closesocket`, `WSAPoll`).