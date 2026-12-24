# Module 27: Networking with C

> **Level:** Advanced | **C standard used:** C17 + POSIX sockets | **Platform:** **Linux / POSIX only.** On Windows use WSL (Windows Subsystem for Linux) or a Linux VM; plain MinGW GCC does not provide this POSIX API.

## 1. Introduction

Network programs are system programs whose file descriptors happen to connect to other machines. The BSD **sockets API** (the same on Linux, macOS and BSD; Winsock on Windows) is how every web server, database client and chat program talks over TCP/IP. All demos run on the loopback interface inside one process, so they work without any network.

## 2. Learning Objectives

By the end of this module you will be able to:

- Explain the client-server model, TCP/IP layering, IP addresses, ports and byte order.
- Create sockets and use `bind`, `listen`, `accept`, `connect`, `send`, `recv`.
- Build a TCP echo client/server and a basic multi-client server.
- Use UDP with `sendto`/`recvfrom` and explain how it differs from TCP.
- Handle network errors, partial transfers and closed connections.

## 3. Prerequisites

Modules 24-26 (file descriptors, processes, threads).

## 4. Detailed Conceptual Explanation

### 4.1. Networking fundamentals

A network moves bytes between processes on different hosts using **protocols**. Key ideas: **addressing** (who), **transport** (reliability, ordering), **framing** (where a message begins/ends), **byte order**, **latency/bandwidth**, and the fact that the network is unreliable, slow and hostile: any peer may disconnect, send garbage or send nothing.

### 4.2. Client-server architecture

A **server** passively waits on a known address (`socket`, `bind`, `listen`, `accept`); a **client** actively initiates (`socket`, `connect`). Servers must handle many clients: one process or thread per connection, an event loop with `poll`/`select`/`epoll`, or a thread pool. Peer-to-peer designs make every node both.

### 4.3. TCP/IP basics

The Internet protocol suite is layered: **link** (Ethernet, Wi-Fi), **internet** (IPv4/IPv6 routing of packets), **transport** (TCP, UDP), **application** (HTTP, DNS, SMTP, your protocol). **TCP** gives a reliable, ordered, connection-oriented **byte stream** (handshake, retransmission, flow and congestion control); message boundaries are not preserved. **UDP** gives unreliable, unordered **datagrams** with preserved boundaries and low overhead.

### 4.4. IP addresses and ports

An **IPv4 address** is 32 bits (`192.168.1.10`; `127.0.0.1` is loopback), an **IPv6** address 128 bits. A **port** (16 bits) selects the process/service on a host: 0-1023 well known, 1024-49151 registered, 49152+ ephemeral. A TCP connection is identified by (source IP, source port, destination IP, destination port). Convert text and binary with `inet_pton`/`inet_ntop`. Multi-byte values travel in **network byte order (big-endian)**: use `htons`/`htonl`/`ntohs`/`ntohl`. Prefer `getaddrinfo` for name resolution and IPv4/IPv6-agnostic code.

### 4.5. Socket programming and Socket creation

A **socket** is an endpoint, a file descriptor. `int fd = socket(AF_INET, SOCK_STREAM, 0)` creates a TCP socket; `SOCK_DGRAM` creates UDP; `AF_INET6` for IPv6, `AF_UNIX` for local sockets. Addresses are passed as `struct sockaddr *` (cast from `sockaddr_in`). Use `setsockopt(SO_REUSEADDR)` on servers to restart quickly. Close with `close(fd)` (and `shutdown` for half-close).

### 4.6. bind()

`bind(fd, (struct sockaddr *)&addr, sizeof addr)` attaches a local address and port. Servers bind to a fixed port; binding port **0** lets the OS choose an ephemeral port (read it back with `getsockname`, as the demo does). Fails with `EADDRINUSE` if the port is in use, `EACCES` for privileged ports (<1024) without permission.

### 4.7. listen()

`listen(fd, backlog)` marks a TCP socket as passive and sets the queue length for connections waiting to be accepted (`SOMAXCONN` is a typical maximum).

