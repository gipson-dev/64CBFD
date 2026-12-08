# Ground-rebound effect C match - 2026-12-08

`func_151389A8` replaces its zero-return placeholder in
`conker/src/game_161520.c`. All **134 words / 536 bytes** match with the
original **96-byte frame**. **104 words emit directly**; **30 checked
replacement rows** restore the proved compiler allocation and scheduling.
There are no inserted or omitted words. All **64 other padded owner
functions**, pools and **33 previous owner guards** stay fixed.

The fresh production recount is **4,913 / 5,527 (88.89%)**, Game
**4,240 / 4,854 (87.35%)**, Init **492 / 492**, Debugger **181 / 181**,
with **zero address drift** and **614** still different. The present 90%
threshold is **4,975**; **62 more** matches are needed. Conversion rows and
the denominator are unchanged. The goal remains active.

## Behavior and actual interfaces

VA `151389A8..15138BC0`, ROM `165E58..166070`. The recovered interface is
`s32(state *, f32 previousX, f32 previousY, f32 previousZ, f32 groundHeight,
s32 surfaceAddress)`. The previous coordinates are unused but the original
homes all three complete GP argument words. The fifth argument is a float;
the sixth is a complete address word, passed by the actual parents as
`state + 0x114`. It must not be narrowed to a byte or interpreted as a
surface selector. The local typed record has the retail 0x64-byte extent.
No shared header changes are required.

The callback first places the object at its extent above the queried ground,
damps three velocity and three rotational-velocity components, and negates
the vertical damping. A strict `fabsf(verticalVelocity) < 4.0f` test clears
motion, friction and the original flag bits through mask `0xFFFFFF96`.
Mode 2 skips the contact effect. Other modes snapshot the contact point,
choose kind zero only for mode zero, call the floating RNG once and the
integer RNG twice, then read mutable scale constants, extents, priority and
identity for the eleven-argument `func_151D9B8C` submission. Unsigned modulo
101 and the original rounded floating operations are preserved. Timer clear
occurs after the emitter. Every path returns integer **1**.

The sole aligned target pointer is index **8** in the **15-entry**
`D_80089934` region, ROM `22E414` / VA `80089954`. There are no direct JAL/J
references. `D_80089970` begins the following separate callback region.
The two genuine root invocations occur in complete original
`func_15132DDC` (**320 words**, frame 0x380) and `func_15133894`
(**80 words**, frame 0x50). The larger parent's other two indirect calls
use different tables and are modeled separately. Its production body is
still a three-word placeholder: original-parent qualification does not
convert or credit it. The smaller production caller remains literal assembly.

The SDK emitter is `void(u8,f32,u8,s32,struct17 *,s16,u8,u8,u8,u8,s32)`.
The actual SDK point type is three floats, size 12. The integer RNG remains
its existing handwritten implementation and receives no C credit. Constant
globals remain mutable, including the exercised alias with record extents.

## Qualification and limits

| Gate | Result |
| --- | --- |
| Universal transfer | The first 52 physics words are literal original. Changed blocks 52..70 and 82..113 are proved at the next call or return for both mode decisions, all live GP/private point/kind/outgoing words, HI/LO and five ordered uninterpreted floating primitives. Five binding layouts include signed HI/LO carries and aliased globals. Twenty mode path pairs and nine effective controls pass. Differing volatile FP roles are proved dead. The domain is completed ordinary execution with a private O32 frame and typed provider contracts; raw precise fault or FP trap-prefix equivalence is not claimed. |
| Guest/reference | 582 cases / 1,746 original/raw/normalized executions cover all **131 reachable words**. Unreachable original words 70, 117 and 121 remain intact. All eleven emitter argument words, point representations, complete public/private memory, result 1 and saved GP/FP agree. Modes include signed zero, infinities and NaNs; strict threshold edges, copied NaN payloads, helper mutation, escaped private point writes and global-record aliasing are exercised. Arithmetic is bounded finite single precision/RNE, without a hardware FCSR model. |
| Native SDK32 | 582 cases at each of O0/O2/O3, **1,746 runs**, using actual SDK32 record/point sizes and offsets, a separate typed caller, LTO, strict aliasing, trapping UBSan and SSE ABI. Complete provider transcripts and final public bytes match. Six compiled wrong implementations change the threshold, unsigned modulo, mode, point height, timer or result; each differs. Native uses separate public backing; aliasing is covered by guest/symbolic checks. |
| Complete original callers | 512 cases / **1,536 executions** cover all **400 parent words**, with 26 large-parent and 22 small-parent root entries. All six actual callback arguments and each target entry are independently checked. Live parent frames and saved GP/FP remain fixed; neither parent has live FP values immediately after the root. Sixteen effective controls over eighteen forced positive executions reject early/result, frame, saved GP/FP, ground-height, surface-address and previous-position errors in both parents. Providers use explicit bounded copy/move/query/wall/normal/amplitude/auxiliary contracts. |
| Guards and rebases | Thirty expected-word/relocation/removed-row/mutated-source controls plus a duplicate produce **121 effective rejections**. **Sixteen GNU links** cover four layouts and five symbols. The entire normalized owner equals an independent original-target assembly substitution. |
| Access boundaries | **141** original/normalized cut pairs compare the complete state at each selected access boundary. Original and normalized instructions are literal identical; this does not establish portable C fault semantics or raw compiler trap prefixes. |

