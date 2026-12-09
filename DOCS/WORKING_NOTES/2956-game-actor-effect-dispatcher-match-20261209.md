# Attached actor effect dispatcher C match - 2026-12-09

`func_151C9BA0` in [`generated_1F4650.c`](../../conker/src/game/generated_1F4650.c)
now matches all **146 body/slot words**, frame **40**, without an alignment
tail. Complete C replaces its three-word zero-return stub. The recovered
interface is **`void (struct108 *owner, s32 command)`**. The routine resets
tagged effects, reads the live attached-actor slot and kind, and submits the
ordered effect suite for the selected command. Address-based function names
remain intact; comments describe the measured behavior.

Fresh production is **4,925 / 5,527 (89.11%)**, Game **4,252 / 4,854 (87.60%)**,
Init **492 / 492**, Debugger **181 / 181**, with zero address drift and **602**
different functions. The current 90% threshold remains **4,975**, leaving
**50 more accepted matches**. The final **27 absolute-C symbols / progress-span
inventory audit**, quaternion hold and inherited-SP-4 deferral remain open.
Only this dispatcher receives new matching credit.

## Live lookup and command protocol

The first call is the existing `func_151C9ED4(owner)`. Its actual 25-word body
passes one private owner word through four ordered tag-0x21 callbacks, then
clears `D_8008CD00`. The dispatcher reads `owner->unk3D0->unk65` after that
reset returns. A nonzero slot selects **`D_800CC2D0[slot - 1].id`**. SDK32
assertions qualify the owner pointer at +0x3D0, slot byte at +0x65, kind byte
at +4, and the actor record's **812-byte** stride. Kinds **0x23** and **0x8A**
override the command with **27**.

The retail table has **51 entries**, commands **9 through 59**:

| Commands | Ordered operation after reset |
| --- | --- |
| 35 | `151C9F38(owner,1,1,-1,255)`; `151CA6A0(owner,0)` |
| 31, 41 | `151C9F38(owner,2,1,-1,255)`; `151CAD28(owner,0)` |
| 12, 22 | `151CAD28(owner,0)`; `151CCE94(owner)` |
| 27, category 0x27 | `151C9DE8(owner,1,-1,255,1)` |
| 27, other category, mode zero | `151CC524(owner,255,0,0,1,255)`; `151CC840` with the same arguments; then `151C9F38(owner,3,1,-1,255)` and `151CB5FC(owner,1,1,-1,255)` |
| 27, other category, mode nonzero | `151CCD1C(owner,255,0,0)`; then the same final `151C9F38` / `151CB5FC` pair |
| 36 | `151C9F38(owner,0,1,-1,255)`; `151CA6A0(owner,0)` |
| 18, 24, 56, 59 | No further operation |
| Other commands, including outside 9..59 | `151CAB78(owner,0)` |

Category is the live word `D_800BE9F0`; mode is `D_80082FA0`. The source keeps
the lower endpoint `case 9` with the default operation and allows table holes
to use `default`. Spelling every default entry as a separate case emitted
137 words/frame32. The selected form emits all146 words/frame40 directly,
including retail's saved-owner lifetime and branch-delay work. No dummy local,
padding instruction, physical-register binding or profile change is used.

## Binding relation and unchanged owner

Raw C already matches all **146 bound instruction words**. Four checked rows
normalize relocation encoding only:

- Two rows bind the compiler's compact `.rodata` table to **`jtbl_800AADBC`**.
  All51 function-relative targets are checked against the frozen retail table.
  The compact table's extra four alignment bytes are zero; the existing text
  padders discard that compact pool and preserve the original persistent data.
- Two rows express the SDK pool lookup using retail's equivalent biased base:
  **`D_800CBFA8 = D_800CC2D0 + 4 - 812`**. The source indexes the real typed
  array. The original HI/LO encoding is restored after checking both expected
  words and named bindings.

There are **zero scheduling/register guards, insertions or omissions**.
Both complete owner padders produce the same object as an independent original
assembly substitution. All **45 neighboring functions**, **143 prior owner
guards** and persistent pools remain unchanged. The four-row suffix appends
to the exact prior ledger prefix.

The first private reference-assembly attempt exposed a PC16 relocation from a
global jump label, unsupported by the numeric diagnostic binder. The corrected
reference keeps function-internal labels local when assembling the isolated
body; both owner padders still emit the original public labels. Every bound
word is checked against the frozen ROM. A separate private adapter initially
expected three recipe stages; the already successful baseline compile was
qualified with the actual **five-stage** recipe. Neither correction changes
the compiler, production flags, source behavior or retail input.

## Focused evidence

- **Guest:** 1,704 cases / **5,112 executions** across original, raw and final
  streams. All146 root words and all25 words of the actual reset execute.
  Complete registers, memory, calls and access traces agree. Tests exercise
  every command entry, signed command extremes, both special kinds, slot-zero
  bypass, post-reset pointer/kind/category/mode changes, callback clobbers and
  the reset helper's private owner-word mutation. The 744 large-slot or
  incoming-home cases are explicitly guest-only.
- **Native:** **960 valid cases per O0/O2/O3 profile**, **2,880 executions**.
  Separate SDK32 units compile the exact dispatcher and actual reset body
  (only the reset definition name changes for its observation wrapper), with
  strict aliasing, LTO and trap UBSan. Pool slots stay inside the actual26
  records. Other provider services are bounded callbacks; no expired private
  pointer or unspecified padding is observed.
