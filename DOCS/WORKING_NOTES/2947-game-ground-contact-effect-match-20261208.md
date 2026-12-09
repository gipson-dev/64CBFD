# Ground-contact effect C match - 2026-12-08

`func_15192358` is recovered in `conker/src/game/generated_1BF090.c` as
`s32 func_15192358(GroundContactEffect1BF090 *effect, s32 context)`.
Its complete **137-word / 548-byte** slot at VA `15192358..1519257C`,
ROM `1BF808..1BFA2C`, is byte-exact. Semantic C emits **137 words**,
with **110 direct bound words**. Twenty-eight expected-word/relocation
guards normalize a closed **152-to-144-byte** frame allocation and two
independent load groups. No inserted or omitted instructions, dummy padding,
invented operations, shared header changes or compiler-profile changes.

The actual production recount is **4,916 / 5,527 (88.95%)**, Game
**4,243 / 4,854 (87.41%)**, Init **492 / 492**, Debugger **181 / 181**.
There is **zero address drift** and **611** remain different. The current
90% threshold is **4,975**, requiring **59 more** matches. All conversion
rows and the denominator are unchanged. The wider goal and final
**27 absolute-C symbols / progress-span inventory audit** remain open.

## Recovered behavior and types

The routine returns full-word one while the effect's Y coordinate is at or
above its recorded ground height, including an unordered NaN comparison.
Below ground it returns full-word zero after publishing a burst and trail:

1. Snapshot position as X, ground height plus 2.0f, Z. Submit the preset,
   scaled motion value, mode byte, motion record's input address, position,
   duration 100, fixed flags, channel byte and context byte to `func_151D9B8C`.
2. Obtain three single-precision samples from `func_150ADA68`, form the
   original two angles and radius with the eight captured constant words,
   and write a three-float velocity through `func_151436B4`.
3. Obtain a fourth float and two words from `func_150ADA20`. Unsigned
   remainders produce duration `% 21 + 35` and selector `% 7 + 5`.
   Submit the two vectors, scale, signed-half duration, mode, time, selector,
   flags, preset, fixed values, channel and context through `func_151DA6F8`.

The recovered motion record is 0x28 bytes: scale at zero, ground height at
0x10, burst input at 0x14 and preset at 0x26. Its containing effect is 0xD0
bytes: context byte at 1, channel at 0xC, mode at 0x2B, three-float position
at 0x40 and motion at 0xA8. Actual SDK32 widths, offsets and vector sizes
are checked. The incoming second GP word is only saved to its home; the
routine does not consume its value.

The complete **18-word `func_1519257C`** first calls the existing
20-word `func_15192308`, branches on its **full-width** result and narrows
the final result to a byte. The caller's effect parameter is now a byte
pointer with an explicit cast at the recovered root call. All 18 emitted
caller words remain unchanged. A `0x100` first result must still call the root.

The sole aligned root-pointer literal is at ROM **0x22E258**, VA
`80089798`: index **14** of `D_80089760`. The original **16-word** window
at `15130A10..15130A50` in `func_151303EC` loads that table entry, supplies
the effect and a pointer to its local context area, calls indirectly, and
uses the full zero/nonzero result to select expiration. That bounded window
is executed; complete execution of the large dispatcher is not claimed.

## Closed normalization and provider boundary

Every SP-based operand is classified by ten disjoint stack roles. Outgoing
arguments and physical saved-register roles stay fixed; local sample words,
position, velocity, keep byte and unused incoming home have explicit mappings.
The two 12-byte vectors keep their order and separation. The keep byte stays
at incoming SP minus one and the unused argument home at incoming SP plus four.

Five-word windows at indices 52..56 and 84..88 reorder only independent
constant/sample loads and moves. AT is overwritten immediately after each
window. The complete 137-word relation passes twelve symbol layouts,
including independent HI/LO carry changes, and rejects 137 single-word
mutations. There are 27 differing bound words; the additional guard at
index 52 changes its HI relocation binding despite an identical numeric word.

