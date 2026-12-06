# Activity-controlled tile origins and linked effects - 2026-12-05

`func_150DF920` in `generated_10CD70.c` replaces the zero-return placeholder
with the original view-zero update. Its full 172-word / 688-byte slot at
`0x150DF920..0x150DFBD0` now matches the retail ROM. The original uses a
112-byte frame; semantic C emits 172 words with a 72-byte frame. Fifty-one
expected-word guards transport the proved private cells, temporary registers
and independent address-initialization schedule. There are no insertions,
omissions, profile changes or handwritten reclassification.

Production is **4,871 / 5,525 (88.16%) total**, **4,198 / 4,852 (86.52%) Game**,
Init 492/492 and Debugger 181/181. Address drift is zero; 654 functions still
differ. **102 further accepted matches are needed for 4,973/5,525 and 90%.**

## Recovered behavior and ABI

- The actual callback type is `void(s32 view)`. Nonzero views return without
  running helpers. Return values are ignored by the original caller.
- View zero first calls the animation timer with `(5, 4)`, then looks up actor
  selectors 6 and 7. Effect slots 3 and 4 are disabled when their actor is
  missing. Present actors enable their slot before reading coordinates and
  submit truncated, signed-short X, Y+200 and Z positions.
- The command-list base is read once after those actor updates. The original
  `s32 D_800B0E00[2]` declaration is retained, with an explicit SDK32 pointer
  conversion; the unchanged caller uses the same two-word binding.
- Three activity slots update `D_800D9950[0..2]`. The fade addition narrows to
  a byte before the upper clamp to 96. Inactive slots clear their byte.
- Signed SDK DMA command bytes find FD image commands with segment addresses
  2, 3 and 4, stop at DF, then find the following F2 tile-origin command.
  Active slots add `(fade / 16) * frameDelta` to its lower twelve bits;
  inactive slots use `(2, 2)`. Only command word zero is replaced. The frame
  delta remains a live read rather than a cached value.

The actor lookup's actual definition takes `u8` and returns `u8 *`. Local
declarations follow that ABI and the recovered `struct127` coordinate fields;
this task does not broaden the shared-header cleanup.

## Qualification

The independent symbolic relation covers 62 terminal segments over eight
inductive loop cutpoints and two stack phases. Public reads, writes, helper
effects and complete ordered FP result/status terms agree. It maps outgoing
homes, saved registers and the two live private pointer cells, rather than
claiming identical physical stack images. Raw pointer cells at SP+60 and
SP+64 map to retail SP+56 and SP+72. All 170 reachable instructions are
covered; retail words 142 and 143 are the signed-division correction path
which is unreachable from the preceding unsigned-byte load. Their complete
bytes and register transport are separately checked. Nine semantic negative
controls are effective.

Fresh guest qualification runs 305 cases / 915 executions over original,
raw and normalized code. It covers missing actors, all three activity slots,
byte wrapping and clamp boundaries, delayed/missing commands, live helper
mutations and all four rounding modes. Original and normalized code also
agree on every literal register, FP state, memory access and private byte.

The whole aligned ROM contains one callback literal: `D_8008CD04[7]` at
`0x8008CD20`; no direct J/JAL words target this function. The complete original
43-word `func_151749F8` caller passes 192 cases / 576 executions. Its JALR at
`0x15174A50` forwards the parent's incoming A1 as the child's sole A0 and
returns to `0x15174A58`. Selector-zero skips, both post-update gates, live
list/delta changes, phase wrapping, ABI preservation and poisoned ignored
callback results are qualified.

Native qualification executes 1,024 cases through direct and volatile routes
under O0/O2/O3/LTO: 8,192 executions, strict aliasing, trapping UBSan and LTO
type checks. Target, provider and caller are separate translation units.
An explicit big-endian Gfx fixture preserves both command words and signed
SDK command bitfields; ordinary little-endian Gfx storage is not claimed.
All outgoing arguments and native FP status are checked at every helper,
with per-call arena digests and complete final actor/command arenas and
live fade/delta/list state. Seven source negative controls are effective.
An additional 8,192 executions use the unchanged accepted executables with
256 seed groups whose output positions vary with the rounding mode.

Fault qualification checks 121 first-site cuts, 121 sparse prefixes and 24
invalid guest pointer/stack pairs, including 16 reaching a modeled fault.
This relates literal original and normalized instructions, not invalid C
semantics, physical raw stack addresses or hardware trap behavior.

Both actual compiler passes retain all 12 other raw functions, pools and
allocatable/register metadata. Both complete padders preserve the existing
`RETAIL_FUNC_150DFCA8` alternate-profile override and `D_800A0FD0` pool binding,
and equal the independent original-assembly substitution. Four stale-word /
stale-binding controls fail closed. Sixteen actual GNU relocation links cover
eight movable symbols and all four carry seams.

The actual four-stage owner recipe is executed before and after conversion.
All 712 production objects are audited. Independent baseline, original-ASM
and candidate links reproduce the expected full image. Zero-exclusion
prediction changes exactly 521 bytes: 519 code bytes and two extent bytes.
All 5,948 other named functions, all 720 protected data owners and all
189,088 protected bytes stay fixed. Production ELF SHA-256:
`5df5deb3103aa338db23e6ce2604ef33197306696636328b586ed10557bf1b96`.

The five-group packet passes freshly in embedded tools and an independent
frozen dependency overlay both before and after installation. The actual
dirty sibling tools checkout remains unchanged. `make tools-check` passes.
Committed-byte audits reuse installed receipts; no extra committed suite is
presented as a fresh run. Scoped Graphify AST reconciliation retains old IDs
and neighbour qualification metadata; it is not a full-corpus extraction.

## Storage, evidence and continuation

At the user's request, 869 completed N229..N247 scratch outputs received
lossless NTFS LZX compression, reclaiming 682,316,265 allocated bytes. Every
processed file was hashed before, after and independently reread. Original
paths, contents, file IDs, modification times and link counts are preserved.
No files were deleted. Frozen banks, N248/N249/N250, protected references and
the production tree were excluded. See the ignored cleanup receipt at
`conker/build/build-cleanup-20261205-n250/compression-result.json`.

The task evidence and replay outputs are in
`conker/build/game-resource-state-150df920-n250-private/`. Source/guard hashes,
both namespaces, current inputs and the predecessor's 907 private artifacts
are audited before adoption. Final closure banks independent copies of
private artifacts and a committed input snapshot, without linking mutable
live source into frozen baselines. Older held N243/N192 candidates remain
uncredited and unchanged. No host-port edits, builds, launches or Release
changes are part of this work; runtime gameplay/hardware acceptance remains
separate from retail matching.

Next read-only lead: `func_150DFEFC`, same owner, 241 words/frame 176 at
`0x150DFEFC..0x150E02C0`. Its original and inputs are pinned after a Graphify
query. Recover its complete body, incoming ABI and helper contracts before
compilation. It has not been changed, compiled or given matching credit.

The 90% goal remains active. Local tools are committed before the consumer
pin/source/guards/docs. No remote push is authorized by this checkpoint.
