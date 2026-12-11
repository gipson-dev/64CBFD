# Working Note 2974 - Oscillation envelope initializer match

Date: 2026-12-10. Task: N331. Function: `func_1512D748`.

Selected source SHA-256: `0520310e096b6a6566a9eb256db05fee84c247bcb9db46a7988374795ec79192`.

## Result and accepted progress

The zero-return placeholder is replaced by a semantic oscillation-envelope
initializer in `conker/src/game/generated_15ABA0.c`. The complete 142-word slot
at `0x1512D748..0x1512D980` (ROM `0x15ABF8..0x15AE30`) is byte-exact after 25
expected-word scheduling guards. **117 words emit directly from C**. The raw
and retail frames are 16 bytes, and the initialized sustain value occupies
`SP+4` for both slope calculations. There are no calls, inserted words,
omitted words, frame replacements or algorithm substitutions.

Actual normal production Make and a fresh recount accept **4,939 / 5,527
(89.36%) total**, **4,266 / 4,854 (87.89%) Game**, Init 492/492 and Debugger 181/181.
Address drift remains zero;588 functions still differ. **36 further matches**
reach the current 90% threshold of 4,975. Conversion rows and denominators stay
fixed. The final 27 inventory/layout audit remains closed.

## Recovered behavior and real interface

The actual SDK interface is `void func_1512D748(struct108 *, s32, s32)`.
The routine snapshots the view's unsigned slot byte at `+0x23D` and reads its
real `struct127 *` owner at `+0x3D4`. A nonzero owner byte at `+0x120` gates
all record writes. The selected record is 104 bytes at `D_800DC2C0`.

The read-only table at `D_800895D0` contains nine complete ten-byte presets
followed by six zero bytes in its 96-byte assembly span. Four bytes select
oscillation frequencies; four select phase durations; the last two select
peak and sustain levels. Their explicit unsigned 32-to-float conversion retains
retail's bias paths, including 31 statically unreachable words for unsigned
byte inputs. The initializer builds cumulative phase ends, computes rise,
decay and release rates, clears elapsed/amplitude/current values and phase
state, and retains all 32 bits of the mode argument. Zero durations retain
the original floating-point divisions.

The addressable one-element sustain local preserves the measured initialized
stack lifetime. Its exact original source declaration remains unknown.
Existing reset `func_1512D6F0` and updater placeholder `func_1512D980` retain
their complete raw/padded bodies and sizes. Both owner neighbors and pools
are unchanged; shared SDK headers, layouts and compiler profiles are fixed.

## Matching and qualification

The 25 guarded words lie within the closed calculation at words 111..137.
Symbolic execution proves identical stored values, memory operation widths
and multisets, and exact ordered floating expression trees. Registers and
independent accesses are scheduled differently in the raw compiler output.
Each expected word is checked before replacement. Both existing padders
produce the identical complete owner as independent original substitution.
All 16 GNU rebase links agree, and 50 corrupted input-word checks reject.

The recovered body compiles against the actual SDK under IDO and native 32,
with 29 layout/type pins and 24 effective wrong-ABI/layout rejection cases.
The checks distinguish SDK `s32`/`u32` long types from native `int`, preserve
the full-width preset/mode arguments and confirm actual owner/slot offsets.

Guest qualification passes 3,215 cases /9,645 executions of the complete
original, raw and padded functions. Every slot/gate byte and every value of
each of the ten preset bytes is exercised, together with all nine retail
presets, large indices, full-word modes, zero durations and negative decay.
All memory, including initialized `SP+4`, agrees. The original/padded pair
also agrees in complete machine state at 91 fired access cuts. All 111
reachable original words execute; the 31 unreachable bias words remain intact.

The complete 11-word `func_15073078` and 12-word `func_1507A878` wrappers pass
1,545 connected cases /4,635 executions. Every wrapper word is visited;
the wrappers ignore the result. Their historical zero view argument is
preserved using explicitly backed guest addresses. This guest observation
does not establish defined native ISO C behavior for a null view.

