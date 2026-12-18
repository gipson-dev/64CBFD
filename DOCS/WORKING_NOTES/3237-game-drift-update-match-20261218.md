# 3237 - Drift update

Recovered `func_151022AC` in `generated_12DAB0.c`. The callback takes its owner in a0, updates state at offset 0x110 and returns 1. The table at 0x80089DDC contains its address. This establishes registration only. The caller's other arguments and the on-screen effect remain unverified.

The phase goes through `func_15144B68`. The second angle wraps in steps of 65536. Independent timers select new rate and level targets. The optional resources at state offsets 0x28, 0x2C and 0x34 consume additional random draws. The routine also copies the owner's level byte to resources 0x28 and 0x24 when present.

## Match evidence

- IDO emits all 210 words and the 48-byte frame directly. Saving the phase result locally lets IDO load the external 32767.0f threshold before storing the phase. Testing each pointer before saving it across a call reproduces the register lifetimes. No guards or Makefile changes were needed.
- Both compiler profiles and the padded object retained the other 22 functions and their constant pools. The primary pass supplies this function. The secondary pass still supplies `func_151026BC`. All 22 relocation sites and five pairs of link checks passed.
- With modeled helpers, retail, raw, compact, padded and linked MIPS agreed on calls and writes for 128 ordinary cases and three conversion probes. They reached 209 instructions. Word 166 is bypassed by the branch-likely delay slot or by the unconditional branches in the fallback. Native 32-bit C agreed on the 128 ordinary cases at -O0, -O2 and -O3 and detected six mutations. The outlying conversion probes are guest-only.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `295e0480aa20e0251f38159c1481dfd0750898e8177e8c40843a8518689fdd12`.
- The sibling port already registers the 0x348-byte overlay slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,201 / 5,527 overall (94.10%) and 4,528 / 4,854 Game (93.28%). Another 50 matches reach 5,251.
