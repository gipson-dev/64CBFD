# Actor effect selector match - 2026-12-11

`func_15070F60` replaces its zero-return placeholder in
`conker/src/game_981E0.c`. Its complete retail body is **180 instructions /
720 bytes**, VA `0x15070F60..0x15071230`, ROM `0x9E410..0x9E6E0`, without
an alignment tail. Both raw C and retail use the **152-byte frame**.
**127 words emit directly;53 checked guards normalize closed GPR allocation
and private outgoing-argument store scheduling.** No insertion, omission,
frame, branch, call, floating-computation or algorithm guards are used.
The MFC1 changes rename only the GPR destination, retaining the FPR source.
The current placeholder actually emitted four words /16 bytes; the prior
next-target handoff's three-word estimate is corrected by the raw object.

Normal-production recount is **4,943 / 5,527 (89.43%)** total and
**4,270 / 4,854 (87.97%)** Game. Init remains492/492 and Debugger181/181,
zero drift,584 different. **32 more** verified C matches reach the current
90% threshold of4,975/5,527. Conversion rows and denominators remain fixed.
Only this previously unfinished C function earns a new match.

The local interface is `void func_15070F60(volatile u8 choice)`.
The low incoming byte selects matrix index1 for nonzero or2 for zero,
then the same burst mode. Retail reloads that byte after the transform.
The qualifier retains both reads under IDO; the legacy compiler requires
the matching qualifier in the owner-local forward declaration. Native GCC
accepts the standard compatible declaration without that top-level
qualifier. This is a compiler-profile constraint, not a different native
algorithm. The original historical C return declaration is not proved;
both measured callers ignore the incidental return register.

The complete nine-word wrappers `func_15071230` and `func_15071254` pass
0 and1 respectively, ignoring their own full-word callback arguments.
They occupy slots77/78 of the real171-entry `void(*)(s32)` callback table.
The aligned ROM census finds the target's two literal JALs at0x9E6EC and
0x9E710 and no aligned literal target pointers. This does not claim a
universal computed-caller census. Both wrapper bodies and bindings remain
literal retail output despite the corrected target prototype.

The routine copies `(0,0,278)` and `(0,0,556)` before checking the current
actor's nonnull matrix and non-0xF low flags. These constants remain exact
at `D_80099BA0` /ROM0x23E660 and `D_80099BAC` /ROM0x23E66C, with final
component bits0x438B0000 and0x440B0000. It draws two floats for
`sample*180+150` and `sample*2+2.5`, transforms the first vector through
the selected matrix at+0x40 or+0x80, and captures the burst mode.

The first two integer draws explicitly precede the third float draw.
The14-argument burst uses unsigned ranges `%5+5` and `%156+100` and
`sample*4000+4000`. It then initializes the actual6-byte Header with kind3,
callback-1, duration `(u32)draw%5+3` and mode0. Byte5 remains unspecified
padding. The12-byte Header2 captures truncated coordinates from the live
point before the final integer draw; the11-argument factory uses
`(u32)draw%201+55` and the original255/zero arguments, context0.

The point stays live through two more submissions: `func_151D5404` with
506.0f,1013.0f,0.000987166888f,15,20,255,0 and `func_151D5334` with the
same floats and5,255,0. Their float bits are0x43FD0000,0x447D4000 and
0x3A8163D3. There are12 top-level calls in order
float,float,transform,integer,integer,float,burst,integer,integer,factory,
first point effect,second point effect. Transitive helper internals are not
counted as these12 observations and are not claimed newly reconstructed.

Actual C transform/factory definitions establish the array/matrix interface
and6-byte header copy. The two final consumers remain original assembly.
The existing SDK word declarations are retained for this fixed argument
domain: the assembly's signed16 and byte reads receive representable
15/20/255/0 and5/255/0 values. No incompatible independent C definition or
universal narrow consumer API is invented. Shared headers and Make rules
remain unchanged. Existing `struct17`, actual array views, Header and
Header2 provide the correct object sizes and lifetimes.

A diagnostic source with unsequenced RNG call arguments emits all180 retail
words directly under IDO. It is rejected: the SDK32 order discriminator
returns ordinary exit11 under O0/O2/O3 because the native draw order differs.
The selected source explicitly sequences the draws and passes all three.
Changing signed temporary declarations, stride spelling, comma expressions
or grouping draw fields does not improve its127 direct words; the extra
matrix local increases the frame to160 and is rejected. Failed and inferior
experiments remain in the private bank, without installation or credit.

The53 guards preserve every instruction's computation and value flow.
A symbolic def/use checker covers all180 instructions over12 paths,
including both stack phases and both choices at each selector branch.
It compares every branch expression, call argument and complete private
frame at every helper boundary, and complete final private memory,
GPR/FPR and HI/LO state. Opaque helpers may mutate every published live
object and external memory, with valid SDK objects disjoint from the private
frame. Eight changed-instruction controls reject. Ordered FP expressions
are retained without algebraic normalization. Raw transient registers,
raw fault-prefix identity, invalid aliases and hardware FCSR are not claimed.