Private raw-C stack pointers are related by their position/velocity roles.
The original burst consumes coordinates by value; the root passes zero for
its optional triangle branch. The trail copies both vectors into its own
request/descriptor, and the direction helper writes exactly three floats.
These are explicit provider record contracts. Numeric observation or
retention of the caller's private stack addresses is outside those contracts.
Raw C precise-fault or FP-exception equivalence is not claimed. Original
and normalized retail streams do have identical complete state/access cuts.

Full original provider bodies are captured and checked against the frozen
ELF: integer RNG **18 words**, float RNG **25**, direction **34**, burst
**201** and trail **144**. The retained RNG layout has `func_150ADA20`
inside the larger `func_150AD9A0` layout span; its actual separate entry is
qualified without changing that layout. Connected tests execute all 77
RNG/direction words. Trigonometric, burst and trail services remain bounded
contracts; transitive gameplay/hardware acceptance and provider conversions
receive no credit.

## Qualification and actual build

| Gate | Result |
| --- | --- |
| Guest/reference | **221 cases / 663 executions**, all **137 root words**, 1,728 reference provider calls. Public bytes, typed arguments and vector snapshots agree across original/raw/normalized streams. NaN/equality gates, unsigned RNG edges, byte fields, mutable constants/effects and a caller-home effect alias are covered. |
| Access cuts | **144** original/normalized pairs compare complete memory, registers, FPRs, events, trace and control state at every selected-case memory-access boundary. |
| SDK32 native | **103 cases per O0/O2/O3 / 309 executions**, actual SDK record layout, separate typed caller/root, LTO, strict aliasing and trapping UBSan. Six compiled controls reject gate, duration modulus, selector, position height, mode-field and full-result defects. Output comparison is streamed. Caller-home alias/mutation are guest-only. |
| Direct caller | **132 cases / 396 executions**, all **18 caller words**, full-width first-result boundaries including 0x100, plus 22 cases connecting its complete **20-word** preceding helper under the explicit update contract. |
| Registered caller | **66 cases** execute the actual **16-word** dispatch window for index 14, disabled dispatch and index -1; original and normalized complete boundary state agree. |
| Connected helpers | **48 cases / 144 executions**, all **77** RNG/direction words, 64-bit seed inputs and six checked seed transitions. Trig services are explicit contracts. |
| Guards/rebases | **28** rows; **141** effective guard/source/duplicate controls; **16 GNU links** across four layouts and thirteen relocated symbols. Prior ledger prefix is unchanged. |
| Whole image | **1,454 linked inputs / 1,455 recorded objects**, including unlinked `21D1B0`. All 1,454 other objects and **5,947 other named functions** stay fixed. Actual candidate, independent original substitution and complete image prediction agree with **zero exclusions** and zero ELF growth. Only **424 target-code bytes + 173 symbol/string-table bytes** change, including ten exact symbol permutations. All **189,088 protected data bytes** and conversion rows stay fixed. |

The unchanged retail **IDO 5.3 O2/g3/mips2/o32** recipe has **three stages /
one compiler invocation**, the generated-owner padder and its established
`--rodata-symbol jtbl_800A811C` binding, followed by GNU assembly. The
generic and generated padding routes have different object-container bytes;
their complete root payloads/relocations, seven neighbors and pools agree.
The **actual generated Make object** is byte-identical to an independent
original-target substitution through that same route. No route difference
is ignored in the linked-image prediction. Early fixtures that omitted the
jump-table binding or required the generic object container are rejected.

Production repeats actual Make, audits all frozen inputs, recounts the
actual ELF and matches the independent prediction. SHA-256:
`db692e3af350b81fa8c2764cbcb6f6cc0f221204242365a9f2610094d6eeb6a2`.
Eight packaged tests run freshly before and after installation in both
embedded tools and an owned sibling overlay. Both shared smoke checks pass;
10,013 unchanged shared helpers/prior fixtures are freshly fingerprinted.
Prior broad suites are explicitly reused, not represented as fresh runs.
The real dirty sibling and host Release remain untouched.

