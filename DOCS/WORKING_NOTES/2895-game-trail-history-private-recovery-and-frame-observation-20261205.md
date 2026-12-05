# Trail distance trimming and opacity - private recovery

> Historical recovery checkpoint. Adoption and the remaining gates are
> completed in [Note 2896](2896-game-trail-distance-trimming-and-opacity-guarded-match-20261205.md).
> Its connected-caller test corrects the JALR/result-consumer addresses
> below to 0x15147898/0x151478A4; return PC is 0x151478A0. The sealed
> private checkpoint is retained unchanged. Totals and pending statements
> below describe the earlier recovery checkpoint.

`func_151B7998` remains an uninstalled, uncredited private candidate. The
accepted checkpoint is **4,868 / 5,525 (88.11%)**, Game **4,195 / 4,852
(86.46%)**, Init 492/492 and Debugger 181/181, with zero address drift.
Another **105 accepted matches** reach 4,973, the established 90% threshold.
The latest accepted conversion is [Note 2894](2894-game-actor-trail-interpolation-updater-guarded-match-20261205.md).

## Recovered scope and real incoming route

The complete original is 168 words/frame 72, VA `0x151B7998..0x151B7C38`,
ROM `0x1E4E48..0x1E50E8`, in `generated_1E37D0`. It is a leaf with six saved
FPR pairs, F20 through F30, and returns signed integer one. Its single
argument is the ring owner. The shared owner type is 156 bytes; this routine
touches only its prefix through byte 151. Capacity at 0x25 is unsigned;
count/tail/head at 0x2C/2D/2E are signed bytes; the record pointer is at 0x94.
Each record is **20 bytes**: three position floats, distance at 0xC, opacity
at 0x10 and three retained bytes. This differs from Note 2894's 28-byte ring.

The original 100-word `func_15147740` invokes this function as its **third
callback**, through **D_8008A284[2]**, JALR `0x15147898`, with the result
consumed at `0x151478A4`. Flag 0x10 and signed action byte two select it.
It is absent from both earlier callback tables. The whole-ROM aligned
literal census finds only ROM `0x22ED4C`; no aligned direct J/JAL encoding
is found. These are bounded static census results. Original parent and
table bytes equal the accepted frozen ELF; connected execution is pending.

The accepted `func_151B7328` requests **20 records of 20 bytes**, action two,
flags 20, first selector zero and second selector 14. The latter resolves to
`func_151B77F4` before the third callback. Future fixtures must include this
actual capacity and route; Note 2894's slot eleven/capacity ten does not
qualify this function's caller.

The routine walks backwards from head minus one, accumulates segment distance
and clips the crossing segment against **D_800AA484**, retail float **1198**
at ROM 0x24EF44. It moves the cut point, reduces the crossing distance and
advances tail/decrements count to remove older points. It then computes a
zero-safe reciprocal and writes opacity from the remaining accumulated
distance, with IDO's unsigned float conversion and a low-byte store. The
symbol must retain its ordinary HI16/LO16 relocations.

## Source screens and compiler observations

Twenty-four complete semantic owner screens are retained privately. Every
screen preserves all sixteen raw neighboring function payloads/bindings and
the compared data pools. None receives matching credit. The useful baseline
is `guarded-load-region-14`: **166 raw words/frame 80**, six saved FP pairs,
58 same-index words. Its guarded load region skips the limit read when the
first ring walk is empty. No normalization or guard ledger is published.

The staged-coordinate, cached-limit, walking-index, local-scope, declaration,
constant, register-hint and interpolation-product forms are recorded. The
sequential named-axis form is 164 words/frame 72 but saves only **five** FP
pairs, so frame size alone does not establish a correspondence. Direct field
arithmetic is 158/frame 56. Reordering coordinates first grows the frame to
128; named zero/one constants give 166/frame 88. Do not repeat these screens
without a materially new hypothesis.

Read-only GDB observations run only inside newly owned IDO compiler children,
with pinned cc/uopt/ugen fingerprints and a fired/removed frame-packet probe.
The frame-80 form reports **56 saved-register bytes + 24 local bytes**;
the frame-72/five-pair form reports **48 + 24**. Both have an empty temporary
list and zero temporary-area bytes. No instruction spill into SP+0x44..0x4F
is observed. Thus the earlier advisory explanation of an extra eight-byte
temporary spill is unsupported.

Ordinary control compiles use identical source, flags, argv[0] and output
paths. Complete object bytes agree after canonicalizing only the **37
recorded file timestamps** in .mdebug; no actual object is rewritten.
The initial comparison used relative versus absolute compiler argv[0],
which also changed the recorded command string and debug-table offsets.
Those failed controls remain diagnostics; the corrected controls supply
the accepted observation receipts. All code, bindings, pools and other
sections agree literally.

A natural frame-72 source is **not a prerequisite** for the project's guarded
matching path. [Note 2886](2886-game-linked-emission-callback-guarded-match-20261205.md)
already qualifies an eight-byte frame reduction with explicit source/ABI
correspondence and private-cell mapping. Continue with the 166-word semantic
body and a proved instruction/frame transformation. Preserve both genuine
cross-phase values at SP+0x3C/0x40 and all six saved FP pairs. Do not add
unused storage, volatile fields or a compiler-profile workaround.

## Review and qualification boundary

One packet-only Claude analysis was attempted and completed through the
existing claude.ai/firstParty Pro route; effective tools and MCP servers were
empty, with no tool use. Its two bounded experiments were independently run:
named constants do not recover the frame; sequential axes recover its size
but lose a saved pair. Its broad finite-equivalence/alias claims are not
qualification evidence, and the claimed extra spill is contradicted by the
compiler observations. Packet/answer hashes and the complete stream are in
the ignored task. No further call for this same question is authorized by
the one-call task budget.

Guest/native, loop-induction, connected-caller, normalization, register metadata,
both-padder, relocation, actual Make and strict full-image gates are **pending**.
In particular, finite floats alone do not establish a defined C unsigned
conversion domain. Keep arbitrary guest IEEE/fault behavior separate from
finite, terminating, valid typed native rings and masked FP status. No R4300
hardware trap, timing, full caller coverage or gameplay acceptance is claimed.

## Continuation

- [x] Freeze the accepted source, tools, object, ELF and prior evidence banks.
- [x] Pin the complete original, third callback route and actual 20-record producer.
- [x] Bank the 24 source screens and qualified compiler frame observations.
- [x] Derive the closed 166-to-168 instruction correspondence, six-pair roles,
  branch/delay-slot updates and the eight-byte private frame mapping.
- [x] Prove semantics and loops; run guest, SDK32 and original caller fixtures
  including capacity 20, four rounding modes and meaningful negative controls.
- [x] Qualify both padders/guards, relocations, metadata, actual complete-owner
  Make and the independent whole-image prediction with zero exclusions.
- [x] Install only after those gates; recount, update aggregate rows and detailed
  notes, refresh Graphify and commit tools before consumer adoption.

Private task: `conker/build/game-trail-history-update-151b7998-n247-private`.
Use a fresh continuation child/checkpoint; preserve all sealed artifacts.
Production C, guards, objects, ELF, progress and root README are unchanged by
this investigation. The real dirty tools sibling, parked cache candidates,
real saves and frozen host Release remain protected. No push or host
edit/build/launch is included. The wider 90% goal remains active.
