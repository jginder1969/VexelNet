/* Standalone Vexel generator (C11). */
#include "vnugen_common.h"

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
    const uint64_t seed = 0; /* Reproducible output across runs. */
    if (write_units(argv[2], units, seed) != EXIT_SUCCESS)
        return EXIT_FAILURE;

    fprintf(stderr, "Generated %" PRIu64 " Vexel(s), %" PRIu64
            " VNUnits (%" PRIu64 " bytes).\n",
            count, units, units * (uint64_t)sizeof(uint32_t));
    return EXIT_SUCCESS;
}
