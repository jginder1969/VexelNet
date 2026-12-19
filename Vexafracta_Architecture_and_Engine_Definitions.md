# Vexafracta
## Neural network architecture and engine definitions

**Design by Jesse Ginder** · **Engineering draft 0.1** · **19 December 2026**  
**Project** [VexelNet](https://github.com/jginder1969/VexelNet) · **Technical consolidation and experimental models** Ariadne

A Vexel can be active inside and silent at its boundary. Sixteen elementary units continue responding to one another. Four of them form a common input and output surface. When those four disagree, the surrounding network may benefit from letting the Vexel withhold its contribution for one interval. The next interval can bring agreement without a reset, a penalty, or a change to any elementary response constant.

That possibility illustrates the organizing principle of Vexafracta. **Define the local physics precisely enough to discover what the larger structure does.** The basic experiment asks whether small, heterogeneous units with fixed response characteristics can support persistent patterns, selective communication and adaptation through their arrangement and interaction.

### How to use this document

A reader can derive a storage implementation, a single-Vexel evaluator and a network experiment from this file alone. The sections distinguish what must survive interchange from what an engine designer may choose. Every numerical choice that completes an unsettled behavior belongs to a named experimental definition.

| Reader's task | Start here | Result |
|---|---|---|
| Understand the design | [Architecture](#1-architecture) and [dynamics](#3-dynamics) | Responsibilities and constraints at each scale |
| Read or generate units | [Binary contract](#2-binary-contract) | Exact compatible byte stream |
| Specify an engine | [Interfaces](#4-engine-interfaces) and [choices](#5-engine-design-choices) | A complete set of decisions a new engine must make |
| Produce a repeatable implementation | [Experimental definitions](#6-experimental-definitions) and [worked examples](#7-worked-examples) | Two concrete, comparable engines |
| Evaluate a new rule | [Experiments](#8-experiments) and [handoff](#9-handoff-to-an-engine-designer) | Controls, measurements and acceptance tests |
| Generate code or check a port | [Machine contract](#10-machine-contract), [table](#11-lookup-table), [vectors](#12-test-vectors) and [reference](#13-executable-reference) | Three JSON blocks and one self-checking Python program |

### Authority of each rule

| Label | Meaning |
|---|---|
| **FORMAT** | Binary compatibility with the VexelNet generators and packed VNUnit definition. Changing these rules requires an explicit format boundary. |
| **DESIGN** | Architectural intent to preserve when deriving an engine. A design rule can be specified before an implementation exists. |
| **OPEN** | No single operational choice has been adopted. A derived engine names the choice it makes. |
| **EXAMPLE** | A complete proposal supplied for implementation and comparison. Its numerical results apply to that proposal. |
| **OBSERVED** | A result measured on the stated inputs and implementation. |

The names `MEAN` and `GATE` identify the two examples in this draft. The existing generators implement the creation format. They do not select either engine. A claim about learning, resonance, historical priority or useful computation requires evidence beyond a passing format or transition test.

## 1. Architecture

### 1.1 From a local law to a network

**DESIGN** — A VNUnit receives a stimulus. Its response depends on a universal lookup table, its own fixed constants and its current phase as defined by the engine. The same law applies at every address. A unit has no intrinsic concept of north, depth, purpose, neighbor identity or the origin of a signal. A spatial field can be rearranged without rewriting the response law.

A microplane gives 16 such units positions and a way to influence one another. A Vexel is the functioning assembly of that microplane with its boundary behavior. The same 64 bytes can be inert stored data, the state of a running Vexel, or a candidate for placement in another structure. The engine supplies the difference.

A Vexel in turn can behave as a point in a larger field. A square array of Vexels forms a plane. Stacking planes forms a volume. A higher-order element can retain detailed activity within itself and expose a smaller signal to its neighbors. A useful form of scale recurrence would allow a receiving structure to use the same communication rule at more than one level.

| Scale | State it owns or organizes | What can cross its boundary |
|---|---|---|
| VNUnit | Two immutable constants, phase and activation fields | One local response under a chosen law |
| Microplane | Placement, neighborhood and update discipline of 16 units | Four central activation values available to the Vexel |
| Vexel | Local recurrence, ingress and collective readout | A vector, magnitude or symbol selected by a boundary rule |
| Field of Vexels | Coupling, delays and possibly a shared medium | Signals through selected contacts or a field interaction |
| Network / Vexafracta | Multiple interacting fields and their persistent organization | Sensory input, observable responses and permitted structural changes |

For example, an `N × N × N` volume with one Vexel per site contains `16N³` units and `64N³` bytes of packed microplanes. At `N = 64` that is 262,144 Vexels, 4,194,304 VNUnits and 16 MiB before routing tables, scratch buffers, clocks or telemetry. A 4 × 4 microplane inside one Vexel and an array of Vexels occupy different levels of this count.

### 1.2 What is fixed and what can change

**DESIGN** — A VNUnit behaves like a particle with invariant intrinsic properties. Its additive offset and encoded multiplier remain fixed from creation. Its activation and current phase evolve. Position belongs to the assembly. An address in the same storage word remains a convenience for the engine.

Consider moving the same unit between two positions. The surrounding field can supply different stimuli. Given the same scalar input, constants, phase and response law, the elementary evaluation must be identical at either position. This is a testable definition of dimensional independence.

| Change | Owner | Consequence |
|---|---|---|
| New stimulus or feedback | Environment or other units through the engine | May change the next activation |
| Phase transition | Scheduler | Changes which response phase is in effect |
| Changed neighborhood | Placement or routing policy | Changes future stimulus without changing the unit's constants |
| Addition of units | Generator and assembler at an engine request | Introduces new fixed response characteristics |
| Repeated exposure | Substrate and any explicit memory mechanism | May leave transient activity or a durable change worth testing |

No elementary training operation edits the response constants. A derivative that writes new values to those fields is changing the local model. A controller that selects an entire structure or moves it is acting at another level. The distinction is essential when interpreting a report of adaptation.

### 1.3 Three cooperating systems

**DESIGN** — Keep the substrate, the environment and the observer distinguishable.

1. **Substrate.** Executes local transformations, stores activity and transports influence. It receives signal values. It need not know what a pattern means.
2. **Environment.** Supplies a sensory field or a closed feedback loop. A gradient, a contact pattern or four recorded sensor channels can drive the same interface. An actuator mapping may let a response alter subsequent input.
3. **Observer or manager.** Defines the experiment, records behavior and, in an explicit selection experiment, can retain or reintroduce structures. Its scoring function is external to the VNUnit.

For a first closed loop, let four sensors describe the surrounding intensity at four positions. The environment presents the samples, waits for exhale, applies an explicitly specified movement rule and produces the next readings. Record the actual readings and actions. Replay the readings with movement disconnected to see which behavior depended on the loop. The movement rule, a goal such as following a gradient, and the score all belong in the experiment description.

The design can be exercised without a linguistic interface, a labeled training set or a global error signal. Self-organization is a research objective. The ability to run local updates by itself establishes no such result.

## 2. Binary contract

### 2.1 A VNUnit occupies exactly 32 bits

**FORMAT** — Interpret the word as unsigned. Bit 0 is the least significant bit. Multibyte words in a generator stream are little-endian. Extract by masking and shifting. Host compiler bit-field order has no authority over the stream.

| Bits | Width | Name | Mask | On creation | Owner during operation |
|---|---:|---|---|---|---|
| 0–3 | 4 | `address` | `0x0000000F` | 0 | Assembler, absolute slot 0–15 |
| 4–5 | 2 | `position` | `0x00000030` | 0 | Assembler, position class |
| 6 | 1 | `status` | `0x00000040` | 0 | Engine, stale/processed polarity open |
| 7 | 1 | `phase` | `0x00000080` | Random bit | Scheduler, toggled at transitions |
| 8–15 | 8 | `previous` | `0x0000FF00` | 0 | Activation history |
| 16–23 | 8 | `new` | `0x00FF0000` | 0 | Latest or pending activation as specified by the engine |
| 24–27 | 4 | `offset` | `0x0F000000` | Random 0–15 | Immutable |
| 28–31 | 4 | `multiplier_code` | `0xF0000000` | Random 0–15 | Immutable |

All 32 bits are allocated. The two activation bytes permit previous and newly calculated values to coexist. A separate phase angle, hysteresis counter, neuron identifier, clock or routing pointer requires external storage or a versioned format. A single phase bit represents two alternating states. It cannot hold an arbitrary angular coordinate.

A unit with logical word `0xBE350096` serializes as `96 00 35 BE`. Its address is 6, position is core, status is clear, phase is 1, previous is 0, new is 53, offset is 14 and multiplier code is 11. Reading the first serialized byte as the multiplier reverses the intended byte order.

### 2.2 Assembly and packing

**FORMAT** — One Vexel payload has 16 consecutive words, 512 bits, 64 bytes, or 8 lanes of 64 bits each. Lane `k` has unit `2k` in its low half and unit `2k+1` in its high half. A 64-byte alignment is convenient in memory. A file has no padding, count, magic number or header. Packing does not prescribe update order.

**FORMAT** — Position code 0 means unassigned, 1 core, 2 corner and 3 other edge. An assembled microplane has 4 core, 4 corner and 8 other edge positions. Address 0 is a valid assembled slot. Position code 0 distinguishes an unassigned role.

**EXAMPLE** — Both runnable definitions use row-major address `i = 4r + c`. The four port ordinals 0, 1, 2, 3 correspond to slots 5, 6, 9, 10 respectively. The table describes the array as seen by the assembler.

| Row / column | 0 | 1 | 2 | 3 |
|---|---|---|---|---|
| 0 | 0 · corner | 1 · edge | 2 · edge | 3 · corner |
| 1 | 4 · edge | **5 · core 0** | **6 · core 1** | 7 · edge |
| 2 | 8 · edge | **9 · core 2** | **10 · core 3** | 11 · edge |
| 3 | 12 · corner | 13 · edge | 14 · edge | 15 · corner |

Assembly fills bits 0–5 and preserves the phase and both constants. For an unassigned word `u`, set `u | (position << 4) | address`. Reject duplicate addresses, missing slots and mismatched roles in an assembled plane. Keep raw generator input and a running snapshot as separately tagged objects outside the raw stream. Length alone cannot distinguish them.

### 2.3 Creation, supply and replay

**FORMAT** — One draw from the shared SplitMix64 stream produces one VNUnit. The caller owns the running unsigned 64-bit state. Use addition and multiplication modulo 2⁶⁴ **only in the generator**. Use logical right shifts. The high 32 bits of the mixed output form `r`.

```text
state = state + 0x9E3779B97F4A7C15                   (mod 2^64)
z = state
z = (z XOR (z >> 30)) * 0xBF58476D1CE4E5B9         (mod 2^64)
z = (z XOR (z >> 27)) * 0x94D049BB133111EB         (mod 2^64)
r = (z XOR (z >> 31)) >> 32
word = ((r AND 255) << 24) OR (((r >> 8) AND 1) << 7)
```

The next draw advances `state`, never the mixed value `z`. Nine bits vary. For every fresh word, `word & 0x00FFFF7F` equals 0. There are 512 possible initial words and 256 pairs of response constants. Identical words are valid. A unique object identity must come from elsewhere.

| Entry point | Quantity | Seed | Output |
|---|---|---|---|
| `vnugen COUNT SEED OUTPUT` | Any supported positive count of units | Decimal unsigned 64-bit value, including 0 | `4 × COUNT` bytes |
| `vexelgen COUNT OUTPUT` | Positive count of complete payloads | Fresh operating-system seed per invocation | `64 × COUNT` bytes |

Both write consecutive unassigned words. A request for 17 units produces 68 bytes. An assembler that needs one Vexel can consume 16 and retain the spare. An input declared to contain only complete Vexels must have positive length divisible by 64. A raw unit stream must have positive length divisible by 4. Validate declared counts, multiplication overflow and short reads before committing an assembly.

Use a single continuous stream across creation requests when reproducibility requires the same draw sequence. Save the seeded state and draw count, or save the actual bytes. A fresh-seed generator run cannot be recovered from the count alone. For a live supply service, make allocation order observable so scheduling differences cannot silently exchange the units assigned to two destinations.

**OBSERVED** — Both C11 generators compiled in the verification environment. A seeded 1,003-unit request produced 4,012 bytes. A two-Vexel request produced 128 bytes. The reference generator in §13 matched the C output for 16 units at seeds 0 and 42 and for 1,003 units at seed 42.

## 3. Dynamics

### 3.1 The response law

**DESIGN** — Write the elementary response as `y = R(x, a, m, p | L)`. The engine supplies a scalar stimulus `x`. The VNUnit contributes fixed offset `a`, multiplier code `m` and current phase `p`. Every unit shares the same 256-entry sigmoid-like table `L`. The output `y` fits one byte. The table and response law are fixed for a run.

- The offset is nonnegative and can be zero. It shifts the effective input along the response curve.
- The effective multiplier is positive. Every stored code, including 0, needs a defined interpretation.
- Primitive stimulus and response arithmetic is unsigned and saturating. Widen before adding or multiplying. Clamp the index to 0–255 before reading the table. Truncating to a byte before the clamp can turn the largest stimulus into a small one.
- A phase transition flips the phase bit even when evaluation is skipped. Units starting in opposite phases remain opposite under a common transition sequence.
- Randomness at creation provides repeatable heterogeneity when seeded. A deterministic first engine permits exact replay. Any later stochastic evaluation needs its own declared draw schedule.

**OPEN** — The order of addition, lookup, multiplication, narrowing and saturation affects the response. For example, multiplying the input can move the lookup into the flat upper region of the sigmoid. Multiplying the output can clip many different responses to 255. Both are inexpensive and produce different dynamics. A complete definition states which intermediate is being limited and at what width.

The supplied sigmoid table stores 256 unsigned **16-bit** values. The VNUnit stores **8-bit** activations. These widths describe different things. A table address has 8 bits, its entry has 16 bits and the stored response has 8 bits. Section 11 includes the exact table so an implementation can reproduce it without choosing a floating-point library.

### 3.2 Three kinds of time

| Mechanism | Meaning | What can be inferred |
|---|---|---|
| Phase flip-flop | A unit's two-state alternation | Relative parity under shared transitions |
| Inhale and exhale | Engine events that determine when input is accepted, state becomes visible and output is published | Causal order and latency |
| Observed rhythm | Repetition or correlation in activation traces | A possible collective effect after accounting for the schedule |

Let `h` count transitions in the unit's clock domain. Its phase after `h` transitions is `p₀ XOR (h mod 2)`. If the engine has exactly two transitions per full breath, sampling only at the end of each breath always shows the initial phase. Any measurement of synchrony based solely on that bit will largely measure the scheduler. To look for entrainment, record activation and message histories and compare coupled and uncoupled runs with the same clocks.

**DESIGN** — Inhale is the ingress opportunity at the four central units. Exhale is the opportunity to derive an outward response from those four units. Internal activity can survive both events. Publishing a result need not clear stored activity. The engine determines how the 12 surrounding units participate, whether every unit evaluates on each event and how long a signal takes to return to the center.

**OPEN** — Synchronization across Vexels can be explicit or local to a clock domain. A locally clocked derivative needs a time base, a tie-breaking rule for simultaneous events, a definition of the latest available input, and a way to distinguish a repeated sample from a new event. A global transition in the packed model applies to every unit in its declared domain.

### 3.3 Memory, feedback and learning

A persistent signal can have at least three explanations. A circuit of active units may keep recirculating it. A decision stage may remember which threshold it last crossed. A structural change may cause a later stimulus to travel through a different set of contacts. A record of the last two activations alone does not identify which mechanism is operating.

**DESIGN** — Treat recurrence as a property of connectivity and repeated evaluation. Treat explicit hysteresis as a declared stateful rule. The packed elementary law has no additional trainable threshold or hidden counter. A boundary can keep external history while every unit remains governed by the same fixed law.

To test for hysteresis, bring two copies to identical current boundary inputs through different histories. Hold other relevant state fixed or account for it. A different output then identifies a dependency to investigate. To distinguish a delay from hysteresis, repeat slow rising and falling sweeps and measure switching levels after sufficient settling.

A negative feedback path can be implemented by an engine that reduces future excitation in response to an output. An abstaining source merely withholds a contribution under the omission rule. It can reduce interference without directing any correction toward a target.

## 4. Engine interfaces

**DESIGN** — The engine owns geometry, scheduling, routing and the interpretation of collective output. The generator owns manufacture. The following typed interfaces are a language-independent decomposition. Their names are suggestions. Each operation has observable inputs and effects.

| Operation | Inputs → result | Contract |
|---|---|---|
| `generate` | generator state, positive count → updated state, raw words | Preserve draw order. Assign no geometry. |
| `assemble` | 16 fresh words, placement → initialized plane | Populate address and role. Preserve intrinsic fields and initial phase. |
| `gather` | readable plane, slot, event, available samples → scalar | Resolve topology and missing input here. Never pass a neighbor pointer to the response law. |
| `respond` | scalar, offset, multiplier code, phase, fixed table → byte | Use the selected arithmetic. Equal arguments give equal results in deterministic engines. |
| `advance` | plane, event, inputs → committed plane | State exactly which version each consumer reads and when the phase flips. |
| `readout` | four ordered core bytes, optional boundary history → message, history | Define the output alphabet and every tie case. |
| `deliver` | published messages, route or field state, time → port samples | Define delay, combination, omission, expiry and multiplicity. |
| `supply` | requested count and destination → raw units or failure | Admit fresh units while running, with allocation recorded for replay. |
| `observe` | committed state and event → trace record | Observation must leave the trajectory unchanged. |

**EXAMPLE** — One complete breath in the two runnable definitions follows this order.

```mermaid
flowchart TD
  A["Prior messages"] --> C["Mix by port"]
  B["Sensory samples"] --> C
  C --> D["Inhale from snapshot"]
  D --> E["Commit and flip phase"]
  E --> F["Exhale from new snapshot"]
  F --> G["Commit and flip phase"]
  G --> H["Read four core values"]
  H --> I{"Boundary rule"}
  I -->|MEAN| J["Byte"]
  I -->|GATE| K["T, F or U"]
  J --> L["Next inbox"]
  K --> L
```

### 4.1 Local connectivity

A geometry specification answers two separate questions. Which cells can exchange activity inside a microplane? Which cells have a role at the Vexel boundary? Wrapping a local lattice removes dependence on an outer edge for neighbor lookup. The assembler can still designate four ports. Their privilege comes from the interface.

A bounded lattice, a wrapped lattice and an inward or outward sweep can all use the same units. For a bounded corner the divisor of a neighborhood mean depends on whether missing neighbors are omitted, replaced with zeros or reflected. A sweep must state whether the next ring sees freshly written values. These choices alter propagation time even with an identical table.

### 4.2 Between Vexels

**DESIGN** — A long-term objective is selective influence through compatible activity patterns. A static route map supplies a controlled comparison. It identifies potential contacts. A signal-dependent coupling law would determine whether, when and how strongly two structures influence one another through those contacts.

For a candidate shared medium, specify what each Vexel deposits, how the field persists or dissipates, which locations read it and how a field value becomes a scalar stimulus. If phase similarity controls coupling, define the observable from which phase is estimated, its units, the comparison window, the acceptance band and the response to an unmeasurable phase. The one-bit toggle alone supplies only two phase classes.

A restricted interface between two fields makes a useful experiment. Keep the number of contact ports small and record every crossing. Train or expose the fields separately, connect them, then disrupt the timing or exchange the contact signals. Measure whether the response depends on the organization of the signals after total activity and the number of active contacts have been held comparable.

### 4.3 Runtime changes and snapshots

**DESIGN** — The running system should be able to request new units independently of startup. A fresh unit has no position. An engine may place it into a new structure or hold it in a pool. A transfer of a functioning microplane has different consequences from generating a fresh plane with similar constants.

**OPEN** — A mobility experiment must state whether it moves intrinsic words only, a complete activity snapshot, or a structure including contacts and pending messages. It must define clock alignment at the destination. A copied plane and a moved plane are distinct experimental conditions.

For exact restart, save the architecture and engine versions, ordered planes, event position, routing or field state, pending messages with their ages, optional histories, environment position and any future generator state. Record whether a checkpoint precedes or follows publication. A 64-byte plane alone cannot recover an in-flight network. Verify by comparing uninterrupted and resumed trajectories at every subsequent commit.

## 5. Engine design choices

### 5.1 Information crossing the boundary

**OPEN** — Let `C = [c₀,c₁,c₂,c₃]` be the core activations observed on exhale. Their spatial order can matter. Four different readouts preserve different evidence.

| Readout | Payload before framing | Information retained | Information lost |
|---|---:|---|---|
| Ordered vector | 32 bits | Four magnitudes and their positions | Perimeter activity unless observed separately |
| Floor mean | 8 bits | Average level to one byte | Distribution and order |
| Ternary agreement | 2 bits in a fixed-width code | False, true or unresolved | Magnitudes and position unless separately logged |
| Direction and commitment | 2 bits | Leaning or saturated in either direction | Fine magnitude and a separate neutral state |

For example, `[0,0,255,255]` and `[127,127,127,127]` both yield the integer mean 127. A threshold at 128 yields a split in the first case and unanimous false in the second. No function of the mean alone can recover that distinction. Conversely, `[0,128,128,128]` has a mean of 96 and three high votes. A voting engine can transmit a true result even with a low mean.

### 5.2 Ternary participation

The central question is whether local disagreement should reduce a Vexel's influence elsewhere. A resolved false message can actively pull a receiver toward the lower end of its range. An unresolved message can leave the receiver to other influences. Preserve that difference through every stage, including decoding, averaging and fallback.

| Inputs at one receiving port | Omit unresolved | Count unresolved as 0 | Count unresolved as 128 |
|---|---:|---:|---:|
| `T, U` | 255 | 127 | 191 |
| `F, U` | 0 | 0 | 64 |
| `U, U` | No external sample | 0 | 128 |

The columns use floor means, `T = 255` and `F = 0`. A receiver that adds zero yet increments the divisor still attenuates the determinate source. For omission, exclude the unresolved item from both numerator and denominator. With an empty set the next step is an explicit fallback. The two example engines allow local activity to continue.

A source can issue a known `U` event while a disconnected source issues no event. Their immediate arithmetic effect can coincide. Retain their distinct traces for diagnosing participation, dropped data and timing.

### 5.3 Quaternary communication and hysteresis

**OPEN** — A separate candidate preserves weak evidence with a direction. Its four symbols can be used recursively by a group that emits the same alphabet it receives. One proposed two-bit mapping is as follows.

| Code | Symbol | Interpretation |
|---|---|---|
| `00` | LF | Leaning false |
| `01` | LT | Leaning true |
| `10` | SF | Saturated false |
| `11` | ST | Saturated true |

The low bit selects direction and the high bit selects commitment. There is no independent neutral symbol. In particular, `00` is meaningful. An implementation that also needs abstention must define a separate validity signal, a different alphabet or another explicit transport rule.

Four ordered two-bit inputs have 256 configurations. If the previous collective symbol also matters there are 1,024 cases. At two bits per result those tables occupy 64 and 256 bytes respectively. Neither table can distinguish magnitudes discarded before indexing. Classifying after a full-precision comparison is a different rule.

A complete quaternary derivative needs saturation bands, an initial direction, exact balance handling, and an update law for history. An optional hysteretic classifier might switch upward only at a high threshold and downward only at a lower one, retaining prior direction in between. That state belongs in the declared classifier. Document how the first sample in the band is resolved.

The two example engines keep the four raw magnitudes available for analysis. A quaternary derivative can use the same traces while its classifier is under development. A full feedback comparison must rerun the network because changing the message changes future inputs.

## 6. Experimental definitions

**EXAMPLE throughout §6** — The following two engines make the open choices explicit. They are small enough for a second implementation to reproduce exactly. Neither definition claims to be the definitive Vexafracta engine. Their purpose is to hold the local dynamics fixed while varying what crosses a boundary.

### 6.1 Evaluation and commit

Use one or more assembled 4 × 4 microplanes. Start each with the generated phase, previous and new fields. In this experiment `new` is the latest committed activation, abbreviated `A`. Bit 6 stays clear. Every cell is evaluated exactly once on each half of the breath. All reads during a half use its starting snapshot.

1. For each slot compute its north, south, west and east neighbors modulo 4 in each dimension. There are no diagonal contacts. Include the slot itself as a fifth sample.
2. Compute `b = floor((A_self + A_N + A_S + A_W + A_E) / 5)`. The largest sum is 1,275. Use at least 11 unsigned bits for the sum.
3. During inhale only, a present sample at that core port replaces `b` with its byte value. In all other cases use `b`. Call the result `x`. A driven zero is present.
4. Read `a`, `m` and `p` from the old word. Apply the exact equations below, using widened unsigned intermediates.
5. Write old `A` to `previous`, write `y` to `new`, clear bit 6 and flip bit 7. Retain address, class and both constants. Publish the updated plane as one logical commit.
6. Perform exhale with no port injection. Read the four core bytes after the exhale commit. Publish one message for the following breath.

```text
index = min(255, x + a)
q     = floor((L[index] + 128) / 257)
gain  = 1 when p = 0, otherwise max(1, m)
y     = min(255, q * gain)
```

Encoded multipliers 0 and 1 both implement unity in this example. That makes unity twice as frequent as any other individual multiplier under uniform codes. The code field itself remains unchanged. A derivative mapping codes 0–15 to gains 1–16 would have different dynamics and must identify that mapping.

Adding 128 before integer division by 257 rounds the scaled value to the nearest byte. Use a 32-bit temporary to avoid overflow on other possible tables. Here `L[0] = 162` and `L[255] = 65373`, so the rounded table runs from 1 to 254. A silent input can sustain a small internal response. Large gains can drive the final value to 255. These baseline effects must be accounted for in claims of spontaneous activity.

Each unit uses its pre-transition phase. Two commits restore the starting phase. A unit initialized with phase 1 applies its encoded gain on inhale and unity on exhale. A unit initialized with phase 0 applies unity on inhale and its encoded gain on exhale. Evaluating only on alternate transitions would change the law experienced by each unit.

### 6.2 Routing and delivery

Use one synchronous breath clock for this comparison. All Vexels start with an empty prior inbox. A route is a triple `[source, destination, port]` with zero-based Vexel indices and port ordinal 0–3. Each triple contributes exactly once per breath. Repeated triples repeat a contribution. Self-routes are allowed and observe the same latency as every other route.

At inhale each port accepts at most one external byte and any number of messages from the preceding exhale. Decode each as below, discard omissions and take the floor mean of all remaining samples. Give each delivered sample one equal share, including the sensory byte if present. Use a sum wide enough for `255 × number_of_samples`. If no sample survives, leave that port undriven. Use the local five-sample rule at that slot.

A published message is available for one following inhale. Expire the message after that opportunity. Publish the next inbox only when all planes finish exhaling. There is no instantaneous loop, implicit retransmission, structural adaptation, runtime random draw or hidden history in these examples.

### 6.3 Boundary definitions

| Definition | Publish after exhale | Decode at a receiver |
|---|---|---|
| `MEAN` | `floor(sum(C) / 4)` | Use that byte as one sample |
| `GATE` | Count values ≥128. Counts 0 or 1 yield `F`, 2 yields `U`, 3 or 4 yield `T` | `F` gives 0, `T` gives 255, `U` supplies no sample |

The threshold comparison includes 128. The result `U` reports a split even when one pair is more extreme than the other. A 3-to-1 majority is sufficient. The symbolic values are explicit in the reference. A binary wire representation would require a declared encoding and a policy for an unused code.

The two definitions share a geometry, stimulus rule, response law, seed convention and latency. They differ in both abstention and the magnitude sent for agreement. To isolate the effect of abstention, use the additional control in §8.2.

## 7. Worked examples

### 7.1 A single VNUnit through both events

Begin with the 16 words returned by `vnugen 16 0` with an output filename supplied to the CLI. Use the assembly in §2.2. Drive the four core slots with `[0,85,170,255]` for one inhale. Inspect slot 6, the second port.

| Stage | Calculation | Result |
|---|---|---|
| Generated | Raw slot 6 | `0xBE000000` |
| Assembled | Add core class and address 6 | `0xBE000016` |
| Inhale | Input 85, offset 14, index 99, table value 13586, rounded 53, phase 0 | `0xBE350096` |
| Exhale gather | Self 53, north 1, south 254, west 1, east 3. Sum 312 divided by 5, rounded down | 62 |
| Exhale response | Index 76, table value 5334, rounded 21, phase 1, multiplier 11 | 231 |
| Exhale commit | Previous 53, latest 231, phase 0 | `0xBEE73516` |

The last word preserves both intrinsic nibbles. The low byte has returned to its assembled value. The two middle bytes retain distinct moments of the response.

### 7.2 One driven breath followed by one free breath

**OBSERVED** — The table shows the ordered central samples from that same run. The full packed state after each half has a digest in §12.

| Breath | Commit | Input to central ports | Core after commit | MEAN | GATE |
|---:|---|---|---|---:|---|
| 1 | Inhale | [0, 85, 170, 255] | [1, 53, 237, 254] | — | — |
| 1 | Exhale | Internal | [17, 231, 255, 255] | 189 | T |
| 2 | Inhale | All undriven | [88, 91, 132, 237] | — | — |
| 2 | Exhale | Internal | [21, 255, 255, 255] | 196 | T |

The second breath demonstrates a response after removal of the external stimulus. A second active breath alone cannot establish learning. A faithful port must also match the 12 surrounding slots. A coincidentally correct label can conceal incorrect state.

### 7.3 A split decision at the interface

**OBSERVED** — Reset two Vexels, A from seed 0 and B from seed 42. Route A's message once to each of B's four ports. Give B no separate sensory drive. Give A four copies of 100 on breath 1, four copies of 140 on breath 2 and no drive on breath 3. There are no reverse routes.

| Breath | A core after exhale | A publishes MEAN / GATE | B core in MEAN | B core in GATE |
|---:|---|---|---|---|
| 1 | [12, 143, 96, 156] | 101 / U | [1, 2, 1, 4] | [1, 2, 1, 4] |
| 2 | [135, 255, 255, 255] | 225 / T | [117, 55, 108, 136] | [1, 2, 1, 4] |
| 3 | [138, 255, 255, 255] | 225 / T | [219, 232, 216, 255] | [215, 222, 213, 255] |

On breath 1 the two runs agree at B because both inboxes started empty. On breath 2 the mean drives B with 101 while the split leaves B to its local activity. On breath 3 a resolved true reaches B in the gated run. Abstention has withheld one contribution without disconnecting A, resetting B or removing the route. Whether the withheld contribution was interference or useful information depends on the task.

### 7.4 A threshold-sensitive case

**OBSERVED** — With a fresh seed-0 Vexel for each trial, four copies of 103 give `[15,187,120,195]` on first exhale. Four copies of 104 give `[16,187,128,221]`. One core value reaches 128 exactly. The result changes from `U` to `T`. A port using a strict greater-than test fails the second case.

## 8. Experiments

### 8.1 What this draft actually measured

**OBSERVED** — For each drive level below, instantiate 256 independent one-Vexel trials using integer seeds 0 through 255 inclusive. Start each trial from its fresh generated words. Apply the same drive byte to all four ports for one inhale, exhale once, and count high votes. No inter-Vexel routes participate.

| Drive | 0 high | 1 high | 2 high | 3 high | 4 high |
|---:|---:|---:|---:|---:|---:|
| 0 | 256 | 0 | 0 | 0 | 0 |
| 85 | 85 | 92 | 72 | 2 | 5 |
| 100 | 31 | 87 | 85 | 32 | 21 |
| 128 | 0 | 7 | 63 | 73 | 113 |
| 140 | 0 | 1 | 9 | 56 | 190 |
| 170 | 0 | 0 | 0 | 0 | 256 |
| 255 | 0 | 0 | 0 | 0 | 256 |

The middle column counts abstentions for `GATE`. At drive 100, 85 of the 256 trials abstained, 118 returned false and 53 returned true. Drive 170 already produces unanimity in this sample. This is a useful warning about response compression at high drive. It motivates a gain comparison before interpreting a large fraction of true messages as coherent pattern recognition.

These are deterministic test cases for one proposed law, one initialization scheme and one stimulus geometry. They do not estimate a general success rate. The reference program recomputes the table as part of its checks.

### 8.2 Does abstention protect a stronger signal?

**OPEN experiment** — Use two sources feeding one receiver. Give source A a repeatable target pattern. Give source B an independent stimulus that frequently splits its four central votes. Use identical source histories across conditions and initially disable return paths from the receiver.

1. Run A alone to obtain the receiver's comparison trajectory.
2. Deliver the ordinary means of A and B.
3. Deliver the same means except that B contributes nothing on splits. This isolates omission while keeping resolved magnitudes unchanged.
4. Repeat with B contributing zero on splits. This detects accidental dilution.
5. Run full `GATE` to measure the additional effect of mapping determinate messages to the endpoints.
6. Exchange the roles or make B's weak pattern the target. A rule that suppresses useful weak evidence can look attractive in the first test.

Record per-port contributor counts and samples, the fraction of abstentions, and the mean absolute deviation of the receiver's four core activations from the A-only trace. For `T` breaths the latter is the sum of absolute differences over all ports and breaths divided by `4T`. Also measure response lag and recovery following a switch in the target. A quiet, unresponsive receiver can score well on a single interference metric.

### 8.3 Does a network establish its own timing?

Run a coupled pair, an uncoupled pair with the same clocks, and a pair with replayed or time-shuffled messages. Repeat with a common stimulus removed. Capture half-step activations, the scheduler phase and each transmitted symbol. Apply a brief perturbation to one side only.

Look for a reproducible phase relationship in **activity** that disappears when the coupling is removed and reappears after a perturbation. Check for multiple stable rhythms, transient locking, dead states and runaway saturation. Identical clocks or common drive can produce correlated outputs without transfer. Distinct clocks require comparing observations in a shared measurement time frame.

### 8.4 Does experience persist?

Prepare two copies of the same initial network. Expose one to a structured input sequence and the other to a matched control. Apply identical probes. Then repeat after separately clearing the pending messages, fast activations, decision history and any structural modifications. Preserve the creation constants throughout. Record which intervention erases the effect.

A dependence on prior stimulation establishes history dependence under those conditions. A learning claim also needs a task, a comparison, retention criteria and performance on new probes. Record any external selection or reinsertion of high-performing structures, so an improvement attributable to the manager can be distinguished from one produced by the substrate.

### 8.5 Implementation checks before scaling

- Validate every packed field and the generator stream before comparing network behavior.
- Compare all 16 words after each commit with a scalar implementation. Reverse the cell traversal and permute independent Vexel scheduling.
- Test an undriven port against a driven zero, a split against false, and loss of a route against a reported split.
- Test the corners of the wrap separately. Slot 0 has neighbors 12, 4, 3 and 1. A linear increment at slot 3 must wrap east to 0.
- Check whether clearing a work flag can suppress an update whose stimulus is unchanged but whose phase has changed. A phase-dependent gain can invalidate that optimization.
- For a parallel implementation, place the synchronization boundary wherever data visibility requires it. Storage-lane adjacency is insufficient evidence of causal independence.
- Measure time per committed unit, bytes transferred, scratch memory, active fraction and trace overhead separately. Compare optimized and full evaluation using the same stimulus tape and seed.

## 9. Handoff to an engine designer

Use the following as a compact assignment for another AI or an engineer who has only this file.

> Derive a Vexafracta engine that accepts the packed generator stream in §2. Name every policy you choose. Preserve the dimensional independence of the VNUnit and the immutability of its response constants. Implement the scalar reference behavior first or identify precisely which rules you are replacing. Give an update equation and a causal schedule. State what a receiver does with a resolved false, an abstention and an empty inbox. Produce one worked breath with intermediate words, then a two-Vexel trace. Describe a control that could falsify the expected benefit. Keep experimental observations separate from claims about the architecture.

### 9.1 Decision register for a derivative

| ID | Required declaration | Example selection in this file |
|---|---|---|
| D01 | Shape, ordering, port placement | Row-major 4 × 4, 5/6/9/10 |
| D02 | Neighborhood, wrap, self term and accumulation | Orthogonal torus plus self, integer mean |
| D03 | Response order, code 0, widths, narrowing | Offset then LUT, rounded byte, phase-dependent gain, saturation |
| D04 | Phase clock, read version, write visibility | Two synchronous snapshot commits per breath |
| D05 | Injection, retention and no-input behavior | Replace drive at a present port, otherwise local recurrence |
| D06 | Collective readout, thresholds, ties, history | Floor mean or ≥128 votes with 2–2 abstention |
| D07 | Coupling, fan-in, transit time, expiration | Explicit routes, mean of present samples, one breath |
| D08 | Stale/processed semantics and skip logic | Bit clear, evaluate everything |
| D09 | Growth, transfer, retention and random draws | Fixed membership during these trials, initialization only |
| D10 | Environment, observation, replay and controls | Input tape, seeds, event traces and state digests |

When proposing a different definition, specify the affected IDs, any extra state and its reset value, the expected change in observations, and a counterexample or failure condition. A useful first derivative changes one decision while keeping the other nine reproducible. Record secondary changes if a decision cannot be varied independently.

### 9.2 Acceptance criteria

A **format-compatible** implementation passes the packed generation and assembly checks. A **reference-compatible** implementation also matches the selected example's intermediate states, outputs and network timing. An **experimental derivative** may produce different dynamics. It should still pass every unchanged contract and supply replacement vectors for changed behavior. None of these labels certifies that a network learns.

The precision of a handoff can be judged by a practical test. Give two implementers only this document, the same chosen definition and the same input. The first differing bit, event or message should identify a specific disagreement they can locate and resolve.

## 10. Machine contract

The three fenced blocks tagged `json` appear in a fixed order. They contain the contract, the lookup table and the test vectors. Parse them as separate JSON objects. Their keys distinguish the packed format from the experimental choices. A consumer that cannot implement a policy should report the unsupported field instead of selecting a silent default.

```json
{
  "document": "Vexafracta",
  "revision": "0.1",
  "format": {
    "word_bits": 32,
    "byte_order": "little",
    "header_bytes": 0,
    "unit_bytes": 4,
    "units_per_vexel": 16,
    "vexel_bytes": 64,
    "fields_lsb_width": {
      "address": [0, 4],
      "position": [4, 2],
      "status": [6, 1],
      "phase": [7, 1],
      "previous": [8, 8],
      "new": [16, 8],
      "offset": [24, 4],
      "multiplier_code": [28, 4]
    },
    "roles": {"unassigned": 0, "core": 1, "corner": 2, "edge": 3},
    "immutable": ["offset", "multiplier_code"],
    "creation_variable_mask": "0xFF000080",
    "creation_clear_mask": "0x00FFFF7F",
    "generator": "SplitMix64",
    "draws_per_unit": 1
  },
  "design": {
    "unit_receives_coordinates": false,
    "response_table_entries": 256,
    "primitive_signal_arithmetic": "unsigned_saturating",
    "phase_flip_at_each_transition": true,
    "core_port_count": 4,
    "ingress": "inhale",
    "candidate_readout": "exhale"
  },
  "example": {
    "status": "experimental",
    "modes": ["MEAN", "GATE"],
    "shape": [4, 4],
    "address_order": "row_major_zero_based",
    "ports": [5, 6, 9, 10],
    "corners": [0, 3, 12, 15],
    "local_offsets_rc": [[0,0], [-1,0], [1,0], [0,-1], [0,1]],
    "wrap_rows": true,
    "wrap_columns": true,
    "gather": "floor_mean",
    "stimulus": "replace_at_driven_core_during_inhale",
    "empty_port": "use_local_gather",
    "index": "min(255,x+offset)",
    "quantize": "floor((lut_u16[index]+128)/257)",
    "gain_phase_0": "1",
    "gain_phase_1": "max(1,multiplier_code)",
    "store": "min(255,quantized*gain)",
    "clock": "synchronous",
    "events": ["inhale", "exhale"],
    "read": "pre_event_new",
    "commit": "simultaneous",
    "phase_used": "pre_event",
    "phase_flip": "after_each_event",
    "previous_after_commit": "pre_event_new",
    "status_bit": 0,
    "skip": false,
    "publish": "after_exhale_commit",
    "MEAN": {"operation": "floor_mean", "decode": "identity"},
    "GATE": {
      "vote_one_if_at_least": 128,
      "symbol_by_count": ["F", "F", "U", "T", "T"],
      "decode": {"F": 0, "T": 255, "U": null}
    },
    "route": ["source_index", "destination_index", "port_ordinal"],
    "route_delay_breaths": 1,
    "delivery_opportunities": 1,
    "mix": "floor_mean_excluding_null",
    "empty_mix": null,
    "initial_inbox": null,
    "runtime_randomness": false,
    "structural_change": false
  },
  "open_for_derivation": [
    "response_order_and_gain", "phase_gating", "status_semantics",
    "topology", "clock_domains", "input_combination", "readout",
    "history", "abstention_transport", "coupling", "structural_adaptation"
  ]
}
```

## 11. Lookup table

The table is the integer sequence from the VexelNet sigmoid header. Array index 0 selects the first entry. The first SHA-256 digest covers 256 consecutive unsigned 16-bit little-endian values without padding. The second covers 256 bytes after the example's rounding rule. These checksums identify the numeric data independently of Markdown spacing or host endianness.

```json
{"lut_u16": [
  162, 170, 178, 187, 196, 205, 215, 225,
  236, 247, 259, 271, 284, 298, 312, 327,
  343, 360, 377, 395, 414, 434, 454, 476,
  499, 523, 548, 574, 601, 630, 660, 691,
  724, 759, 795, 833, 872, 914, 957, 1002,
  1050, 1100, 1152, 1206, 1263, 1323, 1385, 1451,
  1519, 1590, 1665, 1743, 1825, 1910, 1999, 2093,
  2190, 2292, 2398, 2509, 2625, 2747, 2873, 3005,
  3143, 3287, 3437, 3594, 3757, 3927, 4104, 4289,
  4482, 4682, 4891, 5108, 5334, 5569, 5814, 6068,
  6332, 6607, 6892, 7187, 7494, 7812, 8142, 8483,
  8837, 9203, 9581, 9973, 10377, 10795, 11226, 11670,
  12129, 12601, 13087, 13586, 14100, 14628, 15170, 15725,
  16295, 16878, 17474, 18084, 18706, 19341, 19989, 20649,
  21320, 22002, 22695, 23399, 24111, 24833, 25563, 26300,
  27044, 27795, 28551, 29311, 30075, 30842, 31611, 32382,
  33153, 33924, 34693, 35460, 36224, 36984, 37740, 38491,
  39235, 39972, 40702, 41424, 42136, 42840, 43533, 44215,
  44886, 45546, 46194, 46829, 47451, 48061, 48657, 49240,
  49810, 50365, 50907, 51435, 51949, 52448, 52934, 53406,
  53865, 54309, 54740, 55158, 55562, 55954, 56332, 56698,
  57052, 57393, 57723, 58041, 58348, 58643, 58928, 59203,
  59467, 59721, 59966, 60201, 60427, 60644, 60853, 61053,
  61246, 61431, 61608, 61778, 61941, 62098, 62248, 62392,
  62530, 62662, 62788, 62910, 63026, 63137, 63243, 63345,
  63442, 63536, 63625, 63710, 63792, 63870, 63945, 64016,
  64084, 64150, 64212, 64272, 64329, 64383, 64435, 64485,
  64533, 64578, 64621, 64663, 64702, 64740, 64776, 64811,
  64844, 64875, 64905, 64934, 64961, 64987, 65012, 65036,
  65059, 65081, 65101, 65121, 65140, 65158, 65175, 65192,
  65208, 65223, 65237, 65251, 65264, 65276, 65288, 65299,
  65310, 65320, 65330, 65339, 65348, 65357, 65365, 65373
],
"sha256_u16le": "e09621e434dbf87a9d1cd89a70bbbca12f8c688ee2e414bf03de6a7f3102b468",
"sha256_q8": "447d02937a5b52f3ea782ea7f2c8a32cf9b51f64b4546828b91b0341a53685c1"
}
```

## 12. Test vectors

Use decimal unless a string is expressly hexadecimal. Digests cover the packed bytes in address order, without a header. In `unit`, each row gives `[x, offset, multiplier_code, phase, expected_y]`. In `trace`, `drive: null` denotes the exhale call. A list of four nulls denotes an undriven inhale. In `outputs`, each row gives `[core, expected_MEAN, expected_GATE]`. The first five rows exercise all vote counts from 0 to 4.

In `network`, start the two planes from independent seeds 0 and 42 and clear the prior inbox at the beginning of each mode. Carry state across frames within that mode. Each external array has one four-port array per Vexel. The cores and publications follow the exhale commit. The rows in `sweep` give the stimulus and five count bins reported in §8.1.

```json
{
  "seed0_sha256": "8703e703adf3fb4c1147e5960a617cdd347542e3eb7dcda8f48128a3302651c7",
  "unit": [
    [0, 0, 0, 1, 1],
    [127, 0, 0, 0, 126],
    [127, 1, 0, 1, 129],
    [255, 15, 1, 1, 254],
    [128, 0, 2, 1, 255],
    [100, 0, 3, 0, 55],
    [100, 0, 3, 1, 165],
    [255, 15, 15, 1, 255]
  ],
  "trace": [
    {"stage": "I1", "drive": [0, 85, 170, 255], "core": [1, 53, 237, 254], "sha256": "f25a1b9f5adb970cdfa7abf94dc7d0d11f93e8530dd36d6a8726860c7bbb4b79"},
    {"stage": "E1", "drive": null, "core": [17, 231, 255, 255], "sha256": "8ecff0631d00e59b171e3cec14e507ae3e5c897f1ab49dbc149463135007d828"},
    {"stage": "I2", "drive": [null, null, null, null], "core": [88, 91, 132, 237], "sha256": "e9eb93d97a2f59bf6c96a473a2d738874c67b07971ee61abeb684167a9fd4037"},
    {"stage": "E2", "drive": null, "core": [21, 255, 255, 255], "sha256": "c4ac65db8db8e2f0bb0069d24f3a4e63234be97f9343d61ee847e8d75520a68d"}
  ],
  "outputs": [
    [[1, 11, 8, 13], 8, "F"],
    [[1, 121, 80, 130], 83, "F"],
    [[12, 143, 96, 156], 101, "U"],
    [[29, 255, 232, 255], 192, "T"],
    [[135, 255, 255, 255], 225, "T"],
    [[127, 128, 127, 128], 127, "U"],
    [[0, 128, 128, 128], 96, "T"],
    [[0, 0, 255, 255], 127, "U"]
  ],
  "network": [
    {"mode": "MEAN", "routes": [[0, 1, 0], [0, 1, 1], [0, 1, 2], [0, 1, 3]],
     "frames": [
       {"external": [[100, 100, 100, 100], [null, null, null, null]], "cores": [[12, 143, 96, 156], [1, 2, 1, 4]], "published": [101, 2]},
       {"external": [[140, 140, 140, 140], [null, null, null, null]], "cores": [[135, 255, 255, 255], [117, 55, 108, 136]], "published": [225, 104]},
       {"external": [[null, null, null, null], [null, null, null, null]], "cores": [[138, 255, 255, 255], [219, 232, 216, 255]], "published": [225, 230]}
     ]},
    {"mode": "GATE", "routes": [[0, 1, 0], [0, 1, 1], [0, 1, 2], [0, 1, 3]],
     "frames": [
       {"external": [[100, 100, 100, 100], [null, null, null, null]], "cores": [[12, 143, 96, 156], [1, 2, 1, 4]], "published": ["U", "F"]},
       {"external": [[140, 140, 140, 140], [null, null, null, null]], "cores": [[135, 255, 255, 255], [1, 2, 1, 4]], "published": ["T", "F"]},
       {"external": [[null, null, null, null], [null, null, null, null]], "cores": [[138, 255, 255, 255], [215, 222, 213, 255]], "published": ["T", "T"]}
     ]}
  ],
  "sweep": [
    [0, [256, 0, 0, 0, 0]],
    [85, [85, 92, 72, 2, 5]],
    [100, [31, 87, 85, 32, 21]],
    [128, [0, 7, 63, 73, 113]],
    [140, [0, 1, 9, 56, 190]],
    [170, [0, 0, 0, 0, 256]],
    [255, [0, 0, 0, 0, 256]]
  ]
}
```

## 13. Executable reference

This Python 3.10+ program uses only the standard library. Copy the **contents** of the following Python block into `verify.py` and pass this Markdown file as its sole argument. The program reads the three JSON blocks, uses the equations in §6 and checks the vectors. Run with assertions enabled. The script performs no network access and writes no files.

```sh
python3 verify.py Vexafracta_Architecture_and_Engine_Definitions.md
```

The program is a small, deliberately scalar implementation of the two examples. It has no dependency on the C generator. To implement a separate port, compare generated bytes, then slot 6, then full half-step digests, and finally the two-Vexel frames. The contract block is descriptive. Editing a policy string alone does not reprogram the evaluator.

```python
import hashlib, json, struct, sys
from pathlib import Path

def blocks(text, lang):
    for part in text.split("\n```" + lang + "\n")[1:]:
        yield part.split("\n```", 1)[0]

doc = Path(sys.argv[1]).read_text(encoding="utf-8")
spec, data, cases = (json.loads(s) for s in blocks(doc, "json"))
L = data["lut_u16"]
PORTS = tuple(spec["example"]["ports"])
MASK = (1 << 64) - 1

def digest(buf):
    return hashlib.sha256(buf).hexdigest()

def generate(n, seed):
    assert n > 0 and 0 <= seed <= MASK
    out = []
    for _ in range(n):
        seed = (seed + 0x9E3779B97F4A7C15) & MASK
        z = seed
        z = ((z ^ (z >> 30)) * 0xBF58476D1CE4E5B9) & MASK
        z = ((z ^ (z >> 27)) * 0x94D049BB133111EB) & MASK
        r = (z ^ (z >> 31)) >> 32
        out.append(((r & 255) << 24) | (((r >> 8) & 1) << 7))
    return out

def assemble(raw):
    assert len(raw) == 16
    assert all(0 <= u <= 0xffffffff and (u & 0x00ffff7f) == 0 for u in raw)
    def role(i):
        return 1 if i in PORTS else 2 if i in (0, 3, 12, 15) else 3
    return [u | (role(i) << 4) | i for i, u in enumerate(raw)]

def current(u):
    return (u >> 16) & 255

def core(plane):
    return [current(plane[i]) for i in PORTS]

def respond(x, offset, code, phase):
    q = (L[min(255, x + offset)] + 128) // 257
    return min(255, q * (max(1, code) if phase else 1))

def half(old, drive=None, order=range(16)):
    assert len(old) == 16 and sorted(order) == list(range(16))
    inputs = {} if drive is None else dict(zip(PORTS, drive, strict=True))
    new = [0] * 16
    for i in order:
        r, c = divmod(i, 4)
        ids = (i, (i+4)%16, (i-4)%16, 4*r+(c+1)%4, 4*r+(c-1)%4)
        x = inputs.get(i)
        if x is None:
            x = sum(current(old[k]) for k in ids) // 5
        assert type(x) is int and 0 <= x <= 255
        u = old[i]
        y = respond(x, (u >> 24) & 15, u >> 28, (u >> 7) & 1)
        new[i] = ((u & 0xff0000bf) ^ 128) | (current(u) << 8) | (y << 16)
    return new

def publish(values, mode):
    if mode == "MEAN":
        return sum(values) // 4
    assert mode == "GATE"
    votes = sum(x >= 128 for x in values)
    return "T" if votes >= 3 else "F" if votes <= 1 else "U"

def mix(samples):
    live = [x for x in samples if x is not None]
    return sum(live) // len(live) if live else None

def receive(message):
    if type(message) is int and 0 <= message <= 255:
        return message
    return {"T": 255, "F": 0, "U": None, None: None}[message]

def step(planes, inbox, external, routes, mode):
    # Each route is (source Vexel, destination Vexel, destination port ordinal).
    n = len(planes)
    assert n == len(inbox) == len(external) and all(len(e) == 4 for e in external)
    samples = [[[x] for x in e] for e in external]
    for src, dst, port in routes:
        assert 0 <= src < n and 0 <= dst < n and 0 <= port < 4
        samples[dst][port].append(receive(inbox[src]))
    mid = [half(p, [mix(s) for s in row]) for p, row in zip(planes, samples)]
    done = [half(p) for p in mid]
    return done, [publish(core(p), mode) for p in done]

def check():
    assert len(L) == 256 and PORTS == (5, 6, 9, 10)
    assert digest(struct.pack("<256H", *L)) == data["sha256_u16le"]
    assert digest(bytes((v+128)//257 for v in L)) == data["sha256_q8"]
    used = 0
    for shift, width in spec["format"]["fields_lsb_width"].values():
        mask = ((1 << width) - 1) << shift
        assert not (used & mask)
        used |= mask
    assert used == 0xffffffff
    raw = generate(16, 0)
    assert digest(struct.pack("<16I", *raw)) == cases["seed0_sha256"]
    assert all((u & 0x00ffff7f) == 0 for u in generate(1003, 42))
    p = assemble(raw)
    for row in cases["trace"]:
        d = row["drive"]
        z = half(p, d)
        assert z == half(p, d, range(15, -1, -1))
        assert all(((a ^ b) & 0xff0000ff) == 128 for a,b in zip(p,z))
        assert all(current(a) == ((b >> 8) & 255) for a,b in zip(p,z))
        assert core(z) == row["core"]
        assert digest(struct.pack("<16I", *z)) == row["sha256"]
        p = z
    for row in cases["outputs"]:
        assert [publish(row[0], k) for k in ("MEAN", "GATE")] == row[1:]
    assert all(respond(*row[:4]) == row[4] for row in cases["unit"])
    assert mix([receive(x) for x in ("T","U")]) == 255
    assert mix([receive(x) for x in ("T","F")]) == 127
    assert mix([receive("U")]) is None
    for case in cases["network"]:
        planes = [assemble(generate(16, s)) for s in (0, 42)]
        inbox = [None, None]
        for frame in case["frames"]:
            planes, inbox = step(planes, inbox, frame["external"],
                                 case["routes"], case["mode"])
            assert list(map(core, planes)) == frame["cores"]
            assert inbox == frame["published"]
    for drive, expected in cases["sweep"]:
        counts = [0] * 5
        for seed in range(256):
            p = assemble(generate(16, seed))
            values = core(half(half(p, [drive] * 4)))
            counts[sum(v >= 128 for v in values)] += 1
        assert counts == expected
    print("PASS: generator sample, LUT, local response, plane trace, boundary, network, sweep")

if __name__ == "__main__":
    check()
```

## 14. Compatibility references

The binary and numeric references below are pinned to one [VexelNet source tree](https://github.com/jginder1969/VexelNet/tree/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b). The examples are self-contained and can be evaluated offline.

| Subject | Project reference | Scope |
|---|---|---|
| Architecture | [VexelNet overview](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/README.md) | Local rules, computation budget and interaction through compatible dynamics |
| Data | [VNUnit data specification](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/Vexafracta_VNUnit_Data_Spec.md) | Packed fields, role codes, size and phase |
| Creation | [Shared generator](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/vnugen_common.h), [seeded units](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/vnugen.c), [fresh Vexels](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/vexelgen.c) | Generator behavior and stream order |
| Nonlinearity | [Sigmoid table](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/sigmoid_lut.hpp) | Exact 16-bit entries. The narrowing rule belongs to the examples. |
| Collective output | [Vexel engine design](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/Vexel_Engine_Discussion_2026-12-19.md) | Central ingress, candidate ternary readout and unresolved rules |

The project's separate [SYCL device and tile prototype](https://github.com/jginder1969/VexelNet/blob/df834cf4f536ebdaa25ac5bd0b70bc5e69a8d66b/vex_main.cpp) uses a different execution structure. Its device tile geometry and eight-byte record must be kept separate from the four-byte VNUnit stream. A compute backend can unpack words into a working representation if it can restore the agreed data and preserve the selected transition semantics.

**Scope of verification.** The C generator checks, scalar transitions, two-Vexel example and seed sweep exercise the definitions given here. A GPU engine, self-directed structural change, learned task performance, emergent resonance and beneficial interference suppression remain experimental work.
