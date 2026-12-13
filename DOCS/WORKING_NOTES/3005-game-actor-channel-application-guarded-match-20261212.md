# Game actor channel application guarded match

Verified: 2026-12-12. Target `func_1502178C`, VA
`0x1502178C..0x15021DB8`, ROM `0x4EC3C..0x4F268`, source
`conker/src/game/generated_49D30.c`.

The six-word zero-return placeholder is replaced by the complete actor channel
application routine. Its recovered API is
`void(void *expectedActor, s32 group, s32 index)`. The existing address name
preserves cross references; local names, views and comments describe the actual
actor/channel effects. Three other source owners change only this typed forward
declaration. No unrelated body, shared SDK structure or Makefile is changed.

## Recovered behavior

An enabled byte must equal one. The routine clears the busy gate, captures the
selected bound, and applies either one channel or the captured group count.
The index-plus-one calculation uses unsigned addition before signed conversion
to retain the original wrap at INT_MAX. A captured gate-cell pointer supplies
the unsigned halfword gate. Eight-byte descriptors require kind two; their
unsigned actor argument goes to the existing lookup. Null or nonmatching actor
identity skips the channel. The byte probe slot is the SDK actor-array index
plus one. All three old coordinates, including the real old-Y stack store,
are captured before applying the 0x44-byte value record.

X, Y plus vertical offset, and Z are applied to the actor, with the original
duplicate Y store and later reloads. For an actor without the stationary flag,
the planar distance uses dz squared plus dx squared, then doubles the square
root when nonzero. An optional feedback object receives another doubling.
The local `SequenceMotionFeedback49D30` view names only its observed first
float; SDK `struct126` is not redefined. Stationary actors use zero speed.
The 0x54 and 0xCC fields are cleared on their original paths.

The first byte of the existing word `D_800D35DC` publishes the probe slot around
the terrain query; its other three bytes remain intact. The fourteen-argument
probe includes actor output pointers, a distinct local height output, XYZ and
duplicate Y, the actor, -10000.0f, and a reload of expectedActor Y. The actual
34-word `func_1510E7A4` wrapper forwards these to sixteen arguments of
`func_1510E950`, inserting its two literal zeros. The large query remains opaque.
The probe byte is cleared, returned height is stored, and the vertical delta
uses the actor Y after the helper. Interaction state one checks water against
the -10000 sentinel and current Y; the dry path also clears halfword 0xB2.

Optional X/Y scales use -9999.0f as absent and multiply present values by 0.01f;
the scale callback runs only when a scale changed. There is no scale-Z effect.
Rotation X and Z are stored, while rotation Y plus 180 is repeatedly wrapped
into the original interval. Its multiply by 182.04445f uses unsigned conversion
before subtracting 0x4000 into three halfword headings. Parameter 0x34 clamps
to [0,255], converts through unsigned, and supplies the low command byte.
After command submission, current XYZ become the old coordinates. Completion
sets the busy gate to one.

## Natural shape, bindings and guards

The complete C naturally emits all 395 words and the retail 232-byte frame
under the owner's existing main O2/g3 MIPS2/O32 no-unroll profile. Its saved
S0 through S6 and RA occupy 0x70..0x8C, and F20 through F30 use 0x40..0x68.
The probe-height local is at entry-SP minus eight, retail SP+0xE0. The opening
21 bound words agree directly. Retaining the real probe-Y value and a byte
probe slot closes the register/frame shape. No source padding, invented frame
field, volatile workaround, frame guard or profile change is used.

There are 131 untouched raw words, 139 matching bound positions and 264
expected-word/binding guards, including eight binding-only rows. All previous
1,717 owner rows remain an identical prefix, producing 1,981 owner rows.
There are no insertions, omissions, retired rows or slot growth. Private
captures map raw 0xA8 to retail 0xAC, 0xC4 to 0xBC, and old XYZ
0xC8/0xCC/0xD0 to 0xC4/0xC8/0xCC; the captured limit stays at 0xD8.
Twenty local-capture cases and sixteen effective instruction controls pass.

