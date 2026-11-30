# Releasing Blaze

## v1.0.0 release notes (paste into GitHub)

**Title:** Blaze v1.0.0 — ultra-fast single-header C99 compression

Blaze is a lossless compression codec in one C99 header with zero dependencies.

- Restores at ~2,073 MB/s on one core — 1.23× faster than Google Snappy 1.2.1, and faster on all 30 test files
- Saves 56.53% of space on the 30-file test set (Snappy 52.91%)
- 32 KB L1-resident compression table, no heap allocation in the codec
- Bounds-checked restore that rejects malformed and truncated input
- Builds with gcc, clang and MSVC

**Install:** download `blaze.h` below, add `#define BLAZE_IMPLEMENTATION` before including it in one source file.

Assets: `blaze.h`, `blaze-1.0.0.zip`, `SHA256SUMS.txt`.

## How to publish a release

1. Run `make test` and confirm `ALL TESTS PASSED`.
2. Commit and tag:
   ```bash
   git add -A
   git commit -m "Blaze v1.0.0"
   git tag -a v1.0.0 -m "Blaze v1.0.0"
   git push origin main --tags
   ```
3. Make release files:
   ```bash
   git archive --format=zip --prefix=blaze-1.0.0/ v1.0.0 -o blaze-1.0.0.zip
   sha256sum blaze.h blaze-1.0.0.zip > SHA256SUMS.txt
   ```
4. On GitHub: **Releases → Draft a new release** → choose tag `v1.0.0` → paste the title and notes above → attach `blaze.h`, `blaze-1.0.0.zip`, `SHA256SUMS.txt` → tick **Set as the latest release** → **Publish release**.

Use version numbers `MAJOR.MINOR.PATCH`: bump MAJOR only if the stream format changes in a way old decoders can't read.
