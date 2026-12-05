# Game menu resource renderer: guarded byte match

`func_151EDBDC` in `conker/src/game/generated_215960.c` replaces a false zero-return placeholder with the recovered menu-resource renderer. Its complete 880-byte retail slot now matches after 26 checked normalizations. The raw compiler body is already 220 words with the original 40-byte frame; 194 words match at their original positions. No instructions are inserted or omitted.

The accepted total is **4,865 / 5,525 (88.05%)**; Game is **4,192 / 4,852 (86.40%)**. Init remains 492/492 and Debugger 181/181. There is zero address drift and 660 different functions. Another **108 accepted matches** reach the 90% threshold of 4,973. This note credits only this renderer.

## Recovered behavior and interface

The function occupies VA `151EDBDC..151EDF4C`, ROM `21B08C..21B3FC`, in owner `generated_215960`. Its interface is `Gfx *(Gfx *, ResourceOwner215960 *, f32 x, f32 y, f32 scale)`: the first four o32 words are registers and the fifth float is on the incoming stack. The original cursor lives in frame offset `0x20` until the failure return.

When the horizontal factor differs from 1.0, it multiplies x, y and scale in retail order. It initializes the owner's current matrix, reloads the live page byte for every subsequent matrix-field store, writes position and uniform scale, then submits the owner's resource update. It emits the SDK matrix loads, setup list, combiner, geometry, primitive/environment/fog colors and source segments. Environment alpha retains retail's signed halfword read and low-byte mask.

For the selected owner, byte `0x15` is a texture countdown. Decrement wraps as an unsigned byte; zero reloads `(random & 0x7F) + 15`. Fixed numeric IDs `0x507` and `0x508` select the texture. A return word of `0x80000000` rolls the returned cursor back to the original pointer while preserving the matrix and 88 bytes of setup packets already written. Success emits texture segments 6/7. Finally, the function submits copied lists through the live count byte and appends the restore list.

`D_507` and `D_508` are fixed numeric-ID linker aliases, never dereferenced objects or independently movable globals. Thirteen actual globals/services remain independently relocatable.

## Normalization and related source repairs

The first 152 words, including every floating-point operation and matrix/setup access, are identical before normalization. The 26 guards close temporary-register role changes and one equivalent low-byte `SB` source. All instruction positions, branches, memory widths, addresses and access ordering remain unchanged. All 30 relocation bindings are transported verbatim. A whole-function symbolic correspondence closes the copied-list loop inductively across 60 terminal segments, with arbitrary ordered FP outcomes/status and ABI-conforming public/home effects. Ten effective controls reject altered math, widths, countdown behavior, failure cursor and list access.

The full 168-byte owner keeps its existing layout. The recovered countdown field replaces the old `active` spelling; the constructor assignment changes mechanically. A proper `u32 func_1510D0EC(s32, s32 *, s32, s32)` declaration also makes six older HUD texture requests use explicit 32-bit pointer-word conversions. Those three older renderer bodies and the constructor have exact mechanical source transforms; their emitted bodies and bindings remain fixed. Fresh SDK32 bridge tests execute all six expressions and unsigned return/signed storage paths. Their prior whole-renderer qualification is reused by fingerprints, not claimed freshly rerun.

All 26 raw and padded neighboring functions and raw data pools remain fixed. The raw owner's register-info change is explicitly limited to adding f14/f15 to the FP usage mask (`0x003F3FFF` to `0x003FFFFF`); other fields remain fixed. Both complete padders reproduce the independent original-assembly substitution byte for byte.

## Fresh validation

- Guest models execute original, raw C and normalized streams for **416 cases / 1,248 executions**, covering all 220 words, all rounding modes, countdown boundaries, success/failure and live helper changes. Public bytes, helper arguments, snapshots, returned cursor and saved registers agree. Original and normalized physical states/access traces agree.
- SDK32 O0, O2, O3 and LTO pass **704 cases each / 2,816 executions** with separate target, provider and five-argument caller units, real typed owners/matrices/Gfx/node outputs, strict aliasing, trapping UBSan and type checks. Native rounding and sticky status are checked at each helper and return. Eight effective controls fail as intended.
- Two original incoming windows, **15 and 9 words**, run **112 cases / 336 executions** around the complete target call and consumed return. The first includes integer conversion and addition under all rounding modes; the second reloads the saved integer after the call. The unrecovered 561-word parent is not claimed fully executed.
- Six legacy request bridges pass **384 native executions**, with two effective controls. No old implicit-declaration C call is executed.
- Literal original/normalized fault prefixes pass **182 first-access cut pairs and 182 sparse pairs across 69 instruction sites**. Six additional alignment/private-alias injections include two literal faults. These are first-access site checks, not every repeated dynamic list access.
- **16 actual GNU links** exercise thirteen movable symbols through four carry seams, retaining the fixed numeric texture aliases.
- Both independent tools namespaces run the six-group packet before installation, after installation and after commit. Frozen dependencies preserve the real dirty tools sibling. `make tools-check` passes.

Concrete FP vectors use masked SSE binary32. The parametric proof separately preserves arbitrary FP outcomes/order. These checks do not establish R4300 hardware NaN payloads, traps, graphics appearance or gameplay acceptance. The four helper services remain typed opaque; their full internal bodies are not credited here.

## Production and image audit

Fresh actual Make recipes execute both full five-stage owners. Independent baseline linking reproduces the old ELF; original-assembly substitution and candidate C links are identical. Production compiles only this owner once and audits all 712 existing production objects.

The entire ELF equals an independent zero-exclusion prediction: **707 changed bytes, 681 code and 26 metadata**, no growth, and the target's `12 -> 880` byte extent is the only extent change. Two closed symbol/string swaps are derived from original-ASM reference linking. All **5,948 other named functions** retain address, extent and bytes. All **189,088 protected bytes across 720 owners** remain exact.

Accepted ELF SHA-256: `4edf9dc7edf8755b4740e14ea1856fec520f234cda31ac72eabbbe866096fff2`.

The graph refresh retains every prior ID and previous neighbor qualification metadata. Four mechanical source hashes are updated with this note, with no extra credit. The refresh is scoped AST reconciliation. Detailed task artifacts are under ignored `conker/build/game-menu-resource-render-151edbdc-n242-private`; committed tools contain the reproducible packet and pinned manifest. Tools are committed before the consumer. No remote push or host-port build/launch is part of this adoption; host Release remains frozen.