- **Controls:** nine ordinary C changes are compiled and rejected by semantic
  checks: early slot capture, signed kind, missing kind0x8A, lost no-op18,
  reordered command35 calls, selector254, reversed mode gate, omitted reset
  and wrong override command. None is counted solely for a word-shape failure
  or sanitizer signal.
- **Objects:** 24 expected-word / binding / missing-row controls through both
  padders; **20 GNU links**, four independent layouts, 17 named symbols and
  signed HI/LO carry seams. The real pool-alias relation is preserved under
  rebasing. **61 access-cut pairs** compare complete original/final states,
  including current instruction and delay-slot identity. These qualify guest
  instruction behavior, without a portable-C fault-order claim.

All four original direct callers are captured in full and their post-call GP
result liveness is checked fail-closed through their control flow:

| Caller | Complete words | Call address | Post-call words examined |
| --- | ---: | --- | ---: |
| `func_1511FC60` | 318 | `1511FE34` | 11 |
| `func_15120158` | 1,230 | `15120798` | 254 |
| `func_15126378` | 1,130 | `15126660` | 13 |
| `func_15128CB0` | 772 | `15129204` | 4 |

Neither GP result word is read before replacement or the next call. This is
an original interface/liveness proof, not a claim of full parent execution.
The 16 root callsites reach 11 providers. **`func_151CAD28` remains its opaque
zero-return stub**, with the existing unspecified-parameter word ABI retained.
The other providers and all17 retained assembly routines in this owner are
unchanged. No provider receives extra credit or a claim of complete
transitive/gameplay acceptance; new declarations qualify the constant call
domains used by this root.

## Linked image, tools and custody

Isolated actual Make and production each execute the original **five stages**
with one IDO invocation at O2/g3/MIPS2/o32. The candidate image equals both the
independent original-substitution link and a complete image prediction.
Exactly **452 ELF bytes** change: **450 code bytes** and **two symbol-size
bytes**. There are no metadata permutations, section exclusions or image
growth. All **5,947 other named functions**, **1,454 other objects**, **1,455
recorded objects including unlinked21D1B0**, and **189,088 protected bytes /
720 owners** are audited. Production freshly rehashes **13,792** build inputs;
only source, ledger, selected object and ELF change. Conversion rows and the
denominator stay fixed. No shared header, Makefile, profile or provider body
changes.

The public task is **`game_actor_effect_dispatch_151c9ba0_match`**, twelve
canonical-LF files. Eight focused tests pass freshly before and after
installation in embedded tools and an owned second namespace. That namespace
independently copies 2,972 identical real-sibling files and uses 7,322 frozen
read-only fallbacks. The real dirty **`64CBFD Tools`** checkout keeps its HEAD,
status and all358 protected file hashes. Shared32 tests pass in both
namespaces; **10,121** unchanged helpers/fixtures are freshly fingerprinted.
Unchanged prior broad-suite receipts are explicitly reused, not called fresh.
Native read-only hashing avoids repeated slow DrvFs fingerprint walks.

The ordinary Graphify update and scoped AST/node-retention receipts are
recorded alongside the commit checkpoint. The scoped refresh audits all29
current C definitions, preserves the28 C-neighbor annotations and17 assembly
provider references, and retains all99,253 prior IDs. It is not a full-corpus
re-extraction. The expected `64CBFDOGL/.git` is absent; no host or Release
artifact is changed, built or launched. This retail C recovery supplies no
separate host-gameplay acceptance.

Prepared-checkout replay, from the consumer root with a fresh output child:

```sh
CBFD_ACTOR_EFFECT_DISPATCH_151C9BA0_OUT=conker/build/game-next-function-151c9ba0-n314-private/review-replay \
python3 -B -m unittest tools.tests.test_game_actor_effect_dispatch_151c9ba0_match -v
```

Principal receipts in `conker/build/game-next-function-151c9ba0-n314-private`:
`selection-v15.json`, `guest-v16.json`, `native-v18.json`, `controls-v19.json`,
`interfaces-v20.json`, `objects-v21.json`, `images-v22.json`, `production-v28.json`
and all four `*-v26.json` namespace receipts. The private qualification bank
is independently read back before publication: **274 members**, SHA256
`75ea33811d76be76f8916ef04c0ce11fdae01d41f3bf3e1af8de15741dd898c4`.
Frozen baselines, ROM, sources, saves and prior banks remain protected.

| Artifact | SHA256 |
| --- | --- |
| Original146-word body | `03ce41254301c15ab178c845de0d07a82c990aeea115c7fe757708301ed5aaca` |
| Selected source | `1ab9bd80e4bf0700e1f4f3ccb82959293979d83f565212327149e6fa85b66b03` |
| Padded complete owner | `0465a15cdf26eead877fae2164285dd3b6c45c6288120d3ccd5a5ba554802231` |
| Production ELF | `8c600534ca2b3d6ead0addfebea5509ae77be76d9690ac383928c0d7ff00edd4` |

Next: **`func_150BDF0C`**, `generated_EB340`, original **145 words / frame240**.
Its full ROM/assembly slot is captured in `next-lead-v30.json`; the existing
three-word stub is unchanged and uncredited. Recover its timer, ordered random
inputs and effect descriptor in a fresh packet, with full API/provider and
compiler qualification. Keep documented deferrals and the final symbol/span
inventory audit open before declaring the 90% goal complete.
