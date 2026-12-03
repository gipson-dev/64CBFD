# 2843 - Actor interaction request C match

Accepted 2026-12-03.

`func_150597FC` in `conker/src/game_83300.c` replaces its zero-return placeholder
with the complete masked player scan and actor interaction request. VA
`150597FC..150599C8`, prepared `86CAC..86E78`: **115 words / 460 bytes**, frame
`0x18`, no alignment tail. The original O2/g3/mips2/o32 profile emits 114 words.
Six expected-word/binding guards restore one pure signed comparison, adjust
crossing branches and swap an independent current-player load and velocity
store. Every raw operation is retained; one SLT is inserted and none omitted.
Both normalized complete streams and their named bindings equal retail.
This is a guarded semantic C match.

Production: **4,818 / 5,525 (87.20%) total**,
**4,145 / 4,852 (85.43%) Game**; Init492/492, Debugger181/181, zero drift,
707 different. The full90% goal remains active: required4,973, **155 more**.

The routine captures the signed-byte player count and full-word mask. It scans
for the first masked player whose interaction tag and disable/stun bytes are
clear, whose state word is exactly1 and whose selector byte is notFF. It then
checks the selected player's attachment and health, actor tag, stun/flag/type
alternatives, two zero float comparisons, attachment byte19B and actor typesA8/A9
against the player's first byte at128. Accepted requests clear selected player
velocity3C, tag byte13C with the current-player byte plus100 modulo256, clear
attachment halfword18 and call `func_1505959C(actor, selected_index)`.

Negative captured counts intentionally skip scan eligibility but still probe
player zero. Zero count returns. An early `count <= 0` return would change the
original behavior. Signed zero passes the float equality gates; nonzero,
subnormal, infinite and NaN values fail them. No numeric conversion is added.
The unknown word at128 remains the canonical shared field; object-representation
character access recovers the original first-byte read without guessing its
full-word meaning.

The shared attachment view now exposes an aligned `u16 unk18` within existing
padding. Padding17 shrinks5->1, padding1A preserves the remaining two bytes.
IDO and native32 independently check all97 pre-existing member offsets and
all non-padding widths. `sizeof(struct126)==428`, `sizeof(struct127)==812`,
alignment4 and the enclosing layout remain fixed. No incompatible pointer cast,
volatile access or artificially forced stack frame is introduced.

The header audit conservatively rebuilds **all305 C owners**, using their
**312 actual compiler invocations**, including split-profile recipes. Of these,
304 padded objects are byte-identical. Every code/data section, named symbol
and relocation remains fixed. The debugger object alone changes unallocated
ECOFF type metadata. A controlled before/after compile with identical paths,
command and preprocessed source changes only the exact header proposal. It
adds two member and eleven auxiliary type records. Complete token, file,
symbol, external-string and auxiliary-table comparisons account for the new
metadata; corrupt metadata controls fail. No debug section is excluded.

An ordinary header-only Make dry run names28 compiler commands because existing
rules do not describe all transitive type-header dependencies. The adoption
build explicitly marks the305 frozen source prerequisites for rebuilding with
`-W`. Its full312 command/profile vectors must equal the qualified recipe
vectors before execution. The changed header itself is not suppressed. This
avoids changing source timestamps or rebuilding unrelated assembly owners.

The complete target owner contains89 functions. Both actual five-stage recipes
(preprocess, IDO, asm postprocess, generic padder and assembler) reproduce the
original production object and the selected complete object. All88 neighbors
and pools are unchanged. Both padding APIs equal independent original-target
substitution and reject stale words and bindings. The generated-pad API uses
an explicitly labeled complete ROM/layout-derived owner inventory; it is not
presented as a recovered missing original assembly file.

The comparison proof enumerates all seven syntactic one-iteration paths with
branch-likely annulment: each rejection increments exactly once; selection
increments zero times. The count is immutable, there are no loop calls or
stores and the captured positive signed-byte bound gives1<=index<=count<=127
at the common test. Thus the compiler's `index != count` and retail's signed
`index < count` agree there without wrap. All8,128 reachable counter/bound
pairs satisfy this relation. Negative/zero counts bypass the loop in both.
The LBU/SWC1 pair has disjoint operands and different declared global objects;
its moved LO16 binding is checked. Word, binding, count-width, delay-increment,
branch, halfword-store and operand corruption controls are effective.