The synthetic absolute symbol `D_7FFFC000` is the integer 0x7FFFC000, not
a memory pointer. Its HI/LO pair must remain fixed, including its HI carry.
Eighteen bindings and 36 relocations pass sixteen independent GNU links.
Both real padders equal an independent original-function substitution; all
56 primary neighbors stay fixed in both existing raw profiles. The four new
literal words reproduce `C61C3C00 C61C4000 3C23D70A 43360B61` at immutable
`0x80096A00..0x80096A0C`. Existing protected data is not extended. All 530
stale-word/binding controls and three replacement/stub controls reject bad input.

The three separately owned callers contain 65 functions in total. Their raw
payloads and pools, and each whole padded object, remain unchanged. Complete
GLOBAL_ASM processing is included. The additional original input
`conker/asm/nonmatchings/game_77AD0/func_150528C8.s` is explicitly frozen and
carried in the compiler context and next checkpoint. All 14,850 original input
identities are checked before installation. The final full-owner SDK32/IDO
checks freshly verify 26 type/layout pins. The 58 unchanged rejection controls
from the earlier SDK receipt are explicitly reused under identical interfaces.

## Execution evidence and limits

The independent bitwise model passes 152 ordinary cases and 304 original/raw
runs. All 98,040 public bytes, float bits, call arguments, 812-byte actor call
snapshots, probe-byte effects and saved ABI state agree. Cases reach 380 of
395 retail words. The remaining fifteen instruction indices are
116, 137, 192, 284, 285, 286, 287, 290, 314, 323, 350, 351, 352, 353 and 356;
literal checks retain them. They are not all claimed unreachable.

Bounded symbolic checks qualify independently initialized public float inputs,
their associations, predicates, casts, complete call arguments and actor bytes,
and each byte's write sequence between calls. Opaque writes reset expression
tags even when the numeric byte is unchanged. Only finite two-operand add/mul
commutation is allowed. This does not enumerate arbitrary pointer/control
inputs or establish all-input FCSR behavior. Finite bounded nontrapping float
execution is an oracle extension, not hardware FP emulation.

Original/fitted execution fires 485 actual access cuts and compares complete
literal state, including FCSR. Another 198 binary-only private aliases produce
164 returns, eight assertion outcomes and 26 equal dispatch prefixes bounded
at 4,096 instructions. Those prefixes are observation limits, not hardware
fault or nontermination proofs. Full raw fault-state and native private-alias
parity are not claimed.

The full ROM census finds thirteen aligned direct calls and no aligned pointer
literals. Twelve complete parent images agree with ROM; their authentic call
windows pass 156 cases and 468 original/raw/fitted runs. Three full-word O32
arguments and actual delay operations are checked. The short first CB98 window
seeds A0/A1 as entry preconditions. The 58898 window seeds F4 from the pinned
retail literal. Some parents return unspecified V0; their return ABIs and
complete parent execution remain unqualified. The actual 34-word query wrapper
passes nine cases, 27 runs and twelve logical queries, checking all 14-to-16
arguments and inserted zeros while keeping its large provider opaque.

Fresh literal vectors supply 78 native cases, 702 calls across O0, O2-LTO and
O3-LTO. Root, typed direct/indirect caller, actual wrapper C and driver are four
real SDK32 translation units. Strict aliasing, UBSan traps and fatal LTO type
mismatches stay enabled. Full byte codecs, real actor arrays and typed feedback
storage, bank canaries and the word's actual first-byte representation are
checked. Nine defined negative controls fail with mismatch codes. There are
no NaN/output masks. Invalid NaN-to-integer and guest FCSR cases are excluded
from native execution. Native height is a distinct aligned stable C object;
the emitted MIPS stack home has its own literal check. Full providers, physical
guest stack correspondence, hardware and gameplay remain outside this proof.

