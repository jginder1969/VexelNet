# Vexafracta — VNUnit generator development

**Date:** 2026-11-29  
**Current implementation:** v0.2, [vnugen.c](vnugen.c)  
**Data definition:** [Vexafracta VNUnit Data Specification](Vexafracta_VNUnit_Data_Spec.md)

## 1. Initial prototype (v0.1)

The initial standalone C executable generated whole 4 × 4 microplanes. Each microplane comprised 16 32-bit VNUnits (64 bytes), with addresses and functional positions assigned during generation. The other initial parameters were derived from a seeded pseudorandom generator or set to zero.

The prototype was reported compiled and exercised on Linux x86-64, with 16,000 units checked. This was useful for testing the word layout, but unnecessarily coupled the elementary unit generator to a particular vessel geometry.

## 2. Design correction: generate the unit, not the vessel

The user requested that the executable accept the **total number of VNUnits**, rather than the number of microplanes. An initial suggestion to require multiples of 16 was rejected: biological neural structures need not obey convenient packing multiples, and a VNUnit is a constituent of a microplane, not the microplane itself.

The resulting generator produces exactly the requested positive count of independent 32-bit records, without padding, rounding, address assignment, functional-position assignment, or microplane construction. Those assembly responsibilities belong to a separate component.

## 3. Initialization contract (v0.2)

| Bits | Field | Initial value | Subsequent interpretation |
| --- | --- | --- | --- |
| 0–3 | Address | 0 | Assigned during assembly |
| 4–5 | Functional position | 0 (reserved) | Assigned during assembly |
| 6 | Stale/processed | 0 | Polarity and engine semantics remain unspecified |
| 7 | Phase flip-flop | Pseudorandom 0 or 1 | Toggles on global phase transitions |
| 8–15 | Previous activation | 0 | Runtime state |
| 16–23 | New activation | 0 | Runtime state |
| 24–27 | LUT offset | Pseudorandom 0–15 | Intrinsic constant |
| 28–31 | Response multiplier | Pseudorandom 0–15 | Intrinsic constant |

Nine bits are randomized and 23 initialized to zero. The randomized-bit mask is `0xFF000080`; the complementary zero-bit mask is `0x00FFFF7F`. The 512 possible initial word patterns are not unique identifiers; repeated values are valid.

The generator uses SplitMix64 with an explicitly supplied unsigned 64-bit seed. Fixed-width unsigned arithmetic and shifts define the logical word; serialization writes four bytes per unit in little-endian order, irrespective of host byte order. The generator does not implement activation, connectivity, phase transitions, the LUT response law, or microplane assembly.

## 4. Executable and validation

Build with a C11-compatible compiler, for example:

```sh
cc -std=c11 -O2 -Wall -Wextra -pedantic vnugen.c -o vnugen
./vnugen 1003 42 sample.bin
```

Arguments, in order: VNUnit count, seed, output filename. The example produces exactly 4,012 bytes. The program rejects zero counts, malformed arguments and counts whose byte size would overflow an unsigned 64-bit integer; it reports file-open, write and close failures. Output is streamed through a fixed-size buffer; an existing output file is overwritten, and an I/O failure can leave partial output.

The development session reported these Linux x86-64 tests for v0.2:

- Arbitrary count of 1,003 units produced exactly 4,012 bytes.
- 100,000 generated words had no nonzero bits outside the initialization mask.
- All 512 randomized patterns appeared in the 100,000-unit test.
- Repeated runs with the same seed and count were reproducible.
- Invalid arguments were rejected.

These are recorded session results, not a claim of exhaustive statistical testing or a Windows test. The source was added to the main branch in [commit 9a27e6f](https://github.com/jginder1969/VexelNet/commit/9a27e6f9ceea78afe62d2ca034c3375496af2092).

## 5. Portability and intended modular evolution

The user emphasized that this is modular, data-driven code intended for incorporation into larger implementations. Pure C is sufficient; object-oriented structure is not required.

The current source uses C11 and standard C library facilities rather than Linux-specific APIs. A conforming Windows C11 toolchain with 8-bit bytes and the required integer types should compile it and produce identical bytes for the same count and seed. This is an engineering expectation, not a verified Windows build.

The proposed next refactoring is to separate the PRNG and single-unit generation from command-line parsing and file output:

- A small reusable C module and header expose the generation operation using caller-owned RNG state.
- A thin CLI wrapper retains the existing count, seed and output-file interface.
- A separate assembly component assigns geometry and addresses as required by the larger architecture.
- Regression tests preserve the existing binary format and seeded output across refactoring and operating systems.

The current `generate_unit` function is file-local (`static`); a public library API, cross-platform build test and assembly component are **not yet implemented**. Their exact interfaces remain open for design. No existing engine source or data specification is changed by this development record.
