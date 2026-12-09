# Owner-ray constructor C match - 2026-12-08

`func_150EFEC8` is recovered in `conker/src/game/generated_11C2B0.c` as
`u8 *func_150EFEC8(u8 *owner, u8 selector, u8 component10, u8 component11,
u8 component12, s32 value, u8 channel, s32 context)`.
The complete **137-word / 548-byte** slot at VA `150EFEC8..150F00EC`, ROM
`11D378..11D59C`, is byte-exact. Semantic C emits **137 words** with the
original **248-byte frame** and **73 direct words**. **64** expected-word
and relocation guards normalize only stack homes and equal-value store
order. There are no inserted or omitted instructions, invented operations,
dummy padding, shared-header changes or compiler-profile changes.

The actual production recount is **4,917 / 5,527 (88.96%)**, Game
**4,244 / 4,854 (87.43%)**, Init **492 / 492**, Debugger **181 / 181**.
There is **zero address drift**, with **610** still different. The current
90% threshold is **4,975**, requiring **58 more** matches. Conversion rows
and the denominator stay fixed. The goal and final **27 absolute-C symbols /
progress-span inventory audit** remain open.

## Behavior and actual objects

The constructor snapshots the owner pointer, identity byte at `owner+0x3B`,
selector byte and signed value before calling the mutable preset selector
through `D_8008FD00`. It fills the descriptor with that preset, duration
300, flags `0x2203` and `0xCD2002`, the three incoming component bytes,
alpha 255, sizes 100.0f and the recovered remaining fields. Component
names retain their byte offsets because RGB meaning is not yet proved.

The payload carries paired 160.0f and 80.0f values, half/one values,
`D_800A1830` and `D_800A1834`, eight signed -1 fields, zero fields,
fixed bytes and a signed -1 selector. It calls `func_151407D0` with type
30 and the full channel/context interface. Allocation failure returns
null. Success copies the saved 12-byte owner link to `created+0x170`
and returns the complete created pointer.

Actual SDK32 objects are **108-byte payload**, **88-byte descriptor** and
**12-byte owner link**. A provisional 76-byte descriptor was rejected:
the complete original **114-word `func_1513D2F0`** copies **0x58** bytes
at its successful allocation boundary. The selected declaration includes
the 12 reserved descriptor bytes. The owner snapshot occupies the unused
last 12 bytes of the payload object, preserving its lifetime through the
factory and final copy while retaining the natural 248-byte frame. Both
copy sources are full actual C objects; neither relies on a C overread.

The preceding payload prefix has 90 initialized bytes. Descriptor padding
at 6/7 and 0x4C..0x57, payload padding at 0x5A..0x5F, and owner-link padding
at 6/7 remain unspecified. Tests explicitly couple these bytes in guest
states or mask their indeterminate native representations. The source tail
is compared only after its final owner-link overwrite. No portable values
for indeterminate padding or raw precise-fault equivalence are claimed.

## Interface and closed normalization

The complete original **259-word `func_150EEF80`** supplies all eight
arguments at its call at `150EF330`. Its continuation stores the full
root result at `primary+0x138`. Root null allocation, owner null, selector
limits, primary allocation failure and optional child/auxiliary failures
are covered. That caller's unfinished C body is unchanged and uncredited.
There is one direct root JAL site, no unclassified JAL hit and no aligned
root-pointer literal.

All **137** instructions are related under eight symbol layouts, including
independent HI/LO carries. Every changed word retains its opcode, SP base
and value register. The 64 changes relocate the descriptor, payload and
owner-link homes, exchange stores of equal constants and move the return
spill only after the factory has consumed the source. The retail spill at
SP+0xF4 reuses dead source padding. The original frame and call/branch
structure stay fixed. All **209 prior owner guard rows** remain unchanged;
the owner now has **273** rows.

The complete original selector (**13 words**), integer RNG (**18**),
factory (**53**) and copy loop (**11**) execute together in connected
checks. The remaining allocation service is an explicit contract, including
the original 88-byte descriptor copy. Other caller services are similarly
bounded. Numeric observation/retention of private stack addresses and
transitive gameplay/hardware acceptance are outside these contracts.
Original and normalized streams are literally identical and compare full
state at access cuts; the raw C qualification has the padding/fault limits
above.

## Qualification and linked evidence