Early shape, reference-location and harness-assumption failures remain
retained as separate private versions. The reused machine was extended for
literal NEG.S/ABS.S, SQRT.S and the aligned unaligned-word pair sequences
needed by the complete parents. Failed probes are not counted as passes.

## Actual owner recipe and complete linked image

This owner has a special **six-stage / two-compiler** recipe. It preprocesses
the main source, compiles it with IDO 5.3 O2/g3/mips2/o32, postprocesses
GLOBAL_ASM, compiles the unchanged
`game/translation_units/161520_actor_point_effects.c`, then pads with the
retained `func_15138BC0` override and `jtbl_800A4350_game` before assembling.
The main raw object contains 64 functions; its **63 other functions** and
pools are fixed. The retained override makes 65 padded functions in total.

Output paths change the separate effects object's **nonallocated `.mdebug`**
payload, sometimes including its size. The full section/property, nonzero-gap
and ECOFF-table audit accounts for that difference. Every nondebug payload,
function, relocation and pool is fixed. The assembled padded owner contains
no `.mdebug`. There are no full-image exclusions.

The isolated actual Make audits **1,454 link inputs**, with **1,453 other
objects** byte-identical. Its ELF equals the independent original-substitution
link and a full-byte prediction. Exactly **456 bytes** change: **394 target
code bytes** and **62 metadata bytes**, including **six exact named-symbol
permutations** and the target size change. ELF growth and exclusions are zero.
All **5,947 other named functions**, bodies/addresses/extents, all conversion
rows and **189,088 protected Game-data bytes** remain fixed.

Production repeats the actual two-compiler recipe and recount, checks the
same complete predicted ELF, and freshly hashes all frozen source/toolchain
and recorded build inputs. There are **1,455 recorded objects**: 1,454 linked
objects plus the unchanged unlinked `21D1B0.s.o` Make prerequisite. Only the
declared owner source, guard ledger, padded object and ELF change.
Production ELF SHA-256:

`74f78c088b94f1b9ab24143c8887ea480f99403e80bdb6525c8b220ed0dff586`

An obsolete placeholder comment is removed from the selected source before
production. Its C token stream is identical; eleven task Python files stay
fixed and the manifest adds only that allowed source hash. Earlier semantic
receipts are explicitly reused through this exact identity. Actual production
compilation verifies the same entire padded object and ELF.

All **eight focused checks** pass freshly in embedded and owned-overlay
tools namespaces before and after installation. Shared tool smoke checks pass
in both. Frozen helper/fixture fingerprints explicitly qualify reuse of the
unchanged broad padder suites. No shared SDK change requires a broad rebuild.
The real dirty tools sibling remains untouched. No host-port build, launch or
gameplay acceptance is implied; its frozen Release remains unchanged.

## Handoff

The private evidence root is
`conker/build/game-next-function-151389a8-n300-private`. Successful gate
receipts are versioned separately from failed probes. Independent sealed
copies retain closed qualification artifacts; no existing build evidence or
private ROM/save is deleted. Graph reconciliation retains all previous IDs
and existing qualifications; any scoped AST reconciliation is explicitly
distinguished from full-corpus extraction. Tools are committed before the
consumer pin/source/docs, without a remote push.

Continue the ordinary Game queue by qualifying `func_15084A18` next; it is
**unconverted and uncredited** here. Retain the final 27 absolute-C symbol
and progress-span inventory audit before treating the wider goal as complete.

Fresh focused replay (choose a new owned output child):

```sh
CBFD_GROUND_REBOUND_EFFECT_151389A8_OUT="$PWD/conker/build/game-next-function-151389a8-n300-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_ground_rebound_effect_151389a8_match -v
```

Private ROM/compiler/build inputs remain outside Git. Root README changes
are restricted to the two aggregate status rows.
