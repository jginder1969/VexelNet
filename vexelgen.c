/* Standalone Vexel generator (C11). */
#include "vnugen_common.h"

#ifdef _WIN32
#include <windows.h>
#include <bcrypt.h>
#endif

static int read_seed(uint64_t *seed)
{
#ifdef _WIN32
    return BCryptGenRandom(NULL, (PUCHAR)seed, (ULONG)sizeof *seed,
                           BCRYPT_USE_SYSTEM_PREFERRED_RNG) == 0;
#else
    FILE *random = fopen("/dev/urandom", "rb");
    if (!random)
        return 0;

    const size_t bytes_read = fread(seed, 1, sizeof *seed, random);
    fclose(random);
    return bytes_read == sizeof *seed;
#endif
}

enum { UNITS_PER_VEXEL = 16 };

int main(int argc, char **argv)
{
    uint64_t count;
    if (argc != 3 || !parse_number(argv[1], &count) || count == 0 ||
        count > UINT64_MAX / (UNITS_PER_VEXEL * sizeof(uint32_t))) {
        fprintf(stderr, "Usage: %s VEXELS OUTPUT\n", argv[0]);
        return EXIT_FAILURE;
    }

    const uint64_t units = count * UNITS_PER_VEXEL;
    uint64_t seed;
    if (!read_seed(&seed)) {
        fprintf(stderr, "Could not obtain a random seed from the operating system.\n");
        return EXIT_FAILURE;
    }
    if (write_units(argv[2], units, seed) != EXIT_SUCCESS)
        return EXIT_FAILURE;

    fprintf(stderr, "Generated %" PRIu64 " Vexel(s), %" PRIu64
            " VNUnits (%" PRIu64 " bytes).\n",
            count, units, units * (uint64_t)sizeof(uint32_t));
    return EXIT_SUCCESS;
}
