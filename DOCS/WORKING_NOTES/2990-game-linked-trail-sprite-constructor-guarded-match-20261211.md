# Linked position, trail and sprite constructor guarded match

`func_151BC104` is restored as `void(u8 *owner, u8 priority, s32 context)` in
`conker/src/game/generated_1E73B0.c`. Its complete 620-byte retail slot at
VA `151BC104..151BC370`, ROM `1E95B4..1E9820`, matches all **155 words** with
frame **224 bytes**: **103 words emit directly from C; 52 expected-word guards**
normalize qualified scheduling, floating register roles and three compiler spill
homes. No instructions are inserted or omitted. The root source SHA-256 is
`565990cb853d4ebc2317419d614ff8a84639d64cfcdd861536253460715bd3c5`.

The measured production total is **4,951 / 5,527 (89.58%)**, with Game
**4,278 / 4,854 (88.13%)**, Init **492/492** and Debugger **181/181**.
Address drift is zero; 576 converted functions remain different. **24 more**
matching functions reach the current 90% target. This adoption earns one match.
The typed caller correction earns no additional match.

The source recovers three related submissions. Signed gates `D_80082FA0 < 2`
and `D_8008FD8C < 5` control a position-effect request to `func_15134908`.
A trail request to `func_15147A80` and a child/sprite request to `func_15163414`
are always submitted, with the original priority and context forwarded. Each
allocation result is checked before copying state. Live owner reads, copied
identity bytes, success-side mutations and optional output aliasing preserve the
retail order. Field names describing unknown trail-state roles remain provisional;
the source and tests establish their literal initial values.

Actual structures have sizes 28-byte position request, 8-byte owner identity,
28-byte trail request, **36-byte copied trail state** and **6-byte child header**.
The factory allocates 40 bytes for trail state, but only 36 are copied by retail.
The unused tail was not added to the source structure to force a compiler frame.
Retained request/header/identity bytes are tested without masking them.

All six address-escaped packet objects use their original stack homes: C0, B8,
9C, 74, 6C and 60. Interleaving declarations of three existing scalar coordinate
pointers recovered those homes without adding storage. Compiler-only pointer
spills at 50/54/58 are normalized to 54/58/5C through their three stores and
three reloads. These spill locations are separate from outgoing arguments,
saved registers and all packet objects. The frame, saved-register lifetime,
all six call slots, incoming argument homes and every relocation remain fixed.

`normalization-v33.json` derives a bijection of the affected scheduling region,
checks 47 dependencies, classifies 171 independent instruction-pair reorderings,
and closes the F0/F2 constant-role swap. The first 53 instructions, including the
floating multiplication, remain literal. An independently assembled retail
object verifies the entire derived payload and all 14 relocation bindings.
Both stale raw bytes and stale binding controls fail as intended. The appended
52 CSV guards retain the exact prior manifest prefix and all 352 prior guards
for this owner. No source packet layout or frame normalization is used.

The actual complete parent is `func_1506A83C`, ten instructions. Its corrected
source declares the root API explicitly and casts its 32-bit owner word to the
actual byte pointer. Both actual five-stage recipes pass for its complete
16-function owner, `generated_97AA0`; every raw function, relocation and pool is
fixed, and both whole padded results remain byte-identical. The original
38-word `func_1506AC8C` dispatcher uses this callback in original table slot 5.
The actual translated dispatcher declaration is void and the original dispatch
tail does not consume R2. Original positive table entries are all non-null.

Fresh qualification includes:

- SDK compilation of the selected root and corrected caller: 53 type/layout/API
  pins and 134 incompatible IDO/native compile controls rejected.
- Guest execution: 1,056 cases and 3,168 executions reach all 155 root words;
  all 925 public bytes, full normalized CPU/RAM/private stack, call arguments,
  retained packet bytes and before/after helper transcripts agree. All 318
  complete access-cut sets fire. Raw C public behavior agrees independently.
- Twenty additional literal guest owner aliases into the private frame compare
  retail and normalized complete states. These do not assert valid portable C
  lifetimes. A deliberately wrong spill reload preserves public memory but
  changes the helper transcript and is rejected.
