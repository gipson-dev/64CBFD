# Game number-popup provider match - 2026-12-04

`func_151BF340` now has a complete semantic `void(u8 selector, s32 owner)`
implementation in `conker/src/game/generated_1E73B0.c`. The former five-word
typed zero-return placeholder is replaced by all **311 original words** at
`151BF340..151BF81C` (prepared ROM `1EC7F0..1ECCCC`), with the original
**376-byte frame**. Production qualification advances the exact-C total from
4,851 to **4,852 / 5,525 (87.82%)**, and Game to **4,179 / 4,852 (86.13%)**.
Init and Debugger stay complete. There is zero address drift, 673 remaining
different functions, and **121 more** matches are required to reach 90%.
The wider goal remains active.

## Recovered behavior and interface

The routine broadcasts event `0x57`, reads signed status field 3 for slot 0,
decrements a nonzero value with 32-bit wrap, clamps values at least 100 to 99,
and separates the decimal digits. It initializes a 24-byte popup state,
creates a parent resource, then constructs an 88-byte model descriptor and
one or two 88-byte digit descriptors. Allocation failure is preserved for
the parent, model and each glyph. The 40-byte digit-table snapshot survives
both digit callbacks. The model receives the original 20-byte transform;
the scale is read before the three vector words. The viewport byte is
reloaded after model creation. Descriptor contents and parent state remain
live across callbacks exactly where the original uses them.

The original ROM census found two direct incoming calls and no external
interior edge or aligned entry literal across 518,220 Game instructions.
Both callers ignore the physical result, and the original has no defined
result assignment on all paths. The recovered return type is `void`, while
the selector is narrowed to its low byte and the owner remains 32 bits.
The same owner's earlier popup caller prototype is updated accordingly.
Two early declarations and one explicit event-pointer-to-word cast remove
conflicting implicit declarations without changing any neighbor payload.
No shared header, Make profile, conversion inventory or original assembly
changes are required. The ABI-only stubs `func_151BEEE0` and `func_151BF0C8`
remain unmatched and receive no credit.

## C generation, guards and complete owner

The actual retail O2/g3, MIPS2/o32 owner recipe emits 311 words directly;
**228 words are identical at the same indices** before normalization.
The other **83 words** are relocation-aware, expected-word guarded changes
for closed register allocation and independent scheduling. An independently
checked 311-index permutation uses every real source operation exactly once.
Thirty-six words need register-field changes after that permutation. Opcodes,
immediates, memory offsets, bindings, fixed registers, branch/call positions
and branch targets are preserved. There are no insertions or omissions.
The raw output is explicitly **not** called byte-exact.

Twenty bounded source screens recovered the original sizes and physical
buffer homes: initial state SP+352, digits SP+336, model SP+244,
transform SP+224, glyph SP+132, and digit table SP+92. No dummy stack
objects or private-frame remapping are used. A screen with the scale read
after the vector was rejected by the public-read-order proof; the source
was corrected before adoption. The external donor body was reference-only:
its disconnected stack variables and inconsistent glyph signature were not
installed or counted as byte-exact evidence.

All **56 other owner payloads** remain fixed, both raw and padded. Pools and
other allocated sections, including register masks, are unchanged. Both
generic and generated padders produce the identical complete object as an
independent original-target substitution, with complete metadata and no
section exclusions. The previous 7,026,718 guard bytes are an exact prefix;
83 rows are appended. Stale expected-word and binding controls reject in
both padders.

## Focused qualification

- Symbolic proof: 512 model, 768 glyph and 256 loop-footer cases; all 256
  viewport bytes, arbitrary initial frame/padding/global words, opaque
  callback descriptor/public-memory havoc, saved roles and FP context.
  Seven semantic mutations fail. Public read order is preserved.
- Guest: 1,158 independent semantic cases plus 12 literal negative-index
  frame cases, **3,510 executions** across original/raw/normalized streams.
  All 307 reachable words execute; two divide traps and the two overflow
  check words are unreachable with divisor 10. The original 49-word parent
  factory, 11-word byte copy and 40-word bzero also run connected.
