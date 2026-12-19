# Vexel engine discussion — 2026-12-19

**Status:** Exploratory design notes from Jesse and Ariadne's discussion. Not an implemented engine specification.

## 1. Elementary VNUnit law

- Treat the VNUnit as dimension-blind: it accepts input, responds, and produces output without knowing the direction, coordinate, or origin of the signal. Geometry and routing are responsibilities of the Vexel engine. Any address and position fields in the packed record are engine metadata, not intrinsic knowledge of the unit.
- All units share the same fixed sigmoid-like lookup table.
- Each unit has an immutable additive constant and an immutable multiplicative constant, chosen at creation. The additive term is nonnegative, including zero; the multiplier cannot be zero (an encoded zero may represent unity). Four-bit constants are the existing baseline; whether eight bits are useful remains an empirical question.
- All primitive signal arithmetic is unsigned/nonnegative and saturating, not wrapping. Negative feedback may be implemented through higher-level connections rather than negative numbers inside the primitive.
- The phase bit starts at zero or one and toggles on each cycle (0 ↔ 1). The initial phase is a creation parameter; the current phase is operational state.
- The exact ordering of addition, multiplication and lookup, and the precise phase gating, remain to be settled. Stochastic variation of the response per evaluation is deferred until the deterministic baseline is understood.

## 2. Vexel boundary and collective response

A Vexel is a 4 × 4 microplane of sixteen VNUnits. The four central VNUnits provide the ingress on inhale and the candidate collective output on exhale. The individual units need not understand this organization.

The discussion considered averaging, preserving all four outputs, and consensus. Jesse is leaning toward a **ternary Vexel-level output**: true, false, or undetermined. This is distinct from the internal unsigned activation values and from continuous fuzzy membership.

## 3. Consensus-based signal gating (key insight)

Jesse observed that even if an unresolved response is averaged away, that may be useful: if none of the constituent responses can agree, that Vexel can stop interfering with other sets of Vexels that have a stronger coherent response.

An undetermined result is therefore potentially an **abstention**, rather than a negative vote or an error. A network may benefit from suppressing incoherent contributions while still permitting coherent positive or negative signals to propagate.

The design intent is to allow local disagreement to influence network participation without adding a detailed external measurement of every tiny Vexel. Whether abstention means a physically omitted contribution, a neutral contribution, or a distinct propagated state is not yet decided.

## 4. Open engineering questions

- How do the four central activation values become votes (thresholds, bands, or another simple rule)?
- What degree of agreement is sufficient for a determinate result? A tie is an obvious candidate for undetermined, but even a majority threshold is not yet specified.
- How should the receiving engine combine determinate outputs and abstentions? A numerical encoding must not accidentally equate abstention with false or add an unintended bias.
- Does this behavior promote stable coherent patterns, or suppress useful weak signals? Compare with a simple averaging baseline.
- Define the precise inhale/exhale schedule and connectivity separately from the VNUnit law.

No source code or existing data layout is changed by this note. See [VNUnit data specification](Vexafracta_VNUnit_Data_Spec.md) for the existing packed representation.
