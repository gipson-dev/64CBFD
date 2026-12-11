# Resource record effect pair match - 2026-12-11

`func_150EBC80` now replaces its zero-return placeholder in
`conker/src/game/generated_1188E0.c`. Its complete retail body is
**142 instructions / 568 bytes**, VA `0x150EBC80..0x150EBEB8`, ROM
`0x119130..0x119368`. The owner reserves a **144-word / 576-byte slot**,
including two unchanged zero alignment words through VA `0x150EBEC0`.
Both raw C and retail use a **152-byte frame**. **136 words emit directly;
six relocation-aware expected-word guards normalize one closed floating
register cycle.** No insertion, omission, frame or algorithm guards are used.

Fresh normal-production recount is **4,941 / 5,527 (89.40%)** total and
**4,268 / 4,854 (87.93%)** Game. Init stays492/492 and Debugger181/181,
zero address drift,586 different. **34 more** verified matches reach the
current90% threshold of4,975/5,527. Conversion rows and denominators stay
fixed; only this previously unfinished C routine earns a match.

The recovered local interface is
`void(GeneratedCDE80Record *record, u8 effect, s32 active)`.
The complete compatible52-byte record layout is retained from the adopted
resource query: signed16 coordinates at0/2/4 and signed16 heightOffset at8.
The initial coordinates and half the height are captured before any provider
call. The actual SDK `struct17` supplies the three-float12-byte local point.
The full-word context and low effect byte are forwarded unchanged.

The routine performs15 dynamic provider calls, drawing four signed32 integer
RNG results and two float RNG results. Each integer RNG result is explicitly
reinterpreted as unsigned32 before modulo. It submits the first point effect
with duration `draw % 101 + 300`, then an8-byte timed-level request with
duration `draw % 21 + 15`, flags1, level0, player mask1 and callback-1.
Request bytes1 and7 remain unspecified, matching the original uninitialized
padding; portable native tests compare only initialized fields.

After the prefix helpers, it snapshots mutable `D_800A14FC` once. Its retained
retail bits are `0x3FD20C49` (about1.6409999f), independently equal in ROM and
the frozen/current ELF at VA `0x800A14FC`, ROM `0x245FBC`. No new literal pool
or Make rule is required. Each of two iterations calls both point effects,
draws a float RNG sample before the following integer RNG draw, then submits
the burst arguments `sample * 4.0f + 12.0f`, the captured global,
`draw % 56 + 200` and0.0f. The local Y increases by the captured half-height
after each iteration, including the last, after any legal helper mutation.

The six changed instruction indices are76/78/80/97/101/104. Between the
constant definitions and epilogue, raw F22/F24/F26 roles map to retail
F26/F22/F24 respectively. The ordered FP expressions, all loads/stores,
branches, calls, local homes and saved-register lifetimes correspond.
The incoming F20..F31 save/restore slots and all152 frame bytes already
match and are not renamed. The proof checks every word and binding;
12 changed-word controls and two changed-relocation controls reject.
Both complete-owner padding routes equal independent original substitution;
the other four raw/padded functions and all pools are fixed. Sixteen GNU
links independently exercise four rebases and HI16/LO16 carry boundaries.

The aligned ROM census finds one literal JAL at ROM `0x1189E4`, within the
complete100-word `func_150EB484`, and no aligned literal function pointers.
The caller passes the selected record, effect255 and context1, then overwrites
incidental V0 with1 at `0x150EB540`. Its local prototype and pointer cast are
made compatible without changing any emitted caller word. A universal
computed-call census and the original source-level return declaration are
not recovered; the measured caller does not consume the incidental return.
The two other zero-return stubs in this owner remain unfinished/uncredited.

SDK32 validation passes34 layout pins and38 effective ABI/layout rejects
across IDO and native GCC. It distinguishes SDK `s32/u32` long32 from C int,
pins the complete record, actual struct17 and8-byte request, and validates
all root/helper signatures. Helpers still implemented in original assembly
use bounded typed observers in these tests; legacy local float-array aliases
elsewhere are not treated as shared C definitions or deep runtime evidence.

