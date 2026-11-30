# Visibility bit-plane decoder: private flow fitting and advisory audit

`func_150A6760` remains private and uncredited. The smallest new semantic C
candidate emits 63 words with no stack frame; retail contains 62 body words
and two alignment NOPs. Equal final output and a close extent do not establish
matching. No production source, assembly classification, guards, layouts or
function totals were changed by this investigation.

The live linked-ELF recount is **4,756/5,527 (86.05%)**, Game
**4,083/4,854 (84.12%)**, Init 492/492 and Debugger 181/181. There is zero
address drift, 771 functions still differ, and **219 more matches** are needed
for 4,975/5,527 and the 90% goal. This note adds zero matches.

## Frozen inputs and boundaries

The accepted starting revisions are consumer
`7b6f1447779cb9d627a7b7ef0fe268a8c6f4b406` and tools
`6345ec38bcfbb798aaf16a99c4ca0e3bb9e752c8`. All 4,998 recorded live inputs
and 4,569 snapshot copies were checked before experimentation; the existing
immutable copies were hardlinked into the new private baseline. The accepted
production ELF remains SHA-256
`4781319cc6172c048df66b9e14d741b506a4e0b58c9f9a44cee8ea5dd0ff0fd4`.

The ignored packet is
`conker/build/game-visibility-bitplane-150a6760-n126-private/`.
It retains the original 248-byte executable body, complete 256-byte slot,
whole owner assembly, exact compiler recipes, full-owner source variants,
objects, disassembly, qualification reports and advisory records. The public
semantic starting model remains [Note 2644](2644-game-visibility-bitplane-decoder-private-recovery-20261122.md)
and `tools/experiments/game_visibility_bitplane_150a6760_manifest.json`.
Their historical `prepare()` guards were not weakened or rerun against this
new baseline.

The only public call found in the aligned literal census is the JAL at ROM
`0x13D198` in `func_1510FC34`; it supplies the plane in A0 and ignores the
result. The jump at ROM `0xD3CB4` returns to `func_150A67D0` inside the decoder.
That inner label has no separate layout/progress row and remains an absolute
symbol, rather than an independently callable C function. The census does
not exclude computed pointers or establish every legal caller plane.
Handwritten provenance remains unproven.

## Compiler measurements

Every candidate used the actual frozen Make O2/g3/mips2/o32 owner route,
including GLOBAL_ASM preprocessing and postprocessing for the unchanged
neighbors. The initial copied diagnostic treated the first LUI as a frame
adjustment; archived reports preserve that mistake. The corrected classifier
scans the complete body for negative `addiu sp,sp` adjustments. The emitted
objects did not change when that report field was corrected.

| Source form | Raw words | Frame bytes |
| --- | ---: | ---: |
| Prior initialized semantic model, reproduced | 70 | 0 |
| Indexed signed child load | 67 | 0 |
| Indexed child, merged next-link fallback | 66 | 0 |
| Indexed child, masked bit-counter wrap | 64 | 0 |
| Indexed child, merged fallback and masked wrap | 63 | 0 |
| Delete leaf initializer | 71 | 24 |
| Delete initializer and separate counter branches | 72 | 24 |
| Same, conditional-expression child | 72 | 24 |
| Same, joined ordered-link branches | 72 | 24 |
| Initialized conditional-expression child | 70 | 0 |
| Initialized conditional-expression counter wrap | 70 | 0 |
| Both initialized conditional expressions | 70 | 0 |

The 63-word form starts from the published initialized body and makes three
explicit changes: use the signed child at
`cursor + 2 + (((current >> remaining) & 1) << 1)`; update the bit counter
with `(bit + 1) & 7`; and select `alternate` only when `next` is zero before
one common link update. Its raw full-owner object SHA-256 is
`a1367e7cb5bc1671e996a5f152eb9a731f2876fb4c55aede836a0d3c676b482a`.
These changes remain private experiments; they do not reproduce retail's
branch shape, register allocation or access order.

## Fresh qualification and review

All eleven new forms agree with the independent decoder model over 432 cases
per stream. The cases cover six plane values, empty/1/7/8/9/17-node chains,
three trees, two remaining-bit boundaries and two link layouts, including
signed map/tree/link offsets and unsigned byte offsets. All 16 copied owner
neighbors and both initialized pools remain unchanged. Every retail body
word is exercised by this bounded corpus; the two alignment NOPs are separate.
The null-stream early return also agrees for planes 0 and 31.

Each new form still differs from retail's access trace in all 432 cases.
The original stream also agrees with the independent reference access trace
in every case. These observations explicitly reject treating output agreement
as a match.

The 63-word semantic form additionally passes fresh allocated SDK32 native
checks at O0/O2/O3 with strict aliasing and UBSan, 432 cases per profile,
including output canaries and retained input bytes. Wrong plane mask, wrong
symbol grouping and wrong stream-byte boundary controls fail effectively.
These are finite, non-overlapping native fixtures; unrestricted aliases,
full callers, saved/private state, fault prefixes, FCSR, N64 hardware and
gameplay are not qualified.

One packet-only Claude analysis was attempted and completed through the
existing logged-in first-party Pro route. CLI safe mode, an empty built-in
tool list, strict empty MCP configuration, no session persistence and a
one-turn limit were supplied; Codex remained the sole writer. Packet SHA-256:
`70204f3d3645b958132751a5156ad04c9ab4caea25e3510724acaf33bd12a683`.
No second call was made.

The suggestion to delete the leaf initializer regressed to 71 words/frame24.
The conditional child/wrap suggestions remain 70 words when initialized.
The suggestion to move the output-null return immediately after its global
load is rejected: an allocated null-head witness shows retail still performs
six subsequent reads of the map, cursor base/entry, stream byte and tree
global. The proposed early return would omit them. The advisory's provenance
and code-generation plausibility claims remain hypotheses, not acceptance
evidence.

## Next work

Preserve this packet and the accepted production baseline. A return to the
decoder needs a materially new source/compiler explanation for its complete
62-word body, early-load/late-test ordering and internal loop entry, followed
by the ordinary ABI, private/fault, padding, linked-image and production gates.
Do not add blanket guards or reclassify it as handwritten from these probes.

Continue the wider matching push with `func_1504A400` in `generated_778B0`,
the 117-word power routine plus three alignment NOPs. Its already-qualified
logarithm and exponential helpers provide reusable connected-call evidence.
Keep `func_1514EECC` parked. No host-port code or frozen Release artifact was
changed, and this static work makes no runtime-parity claim.
