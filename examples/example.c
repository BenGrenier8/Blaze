#define BLAZE_IMPLEMENTATION
#include "../blaze.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void) {
  const unsigned char input[] = "Blaze exact round-trip example example example example";
  size_t n = sizeof(input) - 1;
  unsigned char *packed = malloc(blaze_bound(n)), *out = malloc(n ? n : 1);
  if (!packed || !out) { free(packed); free(out); return 1; }
  size_t k = blaze_compress(input, n, packed);
  int ok = k && blaze_size(packed, k) == (long long)n &&
           blaze_decompress(packed, k, out, n) == (long long)n && !memcmp(input, out, n);
  printf("%zu -> %zu bytes\n", n, k);
  free(packed); free(out);
  puts(ok ? "Blaze exact round-trip passed" : "Blaze failed");
  return ok ? 0 : 1;
}
