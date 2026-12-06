/* Vexafracta VNUnit generator v0.2 (C11).
 * Usage: vnugen VNUNITS SEED OUTPUT
 * Output: exactly VNUNITS independent 32-bit words, little-endian.
 * Bits 7 and 24..31 randomized; all other bits initialized to zero.
 */
#include "vnugen_common.h"

int main(int argc, char **argv)
{
    uint64_t count, seed;
    if (argc != 4 || !parse_number(argv[1], &count) || count == 0 ||
        count > UINT64_MAX / 4 || !parse_number(argv[2], &seed)) {
        fprintf(stderr, "Usage: %s VNUNITS SEED OUTPUT\n", argv[0]);
        return EXIT_FAILURE;
    }
    if (write_units(argv[3], count, seed) != EXIT_SUCCESS)
        return EXIT_FAILURE;
    fprintf(stderr, "Generated %" PRIu64 " VNUnits (%" PRIu64 " bytes).\n",
            count, count * 4);
    return EXIT_SUCCESS;
}
