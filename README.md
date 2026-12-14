# Blaze

**Ultra-fast lossless compression in one C99 header.** Blaze restores data at **~2,073 MB/s on a single core** - **1.23× faster than Google Snappy 1.2.1** - while still saving **56.53%** of the space (Snappy: 52.91%).

- **Faster restore than Snappy on all 30 of 30 test files**
- **One file, zero dependencies** - drop `blaze.h` into any C or C++ project
- **Tiny memory** - 32 KB compression table that stays in L1 cache, no heap allocation inside the codec
- **Safe restore** - decoding never reads or writes outside the buffers you give it, and malformed or truncated input returns an error
- Builds with gcc, clang and MSVC on Linux, macOS and Windows

Built for places where read speed is everything: RPC payloads, message queues, caches, logs and telemetry, game assets and embedded devices.

## Benchmarks

Measured natively against **Google Snappy 1.2.1** on the same 30 files (4.93 MB total: source code, web assets, JSON, CSV, SQL, logs, WebAssembly and program binaries). Each figure is the best of at least 5 runs on one core; every output was restored and checked byte-for-byte.

| | Space saved | Total size | Restore speed | Compress speed |
|---|---|---|---|---|
| **Blaze** | **56.53%** | **2,143,717 B** | **2,073 MB/s** | 627 MB/s |
| Snappy 1.2.1 | 52.91% | 2,322,058 B | 1,691 MB/s | 730 MB/s |

**Restore speed is where Blaze wins every time: faster than Snappy on 30 of 30 files, 1.23× overall.** Blaze also stores the full set in 178 KB (7.7%) less space, with its largest gains on program binaries, JSON and structured data. Snappy compresses about 14% faster and produces smaller output on 21 of the 30 files, mostly small text files - Blaze is tuned to make reads fast.

Speeds depend on your CPU and compiler; rerun on your own machine with `make bench` (needs libsnappy). Raw numbers: [`bench/results.json`](bench/results.json).

<details><summary>Per-file results</summary>

| File | Original | Blaze | Snappy | Blaze restore MB/s | Snappy restore MB/s |
|---|---|---|---|---|---|
| all.min.css | 102,641 | 36,587 | 36,598 | 2,231 | 1,870 |
| analytics_module.wasm | 95,141 | 29,716 | 28,936 | 3,105 | 2,296 |
| api_handler.php | 76,539 | 17,343 | 17,958 | 4,996 | 2,682 |
| async-calls-sync.wast | 11,330 | 3,820 | 3,590 | 4,212 | 3,029 |
| cancel-delivery.wast | 26,507 | 7,645 | 7,170 | 4,194 | 3,447 |
| catalog_module.wasm | 95,123 | 13,262 | 15,806 | 7,543 | 4,447 |
| data_processor.py | 66,930 | 18,286 | 16,524 | 4,498 | 3,099 |
| design.css | 20,260 | 5,842 | 5,182 | 4,502 | 3,889 |
| employee_directory.html | 104,960 | 23,689 | 21,078 | 4,485 | 3,804 |
| inventory_audit_report.html | 100,391 | 19,688 | 18,828 | 5,287 | 3,663 |
| inventory.msgpack | 56,339 | 9,219 | 10,057 | 7,374 | 4,457 |
| inventory_processor.cpp | 56,340 | 8,409 | 8,027 | 9,328 | 5,755 |
| jq-LICENSE.txt | 6,026 | 3,684 | 3,138 | 5,478 | 2,430 |
| jq-linux-arm64.bin | 1,709,616 | 1,049,364 | 1,137,617 | 1,558 | 1,237 |
| jq-macos-arm64.bin | 807,984 | 402,034 | 465,175 | 1,812 | 1,558 |
| pixel-art-editor.html | 12,747 | 6,023 | 5,565 | 3,716 | 2,777 |
| pixel-art-worker.js | 14,115 | 6,032 | 5,580 | 3,714 | 2,658 |
| sample.csv | 106,912 | 57,032 | 52,987 | 1,695 | 1,317 |
| sample.json | 66,467 | 11,851 | 12,754 | 5,691 | 3,740 |
| shopmart_seed.sql | 68,215 | 12,083 | 12,743 | 7,025 | 3,954 |
| style (2).css | 15,111 | 4,752 | 4,179 | 4,552 | 3,731 |
| style (3).css | 10,202 | 4,338 | 3,906 | 3,779 | 2,544 |
| style (5).css | 29,263 | 10,360 | 9,351 | 3,912 | 2,847 |
| system_event_log.txt | 106,508 | 27,865 | 25,941 | 3,349 | 2,775 |
| tables.json | 973,539 | 292,181 | 333,523 | 2,138 | 1,979 |
| tasks.py | 18,671 | 8,022 | 7,433 | 3,382 | 2,294 |
| test_api.py | 29,682 | 7,220 | 6,724 | 5,217 | 4,803 |
| test_forms.py | 15,910 | 5,598 | 5,221 | 4,187 | 3,060 |
| transaction_ledger.txt | 100,362 | 35,611 | 34,615 | 2,991 | 1,912 |
| user_agents.py | 27,509 | 6,161 | 5,852 | 5,853 | 4,869 |

