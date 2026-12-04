# Game timed particle emitter: direct C match

`func_151C4644` replaces a zero-return placeholder with its semantic timed
particle emitter. The qualified declaration is
`void func_151C4644(struct260 *record)`. All **119 body/slot words**, the
**144-byte frame**, and **15 relocation bindings** emit directly from C under
the existing `-O2 -g3 -mips2 -o32` recipe. No guards, insertion, omission,
alignment filler, compiler changes or shared-header changes are required.

Owner: `generated_1EF500`, source `conker/src/game/generated_1EF500.c`,
original assembly `conker/asm/1EF500.s`. VA `0x151C4644..0x151C4820`,
ROM `0x1F1AF4..0x1F1CD0`. All 18 neighboring functions, including 14 retained
`GLOBAL_ASM` routines, remain fixed. The adjacent `func_151C4820` remains a
placeholder and is the next lead to inspect after closing this checkpoint.

## Recovered behavior and interface

The payload starts at record + `0x28`. The function subtracts the global tick
delta from its 32-bit timer, tests the signed result, and on expiration fully
initializes a 68-byte particle packet. It consumes five floating RNG results,
loads three signed-halfword coordinates through the payload pointer, and
copies the remaining coefficients. A sixth RNG call selects a signed-halfword
life from the configured unsigned modulo range. The particle factory receives
kind `0x2B`; its legacy seventh argument encodes the packet size as a pointer
word, preserving the canonical shared factory declaration. Successful
allocation copies all 68 bytes to the created record's payload. A seventh RNG
call rearms the timer, including after allocation failure. Constructor and copy
effects may change reset inputs, so the final reset fields are reloaded.

The canonical `struct260` header is 36 bytes; four reserved bytes precede the
payload at 40. The original dispatcher `func_15149264` uses selector byte
`0x11` and entry `D_8008A4E8[42]` at `0x8008A590` (ROM `0x22F050`), calls the
typed callback with the record, and ignores its return. No caller edit is
needed. The 18-word integer and 25-word floating RNG helpers remain handwritten
assembly, write only their own 64-bit `D_800885B0` seed, and earn no C credit.

## Qualification evidence

- Complete raw owner comparison: all 119 target words and 15 bindings match;
  every neighbor and constant pool stays fixed. Both complete padders equal an
  independent substitution of the original assembly. The only raw allocation
  metadata difference is the unused caller-saved F11 bit in CP1 `.reginfo`
  (`FFFF57D5` to `FFFF5FD5`); padded metadata is identical. All 119 word and 15
  binding corruption controls reject.
- Actual Make reproduces both frozen-before and selected owners in ten recipe
  stages with two private IDO calls. Production uses one unchanged recipe and
  one IDO invocation. All 712 production objects are audited; only this owner
  object changes, alongside the source and linked ELF. Conversion rows stay
  fixed because the old body was already counted as C.
- Guest qualification: 1,280 cases / 5,120 executions across original, raw C and
  both padders, reaching all 119 instructions. Full RAM, registers, calls,
  packet bytes and access traces agree. Independent public-state reference,
  120 alias cases, eight modulo-zero software-break cases and 174 literal
  access-prefix quadruples qualify. Divide-zero follows the guest GNU
  `break 7` encoding and instruction order, including the reset-store prefix.
- The authentic 45-word dispatcher executes 128 cases / 512 runs, reaching
  25 parent instructions. Its full branch space is not claimed. Call services
  clobber caller-saved GPR/FPR/HILO and argument homes. Genuine RNG effects are
  disjoint seed state; constructor/copy mutations exercise reset-field reloads.
- Native32: 1,152 cases each at O0/O2/O3 and two-TU LTO, **4,608 executions**,
  with typed backing, direct and volatile callback calls, all packet bytes,
  canaries, and trapping UBSan. Eight deliberately broken implementations
  reject. Native tests exclude guest-only alias and zero-divisor domains.
  Ten canonical SDK layout pins and eight IDO/native ABI/layout rejects pass.
- Boundary evidence explicitly revalidates 238 qualified padder word witnesses
  and their 357 immutable objects; it freshly exercises 32 representative
  controls. Twenty-one rebase cases perform 42 GNU links and cover all 15
  bindings. Six strict-image and four raw-metadata corruption controls reject.
  The 238 historical witnesses are reused, not represented as fresh assembly
  on each replay.

The independent literal whole-image predictor starts from the closed N219 ELF
and original bound 119-word payload. Its complete result equals the actual
production ELF, with **392 changed bytes**: 356 code bytes, two extent bytes
(`12` to `476`), and 34 bytes from two declared closed symbol/name cycles.
The cycles rotate `D_800AAA80/D_800A1130/D_8009CC30` and
`D_800AAA84/D_800A1134/D_8009CC34`. All **5,948 other named functions**, all
**189,088 protected Game-data bytes / 720 owners**, and all addresses stay
fixed. Protected `.game_data` starts at **`0x80082B20`**. There are **zero
whole-image exclusions**.

Including the unchanged canonical header exposes 320,799 bytes of existing
CRLF diagnostics (594 once, 596 once, 513 2,679 times). They are pinned and
reproduced; the old placeholder owner had no diagnostics. The shared header is
not normalized or suppressed. Native and ABI compiles are clean. The new tool
manifest was normalized to required LF before public preflight; its JSON
values and primary/overlay bytes remain identical.

## Acceptance and custody

The measured production recount is **4,844 / 5,525 (87.67%)** total and
**4,171 / 4,852 (85.96%)** Game, with zero address drift and 681 different.
Init remains 492/492 and Debugger 181/181. The 90% threshold is 4,973;
**129 more** are required. The goal remains active. Hardware FCSR, cycle timing,
complete native allocator/dispatcher and visual gameplay acceptance are not
claimed by these finite qualification gates.

Public tools use the `game_timed_particle_emitter_151c4644` prefix. Independent
primary and overlay namespaces replay the target before installation, after
installation and after local tools-first/consumer-second commits. Native
preflight pins 7,175 original inputs, 7,103 frozen copies, 374 qualified
fixtures and 1,925 private artifacts. The real dirty sibling tools checkout is
preserved. Shared tools checks, retained-ID scoped AST reconciliation, a new
committed bank, graph archive verification and six phase-drift controls close
the local checkpoint; their concrete receipts and commit IDs live in the
ignored `conker/build/game-timed-particle-emitter-151c4644-n221-private/`.

The earlier `func_15008BF0` lead remains parked in its private N220 directory:
35 successful screens are non-exact, and owned compiler traces locate its
frame mismatch. It receives no credit. No broad conversion batch, sibling
host source edit, Release build/launch or remote push accompanies this change.

Selected source SHA-256:
`902541e0f7fd111fc9d77f0fd214ab6036b0503d3243772e70a8a6cd85a86dbc`.
Raw owner SHA-256:
`09c2667c197e21c2caf27bbc49e79cd954dda23984251d11a39374f1a34e40b7`.
Padded owner SHA-256:
`2373126180fd27064469729f05e846e14051eae950ee68a6ac609dbe5287607c`.
Production ELF SHA-256:
`8a7f31b0eed51fe9622f8b14792d060f683fa9b915f9792c2993f9660aa16d5e`.

Baseline consumer: `ead7d620477f21b5d31d4dd4280150441db82d42`.
Baseline tools: `d8650142430c1c992943296820d8505652b858ff`.
Selected source SHA-256: `902541e0f7fd111fc9d77f0fd214ab6036b0503d3243772e70a8a6cd85a86dbc`.
