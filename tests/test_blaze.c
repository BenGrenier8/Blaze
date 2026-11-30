#define BLAZE_IMPLEMENTATION
#include "../blaze.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint64_t s = 88172645463325252ull;
static unsigned rnd(void) { s ^= s << 13; s ^= s >> 7; s ^= s << 17; return (unsigned)s; }
static int check(const uint8_t *in, size_t n, const char *name) {
  uint8_t *p = malloc(blaze_bound(n)), *o = malloc(n + 1);
  size_t k = blaze_compress(in, n, p);
  int ok = blaze_size(p, k) == (long long)n && blaze_decompress(p, k, o, n) == (long long)n && !memcmp(in, o, n);
  if (ok && k > 6 && blaze_decompress(p, k - 1, o, n) >= 0 && memcmp(in, o, n) == 0) ok = 0; /* truncated must not restore */
  if (ok && n > 0 && blaze_decompress(p, k, o, n - 1) >= 0) ok = 0; /* too-small buffer must fail */
  printf("%-22s %9zu -> %9zu  %s\n", name, n, k, ok ? "ok" : "FAIL");
  free(p); free(o); return ok;
}
int main(void) {
  int ok = 1; size_t sizes[] = {0, 1, 5, 16, 100, 4096, 65536, 1 << 20, 5 << 20};
  for (size_t i = 0; i < sizeof sizes / sizeof *sizes; i++) {
    size_t n = sizes[i]; uint8_t *b = malloc(n + 1); char nm[64];
    for (size_t j = 0; j < n; j++) b[j] = (uint8_t)rnd();
    snprintf(nm, sizeof nm, "random %zu", n); ok &= check(b, n, nm);
    for (size_t j = 0; j < n; j++) b[j] = "the quick brown fox jumps "[j % 26] ^ (rnd() % 97 == 0);
    snprintf(nm, sizeof nm, "text %zu", n); ok &= check(b, n, nm);
    memset(b, 'A', n); snprintf(nm, sizeof nm, "run %zu", n); ok &= check(b, n, nm);
    free(b);
  }
  uint8_t junk[64] = "BLZE"; if (blaze_size(junk + 1, 10) >= 0) ok = 0;
  puts(ok ? "ALL TESTS PASSED" : "TESTS FAILED"); return ok ? 0 : 1;
}
