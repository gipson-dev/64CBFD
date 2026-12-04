# Eight-slot effect constructor direct match - 2026-12-04

`func_150E3020` now replaces its typed zero-return placeholder with complete
semantic C. All **122 words / 488 bytes**, frame **0x20**, and **five relocation
bindings** emit directly from C, with no guards, insertions, omissions, shared
header, caller, layout, inventory or profile change. Production is **4,847 /
5,525 (87.73%)**, Game **4,174 / 4,852 (86.03%)**, zero address drift and 678
different. **126 more** matches are required for the active 90% target (4,973).

Owner: `conker/src/game/generated_1104D0.c`. Retail VA **150E3020..150E3208**,
ROM **1104D0..1106B8**. Original assembly remains in `conker/asm/1104D0.s`.
The existing address-valued s32 return interface is preserved, along with its
14 O32 arguments: seven signed words, a binary32 step, a signed context word,
three binary32 sound coordinates, a signed word and a signed-halfword selector.
The latter is loaded from the low halfword of its incoming stack lane.

The routine calls the existing allocator with (39,0,128,1,255,1). The recovered
provider declaration agrees with its original 28-word body: four signed words
and two unsigned bytes. No provider recovery or additional matching credit is
claimed. Allocation failure returns zero. Success initializes the measured
record fields, converts six signed coordinates to binary32, preserves the four
float argument bit patterns, and scans D_800D99D0[8] for its first null entry.
It writes the slot byte and registers the first available slot. When all eight
entries are occupied it still returns the new object with slot zero, without
overwriting a table entry. No invented failure or release behavior is added.

The local 128-byte typed record embeds the existing Generated1104D0Actor as its
first member, keeping table entries as pointers to that actual header object.
Unknown fields retain offset names and opaque reserved bytes. Source comments
describe only the measured initialization and full-table behavior. The first
complete source form matches all 122 words and five bindings; no source sweep
or Claude call was needed.

All **12 neighboring functions** and literal pools remain fixed. Both complete
padders reproduce the original-assembly substitution object exactly, including
padded allocation metadata. Raw .reginfo changes only the CP1 mask from F5FF1
to F5FF7: F2 is explicitly used in the original target; the additional F1 bit
is unused caller-saved allocation bookkeeping. The original target's literal
CP1 mask is 50555 and does not use F1. GPR masks and all other raw allocatable
sections are fixed. This metadata difference is measured and audited, not
excluded from the complete padded/image comparisons.

Actual Make recipes for frozen-before and candidate owners pass in fresh
private directories. The existing shared-header CRLF diagnostics are identical
to before; no shared-header normalization or warning suppression is applied.
The typed placeholder had a **28-byte** symbol extent, not the usual 12 bytes;
the image predictor uses that measured original extent.

The complete Game control-edge census found exactly four direct callers,
all in this owner, and no external interior edge or aligned entry literal.
Fresh execution uses all four complete original wrapper bodies:

| Caller | Words reached | Contract checked |
| --- | ---: | --- |
| func_150E3208 | 50/50 | Distance-derived binary32 step and one-based slot |
| func_150E32D0 | 28/28 | Zero target coordinates, forwarded context and step |
| func_150E3340 | 35/35 | Pointer-backed integer/float vectors and signed selector |
| func_150E3414 | 64/64 | Positional audio arguments, handle and late slot reload |

These wrappers ran **288 cases / 1,152 executions** across original, raw C and
both padded targets. All 14 projected argument lanes, signed sentinels, failure,
full-table behavior, float forwarding, audio handle stores and original return
or void contracts agree. The audio service can change the slot after creation;
the original wrapper's subsequent unsigned byte reload and return 256 are
retained. Distance, audio and allocation providers are bounded contract stubs.

Target guest qualification covers **1,152 independent-reference cases** plus
**24 backed guest stack aliases**, **4,704 executions** total. Full RAM,
registers, HI/LO, calls and literal access traces agree. **228 fault-prefix
quadruples** agree. All eight slot positions, occupancy patterns, allocation
failure and provider mutations of the table and coefficient are covered.
All **118 reachable retail words** were reached. Four orphan compiler copies
at 150E3184/31A4/31C4/31E4 have no CFG predecessor: each follows an unconditional
return branch and its delay slot, and no direct branch targets them. Their
complete literal words remain included in byte matching and image audits.

Native32 tests use separate target/driver translation units, typed and backed
header/effect/table objects, direct and volatile callback calls, all 14 argument
lanes and signed selector, complete 128-byte record comparisons, all table
entries and canaries. **2,304 calls/profile**, O0/O2/O3/two-TU LTO (**9,216
calls**), pass with UBSan trapping. All **eight compiled semantic controls** are
rejected: wrong allocation kind, seven-slot limit, wrong slot index, changed
full-table fallback, unsigned coordinate conversion, changed selector, reserved
tail overwrite and a coefficient snapshotted before the provider call.
Float payloads include signed zero, subnormals, infinities and quiet NaN bits.
The native suite excludes guest-only stack aliases. Hardware FCSR, timing,
complete allocator behavior and gameplay acceptance are not claimed.

Independent original substitution and literal full-image prediction agree
with production across the entire ELF, with **zero exclusions**. Only **347
bytes** change: 345 target code bytes and two bytes of its 28->488 symbol extent.
There are no symbol/name permutations. All **5,948 other named functions**,
all **712 production objects** except this owner, and **189,088 protected data
bytes across 720 owners** remain fixed. Six full-image corruptions are rejected.
The guard ledger and conversion rows are unchanged. The established pinned-
dependency Make recipe is dry-run checked, then emits exactly **one target
compiler invocation** with the existing O2/g3 profile.

The public focused suite was freshly replayed in independent primary and
private-overlay tools namespaces before installation, after installation and
at the committed checkpoint. The dirty real tools sibling remains unchanged.
Fresh standalone `make tools-check` passed. Reused private actual-Make/image
receipts are separately fingerprinted; they are not called fresh per-root tests.

Run `python3 -B -m unittest tools.tests.test_game_eight_slot_effect_150e3020 -v`
with CBFD_EIGHT_SLOT_OUT pointing to a fresh child of the ignored task folder.
The suite requires its local audited frozen-before bank and prepared retail
input. Source/tool/record hashes are in the tools manifest and private receipts.
Graphify is refreshed by scoped owner/tool AST reconciliation with every old ID
retained; this is not a full-corpus re-extraction. Function detail stays here
and in working indexes; root README changes only two aggregate status rows.
No remote push, host edit/build/launch or frozen Release change.

Private evidence: `conker/build/game-eight-slot-effect-constructor-150e3020-n224-private`.
Continue the remaining ordinary Game inventory, preserving parked/shared-frame
leads and all frozen banks. The 90% goal remains active.