| Gate | Result |
| --- | --- |
| Complete relation | 137 words, eight symbol layouts, **137 effective single-word controls**, natural frame 248. |
| Guest/reference | **208 cases / 624 executions**, every root word, **528 reference provider calls**. Public RAM, typed calls, initialized packets, saved GP/FP registers and complete result pointers agree. Mutable callback bindings, constants, owner identities, incoming homes, owner/output aliases and allocation failure are covered. |
| Access cuts | **250** original/normalized complete-state pairs at all selected-case access boundaries. |
| SDK32 native | **84 cases per O0/O2/O3 / 252 executions**. Separate typed caller/root, LTO, strict aliasing and trapping UBSan. Six compiled controls reject source-size, signed-selector, duration, output-offset, pointer-truncation and identity-lifetime defects. Actual sizes/offsets and every defined public byte are checked. Stack-owner/incoming-home mutations are guest-only. |
| Complete caller | **52 cases / 156 executions**, all **259 caller words**, 48 root entries, two effective argument/result-store controls. |
| Connected helpers | **48 cases / 144 executions**, all **232 root/helper words**, actual 64-bit seed transitions and selector table; complete factory and copy loops. |
| Guards/rebases | **64 rows / 321 effective controls**, **16 GNU links**, four binding layouts, five relocated symbols. No insertion or omission; prior ledger prefix remains fixed. |
| Full owner | All **43 raw and padded neighbors**, relocations, pools and prior guards remain fixed. Generic and generated routes are byte-identical, including their complete owner containers. |
| Whole image | Actual Make, independent original substitution and complete image prediction agree with **zero exclusions** and zero ELF growth. **1,454 linked inputs / 1,455 recorded objects** including unlinked `21D1B0`; 1,454 other objects and **5,947 other named functions** fixed. Changes are **439 target-code bytes + 89 symbol/string-table bytes**, including nine exact symbol permutations. All **189,088 protected data bytes** and conversion rows remain fixed. |

The unchanged retail recipe is **IDO 5.3 O2/g3/mips2/o32**, **three stages /
one compiler invocation**, generated-owner padding and GNU assembly. No
jump-table binding is needed for this owner. Production repeats actual
Make and a full input/object audit, matches the prediction and recounts the
actual ELF. SHA-256:
`df22f850f1af7c08eb633f879155b286f0a6c2f81be784fbe76a7d3f9aceadf9`.

Eight focused roles are freshly qualified before and after installation
in embedded tools and an owned sibling overlay. An initial packaged test
order ran the interface aggregate before its prerequisite role receipts;
that aggregate is rerun after those fresh roles, with the corrected order
used for both complete post-install suites. The initial failure is retained
and receives no passing-suite claim. 10025 unchanged shared helpers/prior fixtures are freshly fingerprinted. Both shared smoke checks pass; prior
shared suites are reused only with fresh helper/fixture fingerprints.
The real dirty tools sibling is preserved. `64CBFDOGL` currently contains
only `.codex` and `recomp_scene`, without a Git/source checkout at that path;
no separate host adoption or Release build is performed.

## Custody and continuation

The preceding cleanup removed **3,940** terminal old build products after
independent archive/file-bank verification, and shared immutable backing
for **631** complete old image paths while preserving every path and byte.
Those passes released **1,051,591,560 stored bytes**, in addition to the
earlier 1,217,189,588-byte compression pass. Baselines, recovery banks,
private inputs, active candidates and saves remain retained. Old shared
image files must be independently copied before intentional modification.
Free disk space is a changing point-in-time value.

Scoped Graphify reconciliation retains all **98,361 prior IDs** and the
43 owner-neighbor annotations/qualifications. It is not full-corpus
extraction. The tools commit precedes the consumer source/docs/pin commit;
no push. Qualification receipts, original windows, selected source and
frozen input fingerprints are independently banked in the private build
root. Keep the quaternion candidate `func_15049CB8` from Note 2946 parked
and uncredited. The next observed ordinary Game lead is **`func_1507FFD8`**
in `generated_AC030.c`; it remains a placeholder with no candidate credit.
The final symbol/span inventory audit remains open.

Fresh replay with a new owned output child:

```sh
CBFD_OWNER_RAY_150EFEC8_OUT="$PWD/conker/build/game-next-function-150efec8-n305-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_owner_ray_150efec8_match -v
```