Native 32 checks pass 3,212 defined cases at each of O0/O2/O3 with strict
aliasing, LTO and trap UBSan. Nine effective semantic controls fail with
ordinary exit 11; signals and invalid accesses receive no negative-control
credit. Tests allocate their own 256-record storage to exhaust slot bytes,
without inferring the retail table's extent. Other records, view and owner
remain unchanged. Finite/infinite results are checked by bits; arithmetic
NaNs are checked by class. The native fixture's untouched-canary comparison
was corrected for host/guest endian order, with the first reversed word
independently observed. The selected C source remained unchanged.

Raw full fault-prefix, caller-saved-register and hardware FCSR parity are
outside these claims. The guarded/padded instruction stream is literal
retail. No emulator gameplay or host-port runtime acceptance is claimed.

## Build, image and custody

The isolated actual Make compiles one complete owner with its frozen recipe.
Its ELF equals an independent original-assembly substitution link and a
complete byte prediction. Exactly 448 ELF bytes differ:436 target code bytes
and 12 accounted symbol metadata bytes; no image growth or exclusions.
All 5,947 other named functions and 189,088 protected bytes across 720 owners
remain fixed. Four unrelated-byte mutations are rejected by the predictor.

Normal production Make follows all 704 planned IDO invocations with no
force-old overrides. All 1,455 recorded objects are audited; the other 1,454
objects remain byte-identical. Progress CSVs, linker map, original assembly,
headers, symbols, layout and prior guard bytes remain fixed. A ready Make
has no additional IDO invocations. Production matches the independent ELF.

The six-test public suite is
`tools.tests.test_game_oscillation_envelope_1512d748_match`.
It freshly recompiles the complete owner and repeats focused qualification
in both the embedded namespace and an independently copied sibling namespace,
before and after installation. Shared checks pass in both namespaces, with
10,313 unchanged helpers/fixtures freshly fingerprinted. The real sibling
checkout's 358 recorded states are preserved. The pinned 2,006-file compiler
context is retained; frozen baselines and evidence banks remain intact.

Graphify uses the existing query and a scoped source/qualification refresh
with retained old IDs and all 33 N327 annotations. This is scoped AST
reconciliation. Final publication and hook-process receipts are retained
with the task. No full-corpus extraction, forced shrink or tool upgrade is
part of this change.

Baseline consumer: `0d96d0d6e4a8103c5b8db474599a41585298d021`. Baseline tools/pin: `30c0e1cdbde22ff95cf1ff61e575a9c363322992`.
Claude calls: **0**. The SDK declarations, literal program, compiler screens
and independent execution checks settled this leaf's interface and lifetime.
Receipts and independently read-back banks are under
`conker/build/game-next-function-1512d748-n331-private/`.
Key receipts: `objects-v57`, `inventory-v58`, `interfaces-v59`, `guest-v60`,
`caller-v61`, `native-v65`, `Make-v66`, `images-v68`, the four namespace
replays, `production-v77` and `production-audit-v78`.
Tools are committed before their consumer pin. No remote push is requested.
The host sibling has no applicable source checkout in this workspace;
Release artifacts and real saves remain untouched.

## Follow-through

- [x] Recover the complete semantic initializer and actual SDK interface.
- [x] Close the original frame and initialized local lifetime.
- [x] Qualify the closed scheduling block, both padders and rebases.
- [x] Pass guest, connected wrappers and native C controls.
- [x] Pass actual Make, independent full-image prediction and normal production.
- [x] Recount actual output and update aggregate README rows and working docs.
- [ ] Continue ordinary Game matching at `func_151219D0`.
- [ ] Finish the remaining 36 matches for 90% under the same acceptance gates.

N330 `func_1519D454` remains private, uninstalled and uncredited at 169
remaining word differences. Its qualified recovery bank, N324's type
deferral, decoder/N269 holds and the closed final 27 inventory are preserved.