</details>

## Install

Blaze is a single header - there is nothing to build or link.

1. Download `blaze.h` from the [latest release](../../releases/latest) (or clone this repo).
2. Copy it into your project.
3. In **exactly one** `.c`/`.cpp` file:

```c
#define BLAZE_IMPLEMENTATION
#include "blaze.h"
```

Everywhere else just `#include "blaze.h"`.

Other options:
```bash
git clone https://github.com/BenGrenier8/blaze.git
# or as a submodule
git submodule add https://github.com/BenGrenier8/blaze.git third_party/blaze
# or fetch the header only
curl -LO https://github.com/BenGrenier8/blaze/releases/latest/download/blaze.h
```

## Usage

```c
size_t    blaze_bound(size_t n);                                    // worst-case compressed size
size_t    blaze_compress(const uint8_t *in, size_t n, uint8_t *out); // returns bytes written
long long blaze_size(const uint8_t *in, size_t n);                  // original size, -1 if not Blaze
long long blaze_decompress(const uint8_t *in, size_t n, uint8_t *out, size_t cap); // bytes, <0 on error
```

```c
uint8_t *packed = malloc(blaze_bound(n));
size_t k = blaze_compress(data, n, packed);

long long size = blaze_size(packed, k);          // check before allocating
uint8_t *out = malloc(size);
if (blaze_decompress(packed, k, out, size) != size) { /* corrupt input */ }
```

Input and output must be separate buffers. For untrusted input, cap `blaze_size()` at your own limit before allocating. See [`examples/example.c`](examples/example.c).

## Build and test

```bash
make test     # builds the example and the round-trip test suite, then runs both
make bench    # Blaze vs Snappy benchmark: ./blaze-bench file1 file2 ...
```

## Format

`"BLZE"` · version `01` · varint original size · byte-aligned LZ tokens (3-bit literal count, repeat-offset flag, 4-bit match length, varint extensions). 2 MB match window, greedy single-probe matching with skip acceleration on incompressible data.

## Format Specification

Blaze uses a compact, byte-aligned LZ compression format designed for high-speed, lossless decompression.

The detailed binary format specification covers:

- Stream header and version information
- Token structure and bit layout
- Literal counts and match lengths
- Offset encoding and repeat offsets
- Variable-length integer encoding
- End-of-stream handling
- Worked decoding examples

The specification is intended to help developers understand the Blaze format and implement independent, compatible encoders and decoders.

**[Read the Blaze Format Specification (FORMAT.md)](https://github.com/BenGrenier8/Blaze/blob/main/FORMAT.md)**


## License

MIT - see [LICENSE](LICENSE).

## Copyright

Blaze is developed by Ben Grenier. All Rights Reserved 2026.