### 4.8. accept()

`int cfd = accept(lfd, &peer, &len)` blocks until a client completes the handshake and returns a **new** socket for that connection; the listening socket keeps listening. Pass NULL for the address if not needed. Check for `EINTR` and `ECONNABORTED`.

### 4.9. connect()

`connect(fd, &server_addr, len)` performs the TCP handshake. Typical errors: `ECONNREFUSED` (nothing listening), `ETIMEDOUT`, `ENETUNREACH`. For UDP it only records a default peer address.

### 4.10. send() and recv()

`ssize_t send(fd, buf, len, flags)` and `recv(fd, buf, len, flags)` transfer bytes. **Either may transfer fewer bytes than requested**: loop until everything is sent (`send_all`) and design the protocol so a receiver knows when a message ends (length prefix or delimiter such as `\n`). `recv` returning 0 means the peer closed; -1 is an error (`EINTR`: retry). `MSG_NOSIGNAL` suppresses `SIGPIPE` on a closed peer.

### 4.11. UDP programming

`socket(AF_INET, SOCK_DGRAM, 0)`; the receiver `bind`s and calls `recvfrom(fd, buf, len, 0, &from, &fromlen)`; the sender calls `sendto(fd, buf, len, 0, &to, tolen)`. No handshake or connection; each datagram is independent and may be lost, duplicated or reordered. Keep payloads below the MTU (about 1472 bytes for IPv4 over Ethernet) to avoid fragmentation. Use for DNS, discovery, games, streaming; add sequence numbers/acks if you need reliability.

### 4.12. TCP client-server applications

The demo's echo server accepts one client, reads with `recv`, transforms the data and sends it back; the client connects, sends and prints the reply. Real protocols add **framing** (e.g. HTTP headers end with a blank line), timeouts, limits on message size and validation of every field.

### 4.13. Basic multi-client server

The demo's server accepts three connections and starts a **thread per client** (simple, fine for hundreds of connections). `fork` per client isolates failures; a `poll`/`epoll` loop in one thread scales to thousands of connections with state machines per connection. Always free per-connection resources and bound the number of concurrent clients to avoid denial of service.

### 4.14. Network error handling

Check every call: `socket`, `bind`, `listen`, `accept`, `connect`, `send`, `recv`. Handle `EINTR` (retry), partial transfers, `EAGAIN/EWOULDBLOCK` (non-blocking), `ECONNRESET`, `EPIPE`, `ECONNREFUSED`, `ETIMEDOUT`. Use timeouts (`SO_RCVTIMEO`, `poll`) so a silent peer cannot block you forever. Never trust data from the network: validate lengths and contents (Module 30). Close sockets on every path.

## 5. Syntax and Rules

```c
int s = socket(AF_INET, SOCK_STREAM, 0);
struct sockaddr_in a = {0}; a.sin_family = AF_INET; a.sin_port = htons(8080); inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
/* server */ bind(s, (struct sockaddr *)&a, sizeof a); listen(s, 16); int c = accept(s, NULL, NULL);
/* client */ connect(s, (struct sockaddr *)&a, sizeof a);
send(c, buf, n, 0);   ssize_t r = recv(c, buf, sizeof buf, 0);   close(c);
/* UDP */ sendto(u, buf, n, 0, (struct sockaddr *)&a, sizeof a);  recvfrom(u, buf, sizeof buf, 0, NULL, NULL);
```
Windows/Winsock differences: `WSAStartup`, `closesocket`, `SOCKET` type, link `-lws2_32`.

## 6. Practical Examples

```c
static int send_all(int fd, const char *p, size_t n) {
    while (n) { ssize_t w = send(fd, p, n, MSG_NOSIGNAL); if (w < 0) { if (errno == EINTR) continue; return -1; } p += w; n -= (size_t)w; }
    return 0;
}
```

## 7. Source Code Explanation

