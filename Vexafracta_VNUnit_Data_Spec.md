# Vexafracta — VNUnit Data Specification

**Status:** Initial data-layout definition, 2026-11-29  
**Scope:** Storage representation only. Activation and connectivity rules belong to the external engine specification.

## Hierarchy

- A **Vexel** contains a **microplane**.
- A microplane is a 4 × 4 array of **16 VNUnits**.
- Each VNUnit is one 32-bit unsigned word.
- A microplane occupies **64 bytes** (16 × 4), and may be aligned to a 64-byte boundary.
- On a 64-bit architecture, **two 32-bit VNUnits pack into one 64-bit word/lane**.
- A full microplane therefore occupies **eight 64-bit words/lanes** (8 × 64 = 512 bits = 64 bytes), not four.
- Four 64-bit words hold eight VNUnits: exactly half of a microplane.

## 64-bit packing and cycle framework

The following is a storage grouping, **not yet an execution-order rule**:

| 64-bit lane | Lower 32 bits | Upper 32 bits |
|---|---|---|
| 0 | VNUnit 0 | VNUnit 1 |
| 1 | VNUnit 2 | VNUnit 3 |
| 2 | VNUnit 4 | VNUnit 5 |
| 3 | VNUnit 6 | VNUnit 7 |
| 4 | VNUnit 8 | VNUnit 9 |
| 5 | VNUnit 10 | VNUnit 11 |
| 6 | VNUnit 12 | VNUnit 13 |
| 7 | VNUnit 14 | VNUnit 15 |

This pairing is compatible with the intended inhale/exhale cycle framework, but the external engine will determine scheduling, phase processing, and any simultaneous or sequential handling of the lanes. The lane numbering above assumes sequential array order, not a prescribed connectivity topology.

## VNUnit word layout

| Bit(s) | Width | Field | Description |
|---|---:|---|---|
| 0–3 | 4 | Address | Absolute location within the 4 × 4 microplane, 0–15; determines direct-connection addressing. |
| 4–5 | 2 | Functional position | Activation-source geometry: 0 reserved, 1 core, 2 corner, 3 edge. |
| 6 | 1 | Stale/processed | Processing status; polarity not yet defined. |
| 7 | 1 | Phase flip-flop | Randomized initially to 0 or 1; toggles at every global inhale/exhale transition. |
| 8–15 | 8 | Previous activation | Previous 8-bit activation state, 0–255. |
| 16–23 | 8 | New activation | New 8-bit activation state, 0–255. |
| 24–27 | 4 | LUT offset | Randomized at creation, 0–15, thereafter immutable. |
| 28–31 | 4 | Response multiplier | Randomized at creation, 0–15, thereafter immutable. |

All 32 bits are allocated.

### Design note — 9 randomized bits in a 32-bit word

19 December 2026 · Jesse Ginder

The [generator](vnugen_common.h) initializes 3 fields in the existing word. The **4-bit LUT offset** (bits 24–27) and **4-bit multiplier code** (bits 28–31) share the high byte. The **initial phase** occupies the existing flip-flop at bit 7. Together they allow 512 raw starting encodings. No separate 9-bit register, extra byte or padding is needed.

The offset and multiplier code stay fixed. The starting phase selects which operation comes first. Bit 7 then flips at every inhale and exhale transition, alternating addition and multiplication. The live bit carries the current phase. There is no second copy of the starting bit and no fresh random draw on a transition.

**Packing stays unchanged.** One VNUnit occupies 32 bits. Two fit in a 64-bit word. A 4 × 4 microplane holds 16 VNUnits in 8 such words, exactly 64 bytes.

## Functional position classes

In a 4 × 4 microplane:

- **Core (1):** 4 central cells.
- **Corner (2):** 4 corner cells.
- **Edge (3):** 8 remaining perimeter cells.
- **Reserved (0):** not assigned to a geometry.

Absolute address and functional class are separate: the former maps direct connections, while the latter identifies activation-source geometry.

## Initialization and phase

On VNUnit creation, independently randomize the 4-bit LUT offset, 4-bit response multiplier, and 1-bit phase flip-flop. The offset and multiplier are intrinsic constants; the phase bit alternates on each global inhale/exhale transition, regardless of whether the individual VNUnit is processed. Units initialized with opposite phase bits remain opposed if they receive the same transitions.

## Response-model intent (not engine rules)

All VNUnits share a universal, fixed **256-entry sigmoid-like lookup table**. The offset shifts the effective input position along that response curve; LUT indexing saturates at both ends (0 and 255), never wraps. The multiplier is intended to alter response strength in an alternating, phase-dependent manner. **The precise multiplier formula and phase gating are intentionally unspecified** and belong to the external engine.

The VNUnit has no adaptive parameters or hysteresis. Previous/new activation and processing/phase bits are operational state, not modifications to its intrinsic response law. Thus “stateless” here refers to the fixed response law, not literally to the entire data word.

## C++ representation

```cpp
#pragma once
#include <array>
#include <cstdint>

namespace Vexafracta {
    using VNUnit = std::uint32_t;

    inline constexpr VNUnit ADDRESS_MASK    = 0x0000000Fu;
    inline constexpr VNUnit POSITION_MASK   = 0x00000030u;
    inline constexpr VNUnit STALE_MASK      = 0x00000040u;
    inline constexpr VNUnit FLIPFLOP_MASK   = 0x00000080u;
    inline constexpr VNUnit PREVIOUS_MASK   = 0x0000FF00u;
    inline constexpr VNUnit NEW_MASK        = 0x00FF0000u;
    inline constexpr VNUnit OFFSET_MASK     = 0x0F000000u;
    inline constexpr VNUnit MULTIPLIER_MASK = 0xF0000000u;

    inline constexpr unsigned ADDRESS_SHIFT    = 0;
    inline constexpr unsigned POSITION_SHIFT   = 4;
    inline constexpr unsigned STALE_SHIFT      = 6;
    inline constexpr unsigned FLIPFLOP_SHIFT   = 7;
    inline constexpr unsigned PREVIOUS_SHIFT   = 8;
    inline constexpr unsigned NEW_SHIFT        = 16;
    inline constexpr unsigned OFFSET_SHIFT     = 24;
    inline constexpr unsigned MULTIPLIER_SHIFT = 28;

    enum class Position : std::uint8_t {
        Reserved = 0, Core = 1, Corner = 2, Edge = 3
    };

    struct alignas(64) Microplane {
        std::array<VNUnit, 16> units;
    };

    static_assert(sizeof(VNUnit) == 4);
    static_assert(sizeof(Microplane) == 64);
    static_assert(alignof(Microplane) == 64);
}
```

The masks and shifts define a portable logical word layout without compiler-dependent bitfields. Initialization routines, random-number generation, connectivity, activation updates, stale-bit semantics, and phase-dependent multiplier calculations remain outside this data specification.