Guest validation passes799 cases /2,397 executions across literal original,
raw C and padded streams: all256 effect bytes, signed16 coordinate/height
boundaries, full context/RNG bit classes, float specials, and legal record,
point and global mutations. All15 calls, observations, complete memory and
final machine state agree, including the original152-byte frame and final
second Y update. It reaches137/142 words. The five unreachable words belong
to the compiler's zero-divisor break and negative unsigned-conversion path;
the actual modulo divisor is56 and its adjusted result is200..255.
Original/padded streams also agree for98 fired access-cut pairs. Raw
transient FPR identities/fault prefixes and hardware FCSR are not claimed.

The full literal100-word query caller is connected to all three root forms
for224 cases /672 executions, exercising every caller word, all four priority
hits, eight secondary hits, miss and null-context paths. Public memory,
independent calls/observations, complete final memory/state and saved ABI
state agree. Another105 original/padded access-cut pairs pass. Context lookup,
geometry and record-update providers remain explicit observers; the earlier
unchanged deeper geometry/grandparent qualification is not rerun or called fresh.

Native32 passes799 cases per O0/O2/O3 profile with strict aliasing, LTO,
FP contraction disabled and all UBSan traps enabled. Two live typed record
addresses vary through a volatile selector, protecting both complete canaries.
Helpers observe every argument, call order, live point and initialized header
field. Retained point pointers are cleared after return without dereferencing
expired local storage; the final post-last-call Y store is guest-only evidence.
All12 defined wrong-body controls terminate normally with comparison exit11;
signals/traps earn no negative-control credit.

An initial native initializer lacked nested braces and was rejected by
`-Werror`. A subsequent one-iteration control exposed the freestanding test
launcher's incoming stack convention: GDB stopped at a misaligned `movaps`
store to ESP+0x28 with alignment4. Applying GCC `force_align_arg_pointer`
only to fixture `_start` emits the required stack realignment. All positive
profiles and12 controls were then rerun; production C and compiler flags were
unchanged. `native-launcher-v24.json` records the measured disposition.

The isolated Make recipe executes its actual three stages and one IDO, and
links all1,455 recorded objects. The independent original-assembly link and
whole-image predictor agree with Make. All432 changed bytes are explained:
424 within the root slot and8 in symbol metadata, with zero ELF growth,
two symbol permutations and no exclusions. All5,947 other named functions,
1,454 other whole objects and189,088 protected bytes remain fixed.
Normal production executes the planned704 IDOs with unchanged profiles,
then both ordinary Make readiness checks require zero additional IDOs.

The seven-test focused suite is freshly replayed before and after adoption
in the embedded tools checkout and an isolated second namespace. The real
dirty `64CBFD Tools` checkout retains all358 recorded states. Shared checks
pass in both namespaces, and10,340 unchanged helper/fixture files are freshly
fingerprinted; prior broader suites are explicitly reused. The sealed2,006
file compiler context and original baselines remain in place. No Claude
review or repeated REA setup was needed for this routine.

The previous checkpoint's old-build cleanup is retained:32 completed replay
trees were archived with independent readback, old duplicate outputs were
deduplicated, and182 old unshared ELF files were losslessly compressed.
The ELF compression retained592,362,816 logical bytes and reclaimed
319,544,640 allocated bytes. Frozen baselines, compiler contexts, candidates,
source, receipts, banks and saves remain. Free-space changes also included
external activity, so the full observed capacity increase is not attributed
to this cleanup. See the N333 retirement/compression receipts.

Private evidence is independently banked in `private-bank-v30.zip` (SHA256
`824df7751726fe1d7b9479e163f7527feb86d7a981a97fa1eb8a21d97f45a392`).
The public qualification is `game_resource_effect_pair_150ebc80_match` in
the tools repository. Commit tools before the consumer pin, retain all prior
Graphify IDs and N327 annotations during scoped AST reconciliation, and
observe actual detached hook producers through exit before the final bank.
Root README receives only aggregate counts and their snapshot date.

Next ordinary target: `func_15070D24` (143-word routine in `game_981E0`),
beginning with the actual SDK/caller/profile and a fresh frozen checkpoint.
N332 `func_151219D0` and N330 `func_1519D454` remain private, uninstalled and
uncredited; existing holds remain. The final27 assembly inventory is closed.
The wider90% matching goal remains ACTIVE; host Release and real saves are
untouched. The host sibling has no applicable source tree for this change.