The file [`networking_with_c.c`](networking_with_c.c) is the runnable companion to this README.

Everything runs inside one process. `make_bound_socket` creates a TCP or UDP socket on 127.0.0.1 with an OS-chosen port and reports it via `getsockname`. `demo_fundamentals` shows address conversion and byte order. `demo_tcp_echo` runs a server thread and a client. `demo_multi_client` runs three clients against a server with a thread per connection (results stored per client so the output is deterministic). `demo_udp` sends one datagram. `demo_errors` provokes `ECONNREFUSED`, `EADDRINUSE` and an orderly shutdown (`recv` returns 0).

## 8. Compilation and Execution

Standard build (strict warnings):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic networking_with_c.c -o networking_with_c -pthread
./networking_with_c
```

Debug build (for GDB):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g networking_with_c.c -o networking_with_c -pthread
```

Sanitizer build (catches many memory errors and undefined behavior at run time; needs a GCC with libasan/libubsan, e.g. Linux or WSL):

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -g -fsanitize=address,undefined networking_with_c.c -o networking_with_c_san -pthread
./networking_with_c_san
```

On Windows (MinGW-w64 / MSYS2 shell) the executable is `networking_with_c.exe`; run it as `./networking_with_c.exe` (or `networking_with_c.exe` in cmd.exe).

## 9. Expected Output

Captured from a real run of the program (GCC 13, Linux x86-64, `-std=c17`). Values that depend on the implementation (type sizes, addresses, times) can differ on your machine.

```text
=== fundamentals ===
client-server: a server listens on a well-known (IP, port); clients initiate connections. TCP = reliable ordered byte stream; UDP = unreliable independent datagrams.
layers: application (HTTP) / transport (TCP, UDP) / internet (IP) / link (Ethernet, Wi-Fi). A connection is identified by (src IP, src port, dst IP, dst port).
IPv4 address 192.168.1.10 as a 32-bit number in network order: first byte in memory = 192; round trip text = 192.168.1.10
htons(8080)=0x901F on this host (network byte order is big-endian): little-endian host
ports: 0-1023 well-known (80 HTTP, 443 HTTPS, 22 SSH), 1024-49151 registered, 49152+ ephemeral; port 0 in bind() asks the OS to choose.
inet_pton("999.1.1.1") valid? no (error handling)

=== TCP client-server: socket, bind, listen, accept, connect, send, recv ===
client sent "hello tcp server", server (echo, upper-cased) replied "HELLO TCP SERVER"
TCP is a STREAM: message boundaries are not preserved; a single recv may return part of a message or several messages: frame your protocol (length prefix or delimiter).

=== basic multi-client server (thread per client) ===
client 1 got: ACK[client-1]
client 2 got: ACK[client-2]
client 3 got: ACK[client-3]
alternatives to thread-per-client: fork per client, or ONE thread with poll()/select()/epoll() multiplexing (scales to thousands of connections).

=== UDP programming: socket(SOCK_DGRAM), bind, sendto, recvfrom ===
receiver got "one datagram" (12 bytes) from 127.0.0.1; message boundaries ARE preserved in UDP
UDP gives no delivery, ordering or duplicate protection: use it for DNS, games, streaming, or build your own reliability on top.

