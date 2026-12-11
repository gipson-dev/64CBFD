# Radial sprite callback private recovery and build cleanup - 2026-12-11

`func_151B9964` has a complete private C recovery at **163 instructions / frame
112**, with **110 exact words and 53 remaining differences**. It remains
uninstalled and uncredited. Production stays at **4,946 / 5,527 (89.49%)**,
Game **4,273 / 4,854 (88.03%)**, Init 492/492, Debugger 181/181, zero address
drift, 581 different; **29 more** matches reach the current 90% threshold.

The accepted source baseline is consumer `fcbd379489b9e136e5c43befb98853e2c1c329e9`
and tools/pin `f78b1d5da2d10d67a53117650d3ff0c40b9af622`. This note records
private work and cleanup after [Note 2983](2983-game-radial-burst-emitter-update-direct-match-20261211.md).

## Actual routine and interface

The owner is `conker/src/game/generated_1E6B40.c`; original assembly is
`conker/asm/1E6B40.s`. The routine occupies VA `151B9964..151B9BF0`, ROM
`1E6E14..1E70A0`, with no alignment tail. Its complete original SHA-256 is
`d8a61c7a511c1c551fc63a9371fe72a0ca90f1b712291e4a8a7795651fc28b8d`.

The registration is **index 0 of `D_8008C9C8`**, separate from the 52-byte
descriptor table used by the radial emitter. The complete currently linked
`func_15167E0C` parent is literal retail: 195 words, 32-byte frame, ROM
`1952BC`. It forwards the compact sprite record through the callback table.
The existing source registry uses heterogeneous pointed record views; nominal
C callback-type compatibility remains open, separate from the tested O32
forwarding and the qualified provider prototypes.

The recovered 64-byte record prefix names its packed render settings,
orientation, signed positions and velocities, radius, width/height, remaining
timer, angle byte and color/alpha bytes. Untouched header/tail storage is
retained. The tests compare all 80 fixture bytes, including the untouched tail.
Actual SDK layout checks cover 35 pins and 80 effective rejected controls;
`s32`/`u32` are the SDK's 32-bit `long` types. Trig, quad and sound declarations
are checked against their actual definitions/header declaration.

Mode 1 advances the byte angle by six ticks and decays radius by the literal
float `0x3F7D70A4` (0.99). Width and height use the two byte-angle trig calls,
the captured decayed radius, `+3.0f`, and separate literal `0x3EAAAAAB` factors
(one third). Other modes shrink toward the signed upper half of the packed
settings, clamping after defined unsigned word subtraction.

Ground contact compares the signed packed lower half with current Y and clears
remaining time. Mode 0 then uses two low-byte RNG thresholds: under 64 for a
quad and under 15 for sound. The extra third RNG before sound is required even
though its return is unused. Ground remains captured across these calls;
later coordinates and owner/view bytes are reread after provider mutations.
Descending sprites within 64 units of the ground update alpha from four times
the positive signed difference.

## Current source boundary and validation

The working folder is `conker/build/game-next-function-151b9964-n341-private`.
Selected `candidate-v52.c` SHA-256 is
`80bdd9eac1a3ce6984f544d97efbf9a95ad0738fb9223cd63bad79f784fa184e`;
its complete raw owner SHA-256 is
`2a4dcb183287fb1db3ce4c408a52f342118216c6c038681f42bce2759e05efc4`.
The other three complete owner functions, relocations and pools are unchanged.

The scoped genuine wave value and distinct initial/adjusted widths recover
the saved mode in A2 and the second-angle read before the first width store.
The four local homes are correct: angle byte at `SP+4F`, signed ground at
`SP+5A`, mode at `SP+50`, captured float radius at `SP+5C`. Mode, radius and
ground stores/reloads now also use the original instruction positions. The
angle store is still early, with an extra first-argument reload. Opening
memory scheduling, a register cycle, the height/settings branch schedule,
and current-Y/ground roles still differ. No guard manifest is changed.