Both complete generic-owner output and the isolated generated-root route
equal independent original-assembly substitution. All327 other raw/padded
function bodies/bindings and pools remain fixed; all491 prior owner guards
and the ledger prefix remain intact. Guards explicitly check the four moved
HI16/LO16 relocation positions.106 changed-word and six changed-relocation
controls reject. Sixteen GNU links exercise four rebases and HI/LO carry
boundaries. The secondary complete-generated-owner route remains unsupported
by the pre-existing `func_1506EE60` 0x50/0x4C overflow. The actual generic
recipe and whole-image audit still include the existing overflow section.

SDK checks pass30 layout pins and62 effective ABI/layout rejects across
IDO and native GCC, plus one legacy IDO qualifier reject and the matching
native compatibility positive. Actual typed root/wrappers, the callback
table, SDK long32 types, point union/array views,6-byte Header,12-byte
Header2 and actual C-provider definitions are checked.

Root guest execution passes1,250 cases /3,750 executions across literal
original, raw and padded streams, reaches all180 instructions, and passes
165 original/padded access-cut pairs. All256 selector and flag bytes,
high argument words, full unsigned RNG classes, float specials, empty
gates, both outcomes and all512 legal provider-mutation combinations are
covered. Point, first input vector, parameters, Header and Header2 may be
retained and mutated while live. Complete final memory and GPR/FPR/HI/LO
agree without private-byte exclusions. Connected wrappers pass1,536 cases /
4,608 executions, all18 caller instructions and156 access-cut pairs.

Native32 execution passes1,243 cases at O0/O2/O3 with strict aliasing, LTO
and all UBSan traps enabled. Seven guest-only invalid float coordinate
casts are excluded from portable C execution. All12 argument lists,
meaningful Header fields and retained values are observed, using two live
actor addresses with complete actor/matrix canaries. NaN float observations
compare as NaNs; other bits are exact. Eighteen defined wrong bodies return
ordinary exit11, including a late integer snapshot and reversed final
submissions. Expired local pointers are cleared without dereferencing them.
Freestanding startup realigns the stack. The existing warning profile is
retained, and all UBSan traps remain enabled.

The native data preparation now decodes the immutable instruction tuple
once per role. Its generated complete C input is byte-identical to all
three prior qualified profiles, and all18 control substitutions are fixed.
Closed native test sources/binaries are losslessly compressed after their
process exits, with hashes and timestamps verified unchanged. Production,
frozen inputs and compiler contexts are not compressed by this test helper.

The focused nine-test suite runs freshly before and after installation in
the embedded tools checkout and an isolated sibling overlay. Shared checks
pass in both;10,364 existing Python/JSON inputs are freshly fingerprinted,
with unchanged broad suites explicitly reused. The real sibling's358
recorded states remain untouched. The frozen compiler context retains2,006
files, with independent selected source and guard inputs.

The actual five-stage owner recipe, full private Make/link, independent
literal substitution link and complete ELF prediction agree. Normal
production executes704 IDO commands under unchanged profiles and no
force-old overrides, followed by zero additional compiler invocations.
All1,455 objects, other5,947 named functions and189,088 protected data
bytes are audited. The ELF changes583 bytes:561 code and22 symbol metadata,
with no growth, three symbol permutations and zero image exclusions.
Four unrelated-byte predictor controls reject. Other1,454 objects, the
complete linker map, original assembly, headers, profiles, layout,
symbols and conversion/progress rows remain fixed.

Production ELF SHA-256:
`f55f76cbe037461ff2d322826b5a000691ff02631440f62486e0d72b98836204`.
Complete padded owner SHA-256:
`7106baf9539460d39b13f316af86f6e37cda9233a0a1d8a6673fdb08a5ad9d3e`.
Original720-byte root SHA-256:
`b53912f2e152d575fc9e7ef18496e67cfc2ba9e0f8a1be58c499f9288434dbd7`.
Anchor consumer8cb2ac0a264e642c5fa36f52fbe409f091898f90 and tools
bf21defb79334a99a98dcf38649f9a43e5464f2a are recorded in anchor-v1.
Private-bank-v33 and the final checkpoint retain exact archive hashes and
independent read-back receipts in the ignored N336 directory.

Graphify was queried first. Its ordinary update is recorded; the scoped
AST refresh retains all101,247 old IDs and33 N327 annotations. This updates
the current owner and12 task Python files, not a full-corpus re-extraction.
Tools are committed before the consumer source, two aggregate README rows,
this note, five concise indexes and tools pin. Actual hook producers must
be observed through termination before final banking. No push is requested.
Codex is the sole writer and uses zero Claude calls. REA's known MIPS
adapter limitation is reused without repeating setup.

Next qualify ordinary Game `func_150E68B0` (181 words,
`generated_113D60`) from its full retail body, actual callers and profile.
N330/N332 remain private/uninstalled/uncredited, the final27 ASM audit stays
closed and the90% goal remains active. Frozen Release, real saves, private
inputs, old archive banks and compiler contexts are preserved; no applicable
host source tree requires a sibling change for this retail recovery.