=== network error handling ===
connect to a closed port: fd=-1 errno=111 (Connection refused)
second bind to the same port: rc=-1 errno=98 (Address already in use)
recv after the peer closed returns 0 (0 = orderly shutdown, not an error)
checklist: check EVERY return value; handle EINTR (retry); loop on partial send/recv; use timeouts (SO_RCVTIMEO/poll); ignore SIGPIPE (MSG_NOSIGNAL); never trust peer data (validate lengths); close sockets on all paths.
```

## 10. Common Mistakes

**1. Assuming one `send` = one `recv`**  
TCP is a byte stream; frame your messages.

**2. Ignoring partial `send`**  
Loop until all bytes are sent.

**3. Forgetting `htons` for ports**  
The port bytes are swapped on little-endian machines.

**4. Trusting a length field from the network**  
Check it against the buffer size (buffer overflow).

**5. Blocking forever on a dead peer**  
Use timeouts.

**6. Not closing sockets on error paths**  
Descriptor leaks.

## 11. Best Practices

- Check every return value and `errno`.
- Use `getaddrinfo` for portable name/address handling.
- Define a framing scheme and maximum message size.
- Set timeouts and limit concurrent clients.
- Use `SO_REUSEADDR` for servers.
- Ignore or handle `SIGPIPE`.

## 12. Practice Exercises

### Beginner (5)

1. Print the port chosen by the OS for a socket bound to port 0.
   *Hint: `getsockname`.*
2. Convert `"10.0.0.7"` with `inet_pton` and print it back with `inet_ntop`.
   *Hint: Check the return value.*
3. Write a client that connects to a closed port and prints the error.
   *Hint: `ECONNREFUSED`.*
4. Send a UDP datagram to yourself and print it.
   *Hint: `sendto`, `recvfrom`.*
5. Print `htons(0x1234)` and explain the result.
   *Hint: Byte order.*

### Intermediate (3)

6. Extend the echo server to echo until the client sends `quit`.
   *Hint: Loop and compare.*
7. Implement a line-based protocol reader that handles messages split across several `recv` calls.
   *Hint: Buffer until `\n`.*
8. Make the multi-client server limit connections to 2 at a time with a semaphore.
   *Hint: Module 25/26 tools.*

### Challenging (2)

9. Rewrite the multi-client server with `poll()` in a single thread supporting 100 clients.
   *Hint: `struct pollfd` array.*
10. Implement a length-prefixed binary protocol and fuzz the receiver with random garbage; make it never crash under ASan.
   *Hint: Validate length <= max.*

Solve these without looking up full solutions first. Compile every attempt with `-Wall -Wextra -Wpedantic` and treat warnings as bugs.

## 13. Interview Questions

1. TCP vs UDP?
2. What does `accept` return?
3. Why `htons`?
4. What does `recv` returning 0 mean?
5. Can `send` send fewer bytes than asked?
6. What does `bind` with port 0 do?
7. What is `EADDRINUSE`?
8. Why does TCP need framing?
9. Thread-per-client vs poll?
10. What is the backlog in `listen`?
11. What identifies a TCP connection?
12. How to avoid blocking forever?

### Answers

1. Reliable ordered byte stream with connection vs unreliable independent datagrams.
2. A new socket for the connected client.
3. Network byte order is big-endian; host order may differ.
4. The peer closed the connection.
5. Yes: loop.
6. The OS picks a free ephemeral port.
7. The address/port is already bound by another socket.
8. It doesn't preserve message boundaries.
9. Simple but heavier vs scalable event loop.
10. The queue length for pending connections.
11. Source IP/port and destination IP/port.
12. Socket timeouts or `poll` with a timeout.

## 14. Quick Revision

- Server: socket, bind, listen, accept; client: socket, connect.
- TCP is a stream: loop on send/recv and frame messages.
- Use `htons`/`ntohs`; port 0 lets the OS choose.
- UDP: sendto/recvfrom, no reliability.
- `recv` = 0 means closed.
- Validate everything from the network.

## 15. Further Learning

- [cppreference - C language reference](https://en.cppreference.com/w/c)
- [GCC online documentation](https://gcc.gnu.org/onlinedocs/)
- [SEI CERT C Coding Standard](https://wiki.sei.cmu.edu/confluence/display/c/SEI+CERT+C+Coding+Standard)
- [Beej's Guide to Network Programming](https://beej.us/guide/bgnet/)
- [POSIX socket specification (bind, accept, ...)](https://pubs.opengroup.org/onlinepubs/9699919799/)

*Video resources:* no YouTube links are included, because links could not be verified from the build environment and unverified links are worse than none. Search the topic name plus "C programming" and prefer courses that compile and run code live.
