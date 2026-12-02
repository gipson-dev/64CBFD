# 2829 - Actor matrix-history draw C match

Accepted 2026-12-02. `func_151895F4` in `game/generated_1B5CC0.c` replaces
its zero-return placeholder with the complete actor matrix-history draw.
The 108-word / 432-byte body and slot and 144-byte frame match retail after
68 expected-word guards. Forty words emit directly from C. This is guarded
exactness, not an unguarded compiler match. No insertion, omission, alignment
tail, compiler-profile, shared-header, layout or converted-function-row change.

Production: **4,804/5,525 (86.95%) total**, Game **4,131/4,852 (85.14%)**.
Init 492/492, Debugger 181/181, zero drift, 721 different. **169 more matches
to 4,973/5,525 for 90%.** The wider 90% goal remains active.

## Recovered body and exact caller type

VA 0x151895F4..0x151897A4, prepared 0x1B6AA4..0x1B6C54. Original SHA-256
`108f9980be52fb8c42383714bf1d2bb4765f92ae88d36dd72c88f7c4e7a0829c`.
Interface: `Gfx *func_151895F4(Gfx *,ListNode15188A58 *,s16)`.
It matches the existing ListDraw15188D00 callback type exactly. The earlier
private 24-byte view had a different structure-pointer type. A fresh source
screen proves the corrected existing-node interface preserves all 15 raw
functions and bindings. The first 150 independent screen artifacts remain
sealed. The accepted source uses the existing OwnerBufferNode15188810
extension through its first prefix member; no incompatible function call or
shared-header repair is required. The original name and role comment remain.

Initial count byte+2 zero returns the original Gfx cursor before other reads
or calls. Otherwise resolve identity/channel through func_150849CC and func_1503DA9C,
reloading the actor pointer between calls. Capture history stride byte+1 and
opacity-step byte+3 before func_1502DB20 reads the actor tag at+4. Capture its matrix
count return, render page D_800BE9C0, current actor pointer and count byte+2.
Signed wrapping actor-address difference divided by 0x32C must be in 0..24.
This is a quotient check, not an exact actor-alignment check.

Save actor word+0x94 and replace it with record word+0x14. For every captured
history row, publish matrix buffer+(currentIndex<<6) to D_800DF7C0 and the
fixed-point opacity high byte to D_800DF7C4. Call 1502C974 with the live Gfx
cursor, actor index, signed 16-bit view, 4, 1; retain its returned cursor. Initial
index is page*matrices*stride with 32-bit wrapping; each row adds matrices.
Opacity begins step*96 and advances step*32. Restore the saved actor word
through the **final reloaded record actor pointer**, including provider changes.
Opaque providers may mutate record pointers, flags, counts, bytes and globals;
this recovery establishes their interface, not their complete bodies/gameplay.

The original prepared-image census finds no direct JAL and exactly one aligned
target pointer: 0x232050, D_8008D590[0]. The complete four-word table matches
protected production data. The full 82-word caller func_15188D00 matches retail;
it sign-extends the view, uses the returned Gfx cursor, and reloads next after
the callback. Its source body and object bytes remain fixed.

## Frame, registers and guarded relation

The selected source uses genuine initial-count, render-page and early-product
captures and a late matrix cursor. It emits 108 words / frame 144 without frame
padding or assembly in C. The actual compiler profile remains O2/g3/mips2/o32.
The escaped channel output has the original physical SP+0x64 address. Raw
saved-flags home isSP+0x68 versus retailSP+0x58; raw matrix-count spills and
register roles differ. These private homes are compared by value/lifetime.
Caller saved homes, frame size, GP/SP/RA and escaped observations are checked.

Five finite entry paths and both loop outcomes close a cutpoint relation across
four symbol placements. Entry establishes the relation; each iteration preserves
it, giving loop induction. Ordinary public reads are stable only at an identical
address/width between calls or writes. Distinct reads are independent values,
overapproximating aliases. Every write/call refreshes the public epoch; writes,
calls, arguments, escaped channel observations and returned cursor agree in order.
Twelve effective instruction/private-home controls fail the relation.

This permits read scheduling and private-home differences. It excludes MMIO,
asynchronous observation, private-code/frame introspection, enabled faults and
raw volatile GPR/HI/LO identity. Original word 58 is an unreachable duplicate
actor-state load; it remains literal in both padded streams. Reachable coverage
is 108 raw words and 107 original/padded words. No dead word is called executed.

## Independent execution, owner and image evidence

- 1,974 guest cases /7,896 executions compare original, raw and both padded
 streams. All public bytes, ordered writes/calls, provider observations, return
 and saved state agree. Cases include all four byte fields, signed view and
 actor-quotient boundaries,255 rows, wrapping arithmetic, mutation modes,
 lazy unmapped gates, two stack phases and guest-only overlapping storage.
- 144 executions through the **complete original caller** agree; 279 fired
 original/padded fault-prefix executions agree. Original and both padded
 streams have identical full machine state. Raw fault-PC identity is excluded.
- 1,629 valid native32 cases /4,887 executions pass O0/O2/O3, trapping UBSan
 and strict aliasing. The existing callback type is compiler-checked. Typed
 actor flag words, extended prefix nodes and two 1,024-element Mtx arrays avoid native
 effective-type or out-of-bounds shortcuts. Every one of the 157,974 public bytes, call
 argument and provider observation is compared directly. Eight C mutations
 fail checked exits 19/20. Guest aliases/extreme pointers remain separate.
- Both complete padders equal an independent original-ASM owner substitution.
 All 14 raw/padded neighbors, pools and bindings stay fixed. Both stale-expected
 guard controls fail. No GLOBAL_ASM reference exists in this owner.
- Sixteen real GNU links across four placements qualify 12 relocation sites:
 eight HI/LO and four JAL, including signed-low carries and the adjacent render
 globals. All 108 linked words agree.
- The actual three-stage route is IDO, pad_generated_object, GNU assembly.
 Every fresh raw-owner byte is predicted, including 37 timestamp records;
 all 15 function words/bindings and the complete padded owner agree.
- Independent original-ASM and C full links equal production. Exactly 327 bytes
 change: 325 target code and two symbol-size bytes. No ELF growth, symbol-order
 change or excluded bytes. All 720 protected data owners /189,088 bytes retain
 SHA-256 `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass four fresh pre-install and four fresh installed tests with
equal canonical reports. Closure pins 5,784 frozen inputs, 47 independent qualified
artifacts, 3,674 twin dependencies and 13 independently copied task files. Shared
tools-check passes. The dirty real sibling's 356 dependency paths and two extra
states remain unchanged. No historical broad suite is reported as freshly run.

Source: `cf96974ee0ee5f0dc8411cbede30845f2628fd88d9fd7f7658d4338a24a6f321`.
Raw owner: `2392478a3fd5cf3c1912567b60a7a803e269684bbf8500ad5d9c59138d3a61f0`.
Padded owner: `8fc84bdcc01eb72d2f1115d2241692183931c941dc156dffe785b4bc33d49a0b`.
Production ELF: `77bddd16592e653ae3d409f45a7fa3a5c21396a07be05deaad71fd6d2baa78b8`.
Tools commit: `0d8600cbbdf109679a786155254655a60e56c3f2`.

Evidence: `conker/build/game-actor-matrix-history-draw-151895f4-n179-private/`.
Graphify uses scoped AST reconciliation with complete old-ID retention; no
full-corpus extraction claim. Root README changes only two aggregate rows.
Retail-only applicability: no host edits/builds/launches; Release and parked
candidates remain preserved. Claude calls: 0. Continue the Game matching push.
