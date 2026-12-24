# Database Engine Fundamentals

> **Level:** Advanced | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A persistent key-value store in the log-structured (*Bitcask*) design: every write appends a checksummed record to one file, an in-memory hash index points each key at its newest record, deletes append tombstones, compaction rewrites only live data, and opening the file recovers from a torn tail.

## 2. Requirements

- `kv_put`, `kv_get`, `kv_delete`, `kv_compact`, `kv_foreach` with explicit status codes.
- On-disk record `[crc32][flags][key_len][val_len][key][value]` serialized byte by byte in little-endian order.
- Rebuild the index by scanning the file on open; detect and truncate a corrupt or partial last record.
- Command-line shell: `SET`, `GET`, `DEL`, `LIST`, `STATS`, `COMPACT`, `HELP`, `EXIT`.
- Bounds: keys up to 256 bytes, values up to 1 MiB.

## 3. Concepts Demonstrated

- File I/O with `fopen/fread/fwrite/fseek/rename` (Module 18)
- Hash table with chaining (Module 20)
- CRC-32 and explicit serialization with shifts and masks (Modules 19, 24)
- Crash safety and recovery thinking (Modules 28, 30)
- Opaque status codes and ownership of returned buffers (Modules 13, 22)

## 4. Files

- `kvdb.c`
- `main.c`
- `kvdb.h`

## 5. Architecture / Design

The data file is append-only: `kv_put` appends a `LIVE` record and updates the index entry (key, file offset, value length); `kv_delete` appends a `TOMBSTONE` and removes the index entry; `kv_get` seeks to `offset + header + key_len` and reads only the value (one seek, no scanning). Records that are overwritten or deleted become **garbage** (tracked approximately). `kv_compact` writes all live records to `<file>.compact`, then replaces the original and rebuilds the index. **Recovery:** on open the file is read sequentially; each record's CRC and length fields are verified; at the first invalid record the scan stops, the good prefix is copied to a temporary file and swapped in, and `recovered_bytes_dropped` reports how much was discarded. This turns a crash during a write (a *torn write*) into the loss of at most the unfinished record.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic kvdb.c main.c -o database_engine_fundamentals
./database_engine_fundamentals 
```

## 7. Sample Execution


```text
$ printf 'SET name Ada Lovelace\nSET lang C17\nSET name Grace Hopper\nGET name\nDEL lang\nGET lang\nSET city Sargodha\nLIST\nSTATS\nCOMPACT\nSTATS\nBOGUS\nEXIT\n' | ./database_engine_fundamentals /tmp/kv_readme.kvdb
opened /tmp/kv_readme.kvdb: 0 key(s), 0 bytes
OK
OK
OK
Grace Hopper
deleted
(nil)
OK
city
name
(2 keys)
live keys: 2 | file size: 120 bytes | reclaimable garbage: ~66 bytes
compacted: 120 -> 54 bytes
live keys: 2 | file size: 54 bytes | reclaimable garbage: ~0 bytes
unknown command (try HELP)
$ printf 'LIST\nGET city\nEXIT\n' | ./database_engine_fundamentals /tmp/kv_readme.kvdb
opened /tmp/kv_readme.kvdb: 2 key(s), 54 bytes
city
name
(2 keys)
Sargodha
$ printf 'SET a one\nSET b two\nSET c three\nEXIT\n' | ./database_engine_fundamentals /tmp/kv_crash.kvdb >/dev/null; truncate -s -4 /tmp/kv_crash.kvdb; printf 'LIST\nEXIT\n' | ./database_engine_fundamentals /tmp/kv_crash.kvdb
opened /tmp/kv_crash.kvdb: 2 key(s), 34 bytes
recovery: dropped 15 corrupt/torn byte(s) at the end of the log
a
b
(2 keys)
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Keys and values are range-checked; lengths read from disk are validated against the maximum sizes **before** allocating (a corrupt length cannot trigger a huge allocation); every I/O call is checked. Verified: torn tail (4 bytes cut off) is recovered; a flipped byte in a middle record is detected by its CRC (records after it are discarded: a documented trade-off, repairable by keeping per-record sync markers); a randomized test of 20,000 mixed operations (including compactions) matched a Python dictionary model exactly, and a reopened store had the same key set.

## 9. Possible Improvements

- `fsync`/`FlushFileBuffers` after each write (or group commit) for real durability: the current code only calls `fflush`.
- Hint file or snapshot of the index for fast start-up.
- Atomic replacement with `rename` over the old file on POSIX (the portable `remove`+`rename` leaves a tiny window).
- Range queries with a skip list or B-tree index (Module 23); a write-ahead log + page-based B-tree (SQLite-style) as the next architecture.
- Concurrent readers with a read-write lock; multi-key transactions.

**Limits:** single process, single writer, no transactions, the whole key set must fit in memory, `fflush` is not a durability guarantee against power loss. It teaches the ideas behind Bitcask/LSM stores, not a production database.