The declared player table contains26 real objects. All defined C shifts are
below32: an early valid selection can make a larger captured count legal, and
one-past formation without dereference is covered. Guest-only larger mapped
tables additionally qualify MIPS SLLV modulo32 diagnostics without calling
those extra objects portable C storage.

The complete prepared image has two target JALs: `7FB94` in `func_15052590`
and `DF004` in `func_150B19E0`, and no aligned literal target pointer. Both
pass actor in A0 and discard V0. The first continuation reads actor13D and
either takes its no-call branch or calls `func_150562FC(actor)`. The second
materializes all seven physical words for `func_1505E650`, including its final
delay-slot store. Actual caller execution observes those next-call arguments.
The request's helper receives two full words; caller homes0/4/8/12 and volatile
GPR/FPR/HI/LO clobbers are tested, while saved RA20 and actor home24 remain safe.
The existing helper's body remains unchanged and receives no new credit.

**1,085 guest cases / 4,340 executions** compare original, raw C and both
normalized streams. Every115/114word is visited. Cases include all256 signed
count patterns, all26 slots, full mask bits and wrapped guest shifts, each
rejection gate, A8/A9 byte rules, all tag wrap boundaries, float classes,
legal actor/player aliases, retained/guard bytes and opaque helper mutations.
48 actual caller-window executions observe continuation calls. 324 access-cut
executions compare original/normalized full machine state and access order.

**1,027 native cases / 3,081 executions** pass O0/O2/O3 with separate SDK32
translation units, strict aliasing and trapping UBSan. All used field offsets,
widths, object sizes, complete public byte projections and guard bytes are
checked. Ten deliberately wrong variants fail: negative-count early return,
byte mask, wrong state, omitted health gate, wrong actor flag, full-word128
read, missing velocity clear, wrong tag, partial halfword clear and wrong
helper index. Fixture character copies preserve signaling-NaN payloads without
quieting them in an x87 float return. No FCSR or raw scratch/fault-context
equivalence is claimed.

Twenty independent real GNU links cover disjoint placements of count, mask,
player table, current byte and helper across signed-low carry boundaries.
All114 raw and115 normalized words are checked directly against GNU output.
160 additional executions run those actual raw/original linked streams.

The independent original-substitution and proposed full-image links substitute
all305 conservatively audited owner witnesses. They equal an every-byte
prediction: **356 changed bytes = 354 target code + 2 target-size bytes**.
The sole symbol extent changes12->460. No symbol record is permuted; every
other named definition and every byte is accounted for, with zero exclusions.
All720 protected data owners /189,088 bytes retain SHA256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Fresh pre-install qualification passes from both isolated tools roots with
equal reports. The union freezes6,112 inputs,5,810 available frozen file copies
and50 independent qualified artifacts. Twelve task files and3,833 pinned twin
dependencies are retained; observed tool paths325/326 differ only by the empty
namespace shim. The actual production rebuild/recount and both installed-source replays pass.
The complete production header audit accounts for every rebuilt object and
all new debugger metadata. Shared project tool checks pass. README receives aggregate rows only. Preserve all
parked/held candidates, private inputs, handwritten exclusions, dirty sibling
tools, saves and frozen host Release. Tools are committed before consumer;
no push, host edit/build/launch, Claude call or subagent was used.

Source SHA256 `89bf2a6abf6a84c932cb2f00931bb94bc536b1b9a70e2204d20eb46bbc93e038`.
Header SHA256 `f863881b611c224b51a3ad487a5738873d67504f0f58411b9a946e6d4f51eb20`.
Padded owner SHA256 `e5ca4a763630d503a8101da8eae03ed072547920da1a7ee917e3f897c800bc7b`.
Predicted ELF SHA256 `a04e131ad7d0fa67b17014d09263fcac2358e02e5aeeac18a5a5602a4e0b8a91`.
