/* Vexafracta VNUnit generator v0.2 (C11).
 * Usage: vnugen VNUNITS SEED OUTPUT
 * Output: exactly VNUNITS independent 32-bit words, little-endian.
 * Bits 7 and 24..31 randomized; all other bits initialized to zero.
 */
#include <stdint.h>
#include <inttypes.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>

_Static_assert(CHAR_BIT == 8 && sizeof(uint32_t) == 4,
               "VNUnit requires four 8-bit bytes");

static uint64_t next_random(uint64_t *state)
{
    uint64_t z = (*state += UINT64_C(0x9e3779b97f4a7c15));
    z = (z ^ (z >> 30)) * UINT64_C(0xbf58476d1ce4e5b9);
    z = (z ^ (z >> 27)) * UINT64_C(0x94d049bb133111eb);
    return z ^ (z >> 31);
}

static uint32_t generate_unit(uint64_t *rng)
{
    uint32_t r = (uint32_t)(next_random(rng) >> 32);
    return ((r & UINT32_C(0xff)) << 24) |
           (((r >> 8) & UINT32_C(1)) << 7);
}

static int parse_number(const char *s, uint64_t *out)
{
    char *end;
    uintmax_t n;
    if (*s < '0' || *s > '9') return 0;
    errno = 0;
    n = strtoumax(s, &end, 10);
    if (errno || *end || n > UINT64_MAX) return 0;
    *out = (uint64_t)n;
    return 1;
}

int main(int argc, char **argv)
{
    uint64_t count, seed;
    if (argc != 4 || !parse_number(argv[1], &count) || count == 0 ||
        count > UINT64_MAX / 4 || !parse_number(argv[2], &seed)) {
        fprintf(stderr, "Usage: %s VNUNITS SEED OUTPUT\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE *out = fopen(argv[3], "wb");
    if (!out) { perror(argv[3]); return EXIT_FAILURE; }
    unsigned char buffer[4096];
    uint64_t remaining = count;
    while (remaining) {
        size_t n = remaining > sizeof buffer / 4 ? sizeof buffer / 4 : (size_t)remaining;
        for (size_t i = 0; i < n; ++i) {
            uint32_t u = generate_unit(&seed);
            for (unsigned b = 0; b < 4; ++b)
                buffer[4*i+b] = (unsigned char)(u >> (8*b));
        }
        if (fwrite(buffer, 4, n, out) != n) {
            perror("write"); fclose(out); return EXIT_FAILURE;
        }
        remaining -= n;
    }
    if (fclose(out) != 0) { perror("close"); return EXIT_FAILURE; }
    fprintf(stderr, "Generated %" PRIu64 " VNUnits (%" PRIu64 " bytes).\n",
            count, count * 4);
    return EXIT_SUCCESS;
}