## Parked quaternion lead and storage

The private `func_15049CB8` recovery from Note 2946 remains uncredited.
Two qualified UOPT diagnostic modes reproduce its ordinary full-owner
functions, words, relocations and pools. The trace maps the output pointer
to internal color 5 / actual A2; an ABI-correct same-address square-root
alias leaves the emitted words unchanged. This rules out the name-only
square-root hypothesis. Upstream coloring costs remain a hypothesis:
the diagnostic printer is suppressed and numeric live costs were not measured.
An independent supplement archive banks 35 diagnostic entries; no blind
source-permutation batch or second Claude review is performed.

The preceding old-build compression reduced stored artifact size by
1,217,189,588 bytes with all hashes preserved. This qualification compresses
its owned validation copies without changing bytes. A fresh survey of
511 old direct build roots finds no additional eligible uncompressed large
ELF/map/bin/CSV products. All cleanup receipts, manifests and independently
checked recovery evidence stay private. Disk free space remains a point-in-time
reading and can change with other allocations.

The ordinary `graphify update .` attempt exits 1 and preserves the existing
graph: its current scan proposes 30,912 nodes against the existing 98,267.
The refusal and unchanged graph SHA are banked; no force/purge or skill
installation is used. The scoped AST reconciliation preserves all **98,267 previous graph IDs**
and seven neighbor qualifications, including the caller's interface-only
source change. This is not full-corpus extraction. Tools commit precedes
the consumer source/docs/pin commit; no push. The next observed 137-word
Game lead is **`func_150EFEC8`**; it has no candidate or matching credit yet.
Keep the parked quaternion and final symbol/span audit visible.

Fresh replay, with a new owned output child:

```sh
CBFD_GROUND_CONTACT_15192358_OUT="$PWD/conker/build/game-next-function-15192358-n304-private/fresh-replay" \
python3 -B -m unittest tools.tests.test_game_ground_contact_15192358_match -v
```

## Storage and publication closeout

The later old-build pass removes **3,940 terminal generated outputs**
from N299..N302 only after independently re-reading their archive/file-bank
copies and matching each size and SHA-256. It also replaces **631 exact
duplicate completed ELF/map products** with shared immutable storage while
preserving every named path and byte. These two passes release
**1,051,591,560 stored bytes (about 1.05 GB)**. This is separate from the earlier
1,217,189,588-byte compression reduction. Free-space readings vary with
other allocations and graph publication; they are not the storage-reduction
metric. Completed image paths now share backing: make an independent copy
before an intentional edit of such an old image.

The finished N304 sibling validation overlay's **10,198 file entries** are
also retired only after fresh per-file retained-copy proof. All source,
canonical selected inputs, frozen baseline bytes, recovery banks, real
sibling dirty work and host Release are preserved. The old replay outputs
are reproducible in a fresh child; their independently verified banks remain
available for byte-level restoration. Exact plans, journals and hashes are
in the private N304 `retired-*-v35/v41/v46` and `deduplicated-*-v48/v49`
receipts. The bounded old-product LZX survey finds no further reduction.

Graph publication initially runs out of temporary space while preserving
the current graph and complete compressed stage. After cleanup, publication
succeeds with semantically identical compact JSON: **98,361 nodes /
306,712 links**, all **98,267 old IDs** and all seven neighbor
qualifications retained. Both actual post-commit graph worker IDs are
observed terminal before publication. This is scoped AST retention, not a
full-corpus extraction. The current graph SHA-256 is
`cefe822b44fd7a02fdfdf5335877223ae22c07b23ef10eb0708ea5624f62816c`. The documentation closeout adds no matching credit;
the accepted total remains **4,916 / 5,527 (88.95%)**, **59 more to 90%**.