- Native SDK32: **5,376 executions** over O0/O2/O3/LTO, direct and volatile
  function-pointer calls in a separate translation unit, strict aliasing
  and trapping UBSan. All 789 public bytes are checked except copied
  indeterminate padding, at most 27 bytes. Callback-defined state padding
  is checked. Eight independent semantic controls and a wrong-return-type
  declaration are rejected.
- Callers: full original **119-word** actor hit scan, all 119 words reached,
  240 cases connected to the leaf; original **24-word** status-reset tail,
  36 cases including both branch bypasses, call-delay store and continuation.
  The earlier 402 words of that second caller are not a full-caller claim.
- Literal normalized faults: **580 access-cut pairs** and **492 sparse
  boundary pairs**, with complete registers, FP context, memory and traces.
  Sixteen GNU links check every helper/data binding across carry seams.

The native harness first exposed a simulated allocation overlapping its
stack; the allocation moved to a disjoint region and guest/native checks
were rerun. A deliberately wrong decrement initially trapped through an
invalid index; its control was changed to a defined-domain wrong result.
The cached-table control was strengthened so the first glyph actually
changes the global table. These are retained fixture/control corrections,
not production-source defects.

Negative retail status values can index outside the decimal array. Those
physical frame reads are checked in the guest, with no claim of portable
native C array behavior for that domain. Opaque `sinf` returns are bit
carriers, not trig implementation or hardware FP proof. Raw interrupted
instruction prefixes, unpassed volatile registers, hardware traps/timing
and gameplay acceptance are outside the C ABI claim. The normalized stream
is literal retail and has separate full-state/access-order checks.

## Actual Make and strict production image

Fresh before/selected runs execute all five actual owner Make stages each.
An independent baseline link reproduces the frozen ELF. An independent
original-target link equals the candidate link and the complete predicted
3,254,416-byte ELF. Exactly **1,020 bytes** change: 983 code bytes, two
target-size bytes, and 35 symbol/string-table bytes in three explicitly
predicted permutations of existing absolute symbols. No byte is excluded.
All **5,948 other named functions** keep their body, address and extent.
All **189,088 protected data bytes across 720 owners** remain fixed.
Production uses one pinned compiler invocation and audits all **712**
production objects, conversion rows and frozen inputs before recounting.

Accepted source SHA-256:
`ddf8af6271d86ea6c8c5f0d33a42197f8635b8a696e063defac85c1370dc7d5b`.
Padded owner:
`d35ef58851277b95cebf5adb34c6d0b8b440f3750660d07e77400cbce984cb84`.
Production ELF:
`4dec4f3e0f203d0c44efb333c6b5f31da60bd1815fc25ee1d6fc155e88805fc1`.

The focused six-test suite is replayed before installation, after
installation and from the committed files in the primary tools checkout
and an isolated second tools namespace. Shared project tool checks pass.
Unchanged neighbor suites retain their fingerprinted prior receipts and
are not described as freshly rerun. The actual dirty `64CBFD Tools`
checkout, parked candidates and all previous banks remain untouched.

## Custody, Graphify and continuation

Tools are committed before the consumer and its tools pin. Actual detached
Graphify producer PIDs are observed to terminal before scoped publication.
The graph retains every prior ID, all 45 current C definitions and 12 ASM
references; 42 unchanged C-neighbor annotations are preserved. This is
scoped AST reconciliation, not a full-corpus re-extraction. One detailed
note and five short indexes record the work; root README changes only its
two aggregate status rows. No remote push, host edit, host build or host
launch is part of this checkpoint.

Evidence bank: `conker/build/game-number-popup-151bf340-n229-private/`.
Public replay entry: `tools/tests/test_game_number_popup_151bf340.py`;
requires the pinned local frozen bank and prepared private inputs.
Continue with the ordinary Game backlog, first auditing the popup updater
`func_151BF81C`. Keep `func_15008BF0`, `func_150C9BDC`, `func_1501FC8C`
and the nonstandard handwritten `func_15018500` parked until their open
qualification issues are resolved. The next target has no conversion
credit until its complete gates pass.
