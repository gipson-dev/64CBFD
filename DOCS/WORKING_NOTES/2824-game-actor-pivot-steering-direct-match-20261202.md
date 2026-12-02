# 2824 - Actor pivot steering direct C match

Accepted 2026-12-02. `func_1512D390` in `generated_15A840.c` replaces its
zero-return placeholder with the complete actor steering routine. All
**115 body words /460 bytes emit directly from C**, retaining the original
**32-byte frame** and one zero alignment word in the464-byte retail slot.
No guards, insertions, omissions, shared headers or compiler-profile changes.

Production: **4,799/5,525 (86.86%) total**, Game **4,126/4,852 (85.04%)**.
Init remains492/492, Debugger181/181; zero address drift,726 still different.
**174 more matches to4,973/5,525 for90%.** Conversion rows and converted-byte
coverage remain unchanged. The wider90% goal stays active.

## Interface and behavior

VA `1512D390..1512D55C`, alignment through1512D560; prepared body
`15A840..15AA0C`, complete slot through15AA10. Original body SHA-256
`8f04e6ab62855755fca5788c38288e020cb1bc021a7269a5a54a059731e97e26`.
The interface is `void func_1512D390(u8 *actor)`. The source retains the original
function name, uses a named embedded steering-state layout, and comments the
recovered role. Opaque actor fields follow the existing byte-pointer convention.

Read input halfword through actor+0x36C. With either low two input bits set and
actor+0x84 bit21 clear, do nothing if actor+0x698 is nonzero. Otherwise set the
direction at+0x6B0 to+1 for input bit0, or-1; increment the unsigned tick word
at+0x6C0 with retail wraparound; add `direction *0.5f *D_800BE9A4` to angle
at+0x6C4 and clamp it to[-10,+10]. Actor+0x2C bit10 forces ticks20 and skips
rotation. Otherwise rotate the in-place point at+0x2F8 about pivot+0x2A4 by
`angle *D_800BE9A4 /2.5f`.

Without eligible input, a nonzero angle is damped by subtracting
`angle *D_800A36E0 *D_800BE9A4`, then the point rotates by the same scaled
angle. The frozen damping constant is **3E4CCCCD (binary32 0.2)**. Signed zero,
operation grouping, live global reloads and the distinct busy/lock paths remain.

The sole aligned prepared-image JAL is150464 / VA15122FB4, in the original
261-word `func_15122C5C`. Its actual two-instruction window passes the saved
actor in the JAL delay slot; the following call ignoresV0. No aligned literal
pointer to the target was found. The production caller remains its untouched
placeholder; the window does not qualify that complete surrounding routine.
The55-word `func_1508EF80` rotation helper already matches production exactly
and retains its `void (f32 *,f32 *,f32,f32 *)` ABI. No caller/provider changes.

## Qualification

- The untouched single-function owner reproduces production through the stock
  three-stage IDO/generated-padding/GNU-AS route atO2/g3/mips2/o32. The initial
  source emits114 words. Restoring actor-relative direction accesses and the
  nested clamp value expression yields all115 original words and every original
  relocation binding directly, with the original frame and literal-pool state.
- Both complete padders equal an independent original-ASM substitution byte for
  byte. There are no copied owner neighbors or GLOBAL_ASM references. The entire
  guard manifest, layouts, headers, Makefile and conversion CSV remain unchanged.
- **1,578 guest cases /6,312 executions** compare original, rawC and both padded
  streams against an independent binary32 memory model. All actor/public bytes,
  calls and ordered accesses agree. Inputs cover every low byte with upper-bit
  samples, all32 actor flag bits, busy/lock gates, clamp boundaries, signed zero,
  positive/zero/negative frame steps, tick wrap, helper mutations, two stack phases
  and guest-only overlapping control halfwords.
- Coverage is112/115 instructions in all four streams. Retail1512D480,
  1512D4A0 and1512D4D8 are unreachable duplicates bypassed by the adjacent
  branch/branch-likely paths, and are retained. **252 fault-prefix executions**
  qualify emitted access order, not portableC fault semantics. **16 original
  caller-window executions** check argument transfer and saved ABI.
- **1,568 actual typed SDK32 C cases /4,704 executions** pass atO0/O2/O3 with
  UBSan, strict aliasing and no inlining. Static assertions bind actor/state
  sizes, offsets and signature. Real typed actor andu16 controls are mapped at
  the guest addresses; every2048 actor byte, two globals and call arguments/count
  are checked. Six defective C variants fail. Native scope is finite binary32
  steering with legal typed storage; mixed-type overlaps stay guest-only.
- The first guest fixture accidentally placed controls over the emulated stack.
  Moving only its synthetic buffer to50000 resolves the mismatch; candidateC is
  unchanged. Coverage also exposed three original unreachable duplicates rather
  than the initially assumed two. Both corrections precede frozen qualification.
- Three fresh actualMake stages predict every compact byte, including37 source
  timestamps, without exclusions. **16 actual GNU links** cross HI16/LO16 carry
  boundaries at four placements; all115 words and eight relocation sites agree
  (sixHI/LO plus twoJAL).
- Independent original-ASM and reconstructed-C complete links equal production:
  **383 bytes change:341 code bytes plus42 symbol/string metadata bytes**.
  The latter is the explicitly derived two-symbol/string order change from the
  original-ASM link. No ELF growth or comparison exclusions. All other loaded
  bytes/addresses/definitions and720 protected data owners /189,088 bytes remain
  unchanged. Production rebuilds only the intended owner.
- Both tools roots pass four fresh pre-install tests with seven equal reports,
  then four fresh installed tests. Their imported code/data closure is pinned
  without extensions; shared tools-check passes. The second root is an isolated
  pinned tools twin; the actual dirty sibling checkout is preserved. Historical
  unchanged suites are reused by fingerprint, not called fresh.

Source: `4783da97e84e534d2de8a97b8a2c60c516ad1207bc0b9744d3157fecde0ec0cf`.
Raw owner: `d65620b738d932316e58a9d702011ffbafc0ab100a6d580ed9b8e4f521ec4d86`.
Padded owner: `d100548cd8154115039b6689e3a7374fbbbb94537228c51a76468375dbeb2095`.
Production ELF: `2f96448e34009cdcbfdc6a537b2af5458d91c6069dc1933eb91f3920181aa64d`.
Tools commit: `f5542aa0af6af644ce3df62582262c947fab409b`.

Evidence: `conker/build/game-actor-pivot-steering-1512d390-n174-private/`.
Baseline5,678 inputs /5,262 copies;43 independent qualified artifacts and12 public
task files. Scoped AST reconciliation retains old graph IDs and the current
definition; no full-corpus re-extraction claim. Root README gets only two
aggregate rows. No host edits/builds/launches; Release stays frozen. Claude calls0.
Continue with the next unmatched Game routine, preserving all parked work.
