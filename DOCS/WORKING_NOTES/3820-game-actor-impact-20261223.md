# Actor impact dispatch - 2026-12-23

func_151C329C takes a point, a channel byte and a signed request. Thirteen direct call sites in twelve functions include two calls in func_1510558C and the direct effect path recovered in [Note 3819](3819-game-actor-hit-20261223.md). No aligned function pointer appeared in the extracted retail image.

The function first submits a composite burst with base count 5 and range 7. It then builds a particle with equal extents, a randomized lifetime and two independent flag bits. Finally it truncates the current coordinates for an integer-position effect. Each submission rereads the point. The two flag draws use separate statements to preserve random-number order across compilers.

The composite fields follow generated_11C2B0.c and generated_124920.c. The particle layout follows func_150B5E34 in generated_E2DA0.c. Both use the existing struct17 position layout here.

## Matching and verification

- IDO emits 271 words, 17 relocation bindings and a 320-byte frame. All 44 differences were checked against register substitutions, two private flag spill offsets and independent argument load and store order. The first flag spills at 0x44 instead of 0x40. The 44 appended guards bring the total to 93,605. A single expression saved two guards but left the random draw order unspecified.
- Retail, raw and padded MIPS each passed 832 cases entering at all 13 call instructions with controlled inputs and real delay slots. The harness checked helper order, initialized packet fields, argument forwarding, saved register and stack return. Controlled helpers changed the point between submissions. Tests included unsigned remainders, all four flag combinations and truncation toward zero.
- Native builds at -O0 and -O2 passed all 256 channels each and rejected mutations to the count, extent multiplier, flag and coordinate source.
- Production Make rebuilt one owner. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,769 converted functions matched with no address drift.
- All 541 original slots verified. The 282 remaining assembly entries span 236,476 bytes with 144 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
