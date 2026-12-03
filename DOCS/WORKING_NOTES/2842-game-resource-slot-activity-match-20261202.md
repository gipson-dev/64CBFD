# 2842 - Resource-slot activity C match

Accepted 2026-12-02. `func_1517DE5C` in `conker/src/game/generated_1A89B0.c`
replaces its zero-return placeholder with the complete activity/reset pass.
VA `1517DE5C..1517E05C`, prepared `1AB30C..1AB50C`: 128 words / 512 bytes,
frame `0x28`, no alignment tail. The unchanged O2/g3/mips2/o32 profile emits
all 128 operations. Sixty-seven raw words already agree at their linked
positions; 71 expected-word/binding guards normalize proved register roles,
eight independent address/constant moves and typed field aliases. No instruction
is inserted or omitted. This is a guarded semantic C match.

Production **4,817 / 5,525 (87.19%) total**, **4,144 / 4,852 (85.41%) Game**.
Init 492/492, Debugger 181/181; zero address drift, 708 different. The active
90% goal requires 4,973 accepted total: **156 more matches**.

## Recovered behavior and measured ABI

1. Test the complete 32-bit `D_800DDD20`; zero skips the body.
2. Clear byte `state` at offset 12 in all fifteen 16-byte `ResourceSlot` records.
   The named end label is the slot base plus 240. The unsigned address comparison
   preserves the original SDK32 cursor test.
3. Call `func_1517BBAC` with eight physical words: the first actor's three
   float positions truncated to signed 32-bit integers, radius 1500, the current
   camera's `unk380` float, and its `unk2F8/2FC/300` floats truncated to s32.
   The float is the fifth argument at callerSP+16, not a promoted double.
4. Reload current destinations and state after the opaque helper. For each of
   fifteen 104-byte destination records, clear its first pointer and the slot's
   pending pointer only when the destination is present and state is zero.
   The global gate is not checked again, and no allocation is freed here.

The source uses canonical `struct127` actor and `struct108` camera fields and
the existing `ResourceSlot` header. A local `ResourceDestination1A89B0` view
names only the first pointer and retains the remaining 100 bytes. The real
destination array ends exactly at the slot array. Unknown fields remain unnamed.
No shared-header, caller-source, compiler-profile, layout or conversion-row
change is needed.

The sole direct target JAL is prepared `1A1F18`, VA `15174A68`, within
`func_151749F8`. The original window's disable byte either skips the activity
call or continues at `15174A70` to the next frame-layer call. V0 is not consumed.
The prepared image has no aligned literal pointer to this target.

## Explicit companion delta: still unmatched

`func_1517BBAC` remains a known zero-return C placeholder. Its signature is now
`s32(s32,s32,s32,s32,f32,s32,s32,s32)` to prevent default float promotion at the
new call. The retail dispatcher stores the first four full words in its incoming
homes and reads the fifth as a single float; narrowing those parameters to s16
would discard valid bits.

This declaration causes the placeholder to emit seven words instead of three:
four incoming argument-home stores at SP+0/4/8/12, then the existing zero-return
sequence. The complete delta is audited, linked and predicted explicitly. Thirty-two
isolated guest executions check every memory byte and register, the four stores,
and the unchanged return zero. The target reserves all eight outgoing homes and
saves RA outside them at SP+36. The helper has one prepared JAL, from this target.
**The dispatcher receives zero matching credit and its real behavior is not
claimed recovered.** The other twelve owner functions and pools are unchanged.

## Closed instruction and relocation proof

The proof clones branch delay slots and applies opaque volatile GPR/FPR clobbers
after the call delay. It checks 143 CFG states, operand reaching definitions,
saved-register/stack/return-address lifetime and instruction classes. The eight
moved operations are nontrapping integer LUI/ADDIU definitions. Their inputs and
all consumers retain the same definition identities; the later GPR allocation
change retains the same live values at each instruction/delay context.
All other opcodes, immediates, float operations, loads/stores, calls and branch
positions remain fixed. Physical scratch-register/fault-context identity is not
claimed for the raw C stream. Both normalized streams are literal original code.