One bounded Claude packet review supplied useful observed-stride/register
facts. Its causal claim that the byte view alone changes register allocation
was rejected by direct counterexamples: both byte forms emitted identical
payloads and bindings. Review prose did not substitute for the independent
qualification, and no second advisory call was made.

## Complete image, adoption and continuation

Isolated actual Make executes five IDO invocations and fifteen owner recipe
stages in 47.77 seconds. Its complete ELF equals both an independent original
substitution and an independent whole-image prediction: 1,240 changed bytes,
1,165 in target code and 75 in metadata, with seven closed symbol permutations.
There is no image growth or exclusion. All 5,947 other named functions,
1,455 objects (other 1,454 whole-byte fixed), and 189,088 protected bytes across
720 owners are audited. Five corruption controls reject undeclared changes.

Ordinary production executes the unchanged plan of 705 compiler invocations,
with no force-old targets, in 446.83 seconds. Both root
raw profiles and all three caller owners agree with the selected evidence.
The complete ELF equals the prediction, map and conversion rows stay fixed,
protected data agrees, and the next normal build requires zero compiles.

The sealed eighteen-file `game_actor_channel_apply_1502178c_match` family
passes eight roles in both tools namespaces before and after installation.
Each cold replay executes all twelve real qualification modules. Installed
source roles use pinned contexts during production; the unchanged eighth
image function runs only after production passes. Shared checks pass and
10,717 unchanged helpers/fixtures are freshly fingerprinted. Previous unchanged
broad suites are explicitly reused. The isolated sibling namespace uses 2,972
independent identical-sibling copies and 7,918 frozen dependency links; all
358 real sibling dirty states remain preserved.

The private bank `private-bank-v55.zip`, SHA-256 `37805ce85e568a12710c0311cebf9e2ffc1a924fab4e66dd705430e7424441f9`,
is independently read back. All planned overwritten outputs were detached
before atomic installation. Final source identities are:

- `conker/src/game/generated_49D30.c`: `4e84ccc04324a69e47bdf671cac1721a9e12f7d873370e3a73a6c2b0b3f1ea0b`.
- `conker/src/game/generated_DE5A0.c`: `af6e7cc732bad6089114e8400786252b61d07e6f5983343a24f01331d09a2cb6`.
- `conker/src/game/generated_10DD20.c`: `5d2385018a218f6a34d7818ebaa62b7911be17e7cccc89ee809ab1245647d0fa`.
- `conker/src/game_77AD0.c`: `ba39dc5cbd154576f70c56e8afbf16910be5d0437002cf986bbd9b673bd40667`.

Padded primary owner: `39c7171cd45fbd035da9895d24e83494532e08329b6af2d8ed278b2ce87305d8`.
Production ELF: `66ac2fad32d54e875fb11d9b5aa6c4a80ba8be15942e56f810bcf1887f918b14`. The graph refresh, tools-first
local commits and final read-back bank complete this checkpoint. Every fresh
post replay file and every final task file is retained in the final bank.

Fresh production recount is **4,966 / 5,527 (89.85%)** overall and
**4,293 / 4,854 (88.44%)** in Game. Init is 492/492, Debugger 181/181,
address drift zero, and 561 converted functions remain different. The
intermediate 90% threshold needs nine more; the active 95% threshold of 5,251
needs 285 more. The wider goal remains open.

The sampled sibling-host routine remains an empty stub without active build
provenance. Automatic transfer is not applicable. Host files, Release and saves
remain unchanged. Both repositories are committed locally, without a push.

## Continue the wider goal

- [x] Recover, qualify, bank, adopt and recount `func_1502178C`.
- [ ] Query and qualify `func_15021DB8`, then continue ordinary Game matching.
- [ ] Keep N330/N332/N339/N344 private and uncredited; retain final27 ASM boundaries.

Preserve banks, baselines, failed screens and sibling work. The next candidate
receives no credit before its complete acceptance gates pass.