- Complete ten-word parent: 1,056 cases in three forms. Original dispatcher:
  64 cases cover all 37 instructions reachable with its original non-null
  table, plus a separate null-entry diagnostic reaches the remaining word.
  Wrong owner forwarding and wrong registration controls are effective.
- Native 32-bit O0/O2/O3: 1,024 cases per profile, half direct and half through
  the actual corrected C callback. Strict aliasing, UBSan, float-cast trapping
  and fatal LTO type checks remain enabled where applicable. Nine broken root
  variants and two broken callback variants are rejected. Only pointer-token
  and byte-order serialization is canonicalized; retained bytes are unmasked.
- Both complete-owner padders preserve all 57 functions, with the other 56
  raw functions/relocations/pools fixed. Sixteen independent GNU links cover
  all eight referenced symbols, including positive and negative signed-low
  carry boundaries. All 104 stale expected-word, two binding and three
  replacement/placeholder controls fail as intended.

The actual private Make executes both changed owners through all ten stages.
Independent retail-object substitution, actual linking and complete image
prediction agree. All **1,455 objects** are audited, with the other 1,454 whole
objects and 5,947 other named functions fixed. All **189,088 protected bytes**
across 720 owners remain fixed. The complete ELF changes by exactly **480 bytes**:
478 target-code bytes and two symbol-size bytes. There is no ELF growth,
permutation allowance or image exclusion. Five image corruption controls fail.
The expected ELF SHA-256 is
`6046b7332e010049f248039d4a05923072a06ade23d61d02d357c964201080b3`.

Both seven-role focused suites run before and after installation in the embedded
tools namespace and an independent overlay of the sibling namespace. The real
sibling's 358 dirty states are preserved. Shared checks pass in both namespaces;
10,464 unchanged helpers and prior fixtures are freshly fingerprinted. Prior
broad suites are explicitly reused under those hashes, not described as fresh.
The normal production dependency plan runs all 704 IDO invocations without
force-old overrides, verifies the same complete image, and recounts the actual
ELF. A subsequent ready Make needs zero additional IDO invocations.

Baseline consumer `5451b41f9733add5b5f8cfe358f41440580ecc13` and tools
`51d01d083949b0a4eb0ea81b78052c1ff1dddebd` are frozen under
`conker/build/game-next-function-151bc104-n346-private/baseline`.
The focused public tool prefix is `game_linked_trail_sprite_151bc104_match`.
A deduplicated private ZIP is independently read back before source installation;
original inputs, stopped probes and previous evidence banks are retained.
Coherent local commits record tools first and then the consumer pin/source/docs;
no push is performed. Root README changes only its two aggregate rows.

One bounded Claude review addressed the unresolved packet-home fit. The tool-free
Pro session had `tools=[]`, `mcp_servers=[]` and zero tool calls. Its proposed
hoisting screen regressed to 80 direct words; the alternate early-use screen
retained 94. Both were rejected. Codex's independent declaration-order resolution
reached 103 direct words and restored all six real packet homes. The captured
ECOFF names were diagnostic, not proof of optimized variable homes. No second
review or compiler modification was needed. Packet and response hashes and the
complete accept/reject disposition remain in `review-v20-disposition-v24.json`.

Stopped diagnostic and packaging fixtures are retained. The early lookahead-v3
used a SHA-224 metadata label after an overly broad numeric substitution;
authoritative lookahead-v4 recomputes SHA-256 from actual inputs. Source words
and binary inputs were unchanged. Package-v46 corrects stale runtime helper and
ASM path references before sealing its 14 files. Immutable caller-table caching
only avoids repeated reads; the full caller suite reruns against the same bytes.

The legacy `64CBFDOGL` path is inspected read-only for applicability. Its selected
scene generation is separate from this decomp source; active host-build provenance
is not established. No automatic host patch, host regeneration, Release build,
launch or save modification is claimed. Bounded helper observers do not establish
deep provider behavior, hardware FCSR or visible gameplay acceptance.

Graphify's ordinary AST-only update is attempted after installation. If it fails
closed, the scoped reconciliation updates both current C owners and thirteen
Python AST files, retains every prior node ID and all 33 N327 annotations, and
marks only this root as one new match. The graph is not a full-corpus extraction.
N330/N332/N339/N344 stay private and uncredited. The final 27 assembly inventory
remains closed; continue ordinary Game matching toward the active 90% goal.