- `guest-v57.json`: 1,361 cases / 2,722 executions; all public bytes, calls and
  provider observations agree, with saved GPR/FPR/SP preserved. Tests include
  both stack phases, all 256 angles, RNG thresholds, signed halfword boundaries,
  full-word tick wrap and providers that mutate fields/constants. 162 of 163
  original instructions are reached; the unreachable duplicate remains pinned
  by the literal source/ROM capture.
- `native-v58.json`: the same 1,361 cases pass at O0/O2/O3 with UBSan traps,
  strict aliasing and LTO at O2/O3. Eight actual incorrect source bodies fail,
  including live angle/radius/ground, a missing third RNG and threshold errors.
  Native vectors are reused only after fresh exact regeneration comparison.
- `callers-v59.json`: 108 connected cases / 216 executions through the complete
  original parent, with 126 parent instructions reached, 36 child invocations
  and 68 retirements. Disabled/null entries, motion/animation, timer/provider
  mutations and two effective wrong-registration/forwarded-record controls
  are tested. This is not full-parent branch coverage or runtime acceptance.
- `owner-review-v60.json`: all three other raw functions/relocations/pools are
  fixed; the SDK/provider prefix is byte-identical to the qualified v39 prefix.

Earlier v18 is 93-direct/70-different and v42 is 92-direct/71-different; both
remain controls. Register hints and the later v53-v55 source screens did not
improve v52. Failed screens and the v38 raw-CRLF-header diagnostic are retained;
the corrected v39 test extracts the actual sound declaration without changing
production headers. No failed fixture is treated as a production defect.

One bounded Claude Code advisory used the verified existing claude.ai /
firstParty / Pro route: 1,977 context words, 494 response words, 117.5 seconds,
effective `tools=[]`, `mcp_servers=[]`, no tool calls. Codex's measurements
reject the explicit-cast suggestion (identical payload), accept only the
observed halfword-home result of the address control, and reject the claim
that ground was the sole divergence. The v52 improvement is subsequent Codex
source work. See `review-v37-disposition-v60.json`; no second call is needed
for this unchanged question.

`private-bank-v61.zip` independently retains every nonbaseline task path,
content, size, mtime and mode; SHA-256 **8c5d22cf572756b7fddeafe08e8b42c380a216d310ed6e77d114f06e8aa239db**. It contains **632**
indexed files / **5407574** archive bytes. All 14,520 production inputs and
14,476 frozen copies are verified, and the real tools sibling's 358 dirty
states are preserved. No private paths were retired.

## Completed build cleanup

After the N340 adoption checkpoint, four explicitly passed v31 replay trees
were archived and retired: **1,260 files / 101,620,024 logical bytes**, retained
in a **1,661,922-byte** indexed ZIP. Every blob was independently read back
before and after deletion, with literal workspace-bound path checks and
per-file content verification. Source, ELF/map, guards, progress, graph and
all baselines, compiler contexts, candidates, failed probes and banks remain
intact.

The archive is under the N340 folder's `closed-replay-archives-v52/`; SHA-256
`bff01c03e8fd370fc5a56d757fd3bfb279d8b347ea565e4f1ee7130c88248932`.
Receipts are `completed-replay-retirement-v52.json` and `cleanup-seal-v53.json`.
C: free space measured 432,242,688 bytes before and 534,089,728 after retirement;
subsequent N341 work consumes additional space, so consult the latest checkpoint
for current free space. The older compression attempts saved **zero measured
bytes**; unsuccessful trials were reverted with content/metadata checks.

## Next gates

- [x] Freeze the N340 baseline, recover the complete private callback and bank
  the SDK, guest, native and connected-caller evidence.
- [x] Archive the four completed replay trees with independent restore indexes.
- [ ] Resolve the remaining 53 real words and nominal callback interface.
- [ ] Finish private/cut ordering, both padders, symbolic rebase links, ordinary
  Make, independent complete-image/protected-data audit and both namespace tests.
- [ ] Bank, install, recount production, update the live graph and commit the
  task tools/consumer only after all adoption gates pass.

The 90% goal stays active. N339/N332/N330 remain private/uninstalled/uncredited;
the final 27 inventory stays closed. There is no host patch/regeneration,
Release/save change, push, or gameplay/hardware acceptance claim here.