Field labels are tied to their parent plus measured offsets: destinations
+0/104/208/312 and slots +0/8/12/24/28/40/44/240. Nine corruption controls reject
wrong frame, stride, radius, float field, branch, state, pending store, loop limit
and a live-register collision. Both complete padding APIs equal independent
original-target substitution and reject a stale expected word.

Twenty real GNU links use four independent placements of destination, slot,
count, actor, view-pointer and helper parents around signed-low carry boundaries.
The raw compiler object's actual relocation order is retained. A prior generic
binding helper sorted relocations by instruction offset; a diagnostic caught
its wrong HI carry when multiple same-symbol addends overlap. The task uses an
ELF-order binder and verifies it directly against GNU output. No shared helper
or compiler was changed. Thirty-two additional guest runs execute those actual
raw/original linked streams at the independent placements.

Six actual Make stages reproduce complete original and selected owner recipes.
Original padding is byte-for-byte frozen production; selected padding is exactly
the qualified object, including the separately audited typed placeholder.

## Execution and whole-image evidence

651 guest cases / 2,604 executions compare original, raw and both padded streams.
Every one of the 128 words is visited in every stream. Cases cover all 256
activity-byte values, full-word gate bits, all fifteen slots, null and arbitrary
word handles, pending-pointer conditions, clear-before-call observations,
post-helper state/destination/pending mutations, retained bytes and gate/camera/
actor mutation. Eight outgoing homes and all volatile GPR/FPR values are clobbered.
All public bytes, helper arguments/observations and saved state agree. Original
and both normalized complete machine states agree. The real caller window adds
144 executions; instruction access cuts add 429 original/normalized executions.

651 native cases / 1,953 executions pass at O0/O2/O3 with separate translation
units, strict aliasing and trapping UBSan. Canonical actor/camera offsets and
extents, 16-byte slots, 104-byte destinations and their real enclosing storage
are asserted. Numeric/endian projections check every public/retained/guard byte
and all eight helper argument words. Ten deliberately incorrect source variants
fail at runtime: byte gate, missing activity clear, either missing pointer clear,
inverted activity, omitted final slot, gate recheck, narrowed actor coordinate,
wrong camera field and wrong radius.

Float-to-s32 C execution is qualified for finite singles with representable
truncated results. Signed zero, fractional values, subnormals and near-s32 limits
are included. The fifth float is transported bitwise, including infinities and
NaN payloads. Invalid coordinate conversions and FCSR/trap equivalence are not
claimed; exact normalized instructions retain the retail conversion operations.

Independent original/C whole-image links equal an every-byte prediction:
**663 changed bytes = 420 code + 243 symbol-table serialization bytes**.
Both changed slots are explicit: target size 12->512 and typed placeholder
12->28. Fourteen named symbol records change serialized order; their named
definitions, values and all other attributes are unchanged. The table/string
multisets and their exact serialization are closed, with zero comparison
exclusions and zero function-address drift. All 720 protected owners / 189,088
bytes retain SHA256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Fresh pre-install and installed suites run from both isolated tools roots with
equal canonical reports and pinned dependency closures. The baseline freezes
5,967 inputs / 5,553 copies, 37 independent qualified artifacts and 3,822 twin
dependencies; nine task files are retained. The actual production recount and
shared tools-check pass. README receives two aggregate rows only. Scoped graph
reconciliation retains old IDs and marks the typed companion uncredited. Tools
are committed before the consumer, followed by committed-bank replay and six
process-local drift controls.

Source SHA256 `b83e1cce41d02bb58b3e81b530ebe4f107ab5a1e0e8c58d09cd6bd7980bf9c49`.
Padded owner SHA256 `18c77d6754cd8cb12f9a4b936cee65c36dd24d93b104bd009a49c17cf777a4f0`.
ELF SHA256 `0c5e284eb387c8f3c37529d9b8be133e27846d112944a807e70aa37550b59b63`.

The preceding private `func_1510D404` investigation remains held and uncredited:
eight source screens and four diagnostic profile probes did not recover the
retail 96-byte frame and captured end-bound spill. Preserve that packet rather
than adding frame guards or broad profile changes. Continue the ordinary Game
inventory toward the full 90% goal. Preserve parked N138/N147, handwritten
exclusions, real dirty sibling tools, saves and frozen host Release. No push or
host changes. Routine Claude calls and subagents zero.
