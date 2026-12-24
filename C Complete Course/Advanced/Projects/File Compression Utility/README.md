# File Compression Utility

> **Level:** Advanced | **Platform:** Portable standard C (Linux, macOS, Windows with MinGW-w64/MSYS2 or WSL).

## 1. Overview

A lossless compressor/decompressor using **canonical Huffman coding**: the compressor counts byte frequencies, builds an optimal prefix code with a min-heap, stores only the code lengths, and writes the encoded bit stream; the decompressor rebuilds the same code, decodes, and verifies a CRC-32.

## 2. Requirements

- Commands `c` (compress), `d` (decompress) and `t` (round-trip self test).
- Two-pass compression over the input file (statistics, then encoding): no need to hold the file in memory.
- Canonical codes so the header stores only 256 code-length bytes.
- Detect corrupt, truncated or foreign files (magic, header validation, CRC-32) and never leave partial output behind.
- Handle edge cases: empty input, one distinct byte value, incompressible data, very skewed distributions.

## 3. Concepts Demonstrated

- Priority queue / min-heap and binary trees (Modules 20, 23)
- Greedy algorithms: Huffman's construction (Module 23)
- Bit-level I/O with shifts and masks (Module 19)
- Binary file formats and explicit little-endian serialization (Modules 18, 24)
- Error handling and exit codes (Modules 24, 28)
- Testing with edge cases and randomized round trips (Module 28)

## 4. Files

- `main.c`

## 5. Architecture / Design

**Format:** `"HUF1"` + original size (u64) + CRC-32 (u32) + 256 code-length bytes + MSB-first bit stream. **Compression:** pass 1 counts frequencies and the CRC; `build_lengths` builds a Huffman tree with a deterministic tie-break (equal frequencies ordered by node index) and records each leaf's depth; if the longest code exceeds 24 bits, frequencies are halved (rounding up) and the tree rebuilt until it fits. `canonical()` assigns codes by the DEFLATE rule (shorter codes first, then by symbol): `first_code[len] = (first_code[len-1] + count[len-1]) << 1`. Pass 2 emits each byte's code through a `BitWriter`. **Decompression** rebuilds the codes from the lengths, validates the **Kraft inequality** (sum of 2^-len must not exceed 1), then decodes bit by bit: extend the code, and if it falls in `[first_code[len], first_code[len] + count[len])` the symbol is `order[first_index[len] + code - first_code[len]]`. A single-symbol file still gets a 1-bit code.

## 6. Build and Run

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic main.c -o file_compression_utility
./file_compression_utility 
```

## 7. Sample Execution


```text
$ yes 'The quick brown fox jumps over the lazy dog.' | head -n 500 > /tmp/hz_demo.txt; wc -c < /tmp/hz_demo.txt
22500
$ ./file_compression_utility c /tmp/hz_demo.txt /tmp/hz_demo.huf
compressed 22500 -> 13272 bytes (59.0% of original)
$ ./file_compression_utility d /tmp/hz_demo.huf /tmp/hz_demo.out
decompressed 22500 bytes, CRC verified
$ cmp /tmp/hz_demo.txt /tmp/hz_demo.out && echo files are identical
files are identical
$ ./file_compression_utility t /tmp/hz_demo.txt
/tmp/hz_demo.txt: 22500 -> 13272 bytes (59.0%), round trip OK
$ head -c 100000 /dev/zero > /tmp/hz_demo.zero; ./file_compression_utility t /tmp/hz_demo.zero
/tmp/hz_demo.zero: 100000 -> 12772 bytes (12.8%), round trip OK
$ head -c 20000 /dev/urandom > /tmp/hz_demo.rnd; ./file_compression_utility t /tmp/hz_demo.rnd
/tmp/hz_demo.rnd: 20000 -> 20272 bytes (101.4%), round trip OK
$ printf 'XXXX' | dd of=/tmp/hz_demo.huf bs=1 conv=notrunc 2>/dev/null; ./file_compression_utility d /tmp/hz_demo.huf /tmp/hz_demo.bad; echo "exit status: $?"
/tmp/hz_demo.huf: not a HUF1 file (bad magic or truncated header)
exit status: 1
$ head -c 300 /tmp/hz_demo.huf > /tmp/hz_demo.cut; printf 'HUF1' | dd of=/tmp/hz_demo.cut bs=1 conv=notrunc 2>/dev/null; ./file_compression_utility d /tmp/hz_demo.cut /tmp/hz_demo.bad; echo "exit status: $?"
decompress failed: unexpected end of compressed data (truncated file)
exit status: 1
```


The transcripts above were captured from real runs of this program. Because the input is piped, the characters you would type are not echoed between prompts; in a terminal they appear after each prompt.

## 8. Input Validation and Error Handling

Tested: text, random data (grows by the 272-byte header: Huffman cannot compress random bytes), zeros, a 1-symbol file, a 1-byte file, an empty file, a Fibonacci-distributed file (forces very long codes and exercises the length limiter), a system binary, and **300 random files** of varied size and skew (0 failures). Damaged inputs: a flipped data byte -> `CRC mismatch`; a truncated file -> `unexpected end of compressed data`; wrong magic -> `not a HUF1 file`. A real bug found by this testing (an off-by-one in the canonical code construction that only appeared with many symbols) was fixed before release.

## 9. Possible Improvements

- LZ77/LZSS matching before Huffman (that is what DEFLATE/gzip do) for far better ratios on text.
- Compress the 256-byte header (run-length encode the lengths).
- Block-wise adaptive coding with a table per 64 KB block; or arithmetic/ANS coding.
- Table-driven decoding (look up 8-12 bits at once) for speed; multithreaded block compression.
- A streaming API (`compress(FILE*, FILE*)`) and a `.huf` file listing command.

**Limits:** whole-file statistics (no adaptivity), 272-byte overhead (tiny files grow), speed is bit-at-a-time, no archive of multiple files, not compatible with gzip or zip.