# Radial sprite emitter private recovery and lifetime hold - 2026-12-11

`func_151B9690` has a complete private C draft at the original **181 words /
144-byte frame**, with **82 direct words and 99 remaining word differences**.
It is **uninstalled and uncredited**. The original's speed snapshot across its
second RNG call remains a measured matching boundary. No guards, profiles,
production source, headers, objects or matching counts changed.

Accepted production remains **4,945 / 5,527 (89.47%)**, Game **4,272 / 4,854
(88.01%)**, Init 492/492 and Debugger 181/181, zero address drift, 582 different.
**30 more** accepted matches reach 4,975 / 5,527 and the current 90% target.
These are the N338 production recount, protected here by fresh verification of
all **14,507 current input hashes**. The tools pin remains
`e01e7cebbf66aa00a98f9176f4bde27539e73ee5`; the source baseline is
`bae318dabca27b3f06d14f05ce52549bd22285fe`.

## Original and private recovery

- Owner: `conker/src/game/generated_1E6B40.c`; original `conker/asm/1E6B40.s`.
- Original VA `151B9690..151B9964`; ROM `1E6B40..1E6E14`, 724 bytes.
- Original SHA-256:
  `3ef589a4dad60839be4c4c4226f392cd1e83a8d27ccbf27925a9be5ee4860bc1`.
- Selected private source: N339 `candidate-v50.c`, SHA-256
  `fc1e39ca708fa366b3aec2b8b2190081875af088ad899fcdda3748991a28d302`.
- Raw complete-owner SHA-256:
  `f856dfb3cfc3bfc7b05428a2ec98dfdb821dd521f3df0b8490237fb57295c524`.

The draft constructs a 56-byte radial sprite packet from seventeen O32 argument
words. It captures the original signed Y, perturbs the heading by an unsigned
random remainder centered with an arithmetic half-range, adds 180 degrees and
converts to radians. It calls `sinf` and `cosf`, chooses speed and vertical
velocity with two further centered random draws, updates the signed-halfword
coordinates, and supplies the fourth RNG draw's low byte to the packet.

The packed word retains the initial Y low half and the requested upper half.
The packet includes phase 0, rate 256, vertical acceleration -160, equal dimensions,
remaining count 400, alpha 255 and zero flags. Nine bytes of the original local
packet remain untouched; they are not zeroed or fixed by a portable C claim.
Only the other **47 defined bytes** are compared in the ordinary draft screen.

The actual original stores resolve the color bytes at packet offsets 2C/2D/2E:
orientation 2 uses **104/56/16**, and other orientations use 255/255/255. Earlier
private drafts reversed the first and third bytes. The failed v46/v47 screens
and v48/v49 diagnostics are retained; v50 corrects the local declarations and
assignments. No failed screen is counted as qualification.

The one loaded conversion factor is `D_800AA580`, bits `3C8EFA35`, or
0.01745329238474369 in single precision. Capturing that value once and sharing
the two multiplication expressions recovers the original anonymous radians
spill at **SP+24**. Naming a dedicated radians local had instead used SP+4C.

The texture lookup spans **70 pointer words / 280 bytes** at
`8008CA4C..8008CB64`, ROM `23150C..231624`. Five interior labels are aliases
within that table. The next three-word callback table starts at `8008CB64`.
All 280 bytes compare literally between retail input and the frozen linked ELF;
SHA-256 is `73c131e6796ef6e169f406128a90ae655d2d9fbc3c7d0e2385f0d6e54e9ab884`.
Null texture entries are retained.

## Measured call-time lifetime hold

After `cosf`, retail reads the signed speed base from incoming SP+BA and
converts it to float **before RNG2**. It saves that float at SP+24 in the
RNG2 JAL delay slot, then reloads it for the speed sum. The private generated
code instead reads and converts the incoming speed base **after RNG2**. Its
181-word length uses two additional NOPs in place of retail's spill/reload pair.
Equal length and frame therefore do not establish a scheduling permutation.

`lifetime-v52.json` records **12 ordinary guest cases / 24 executions** across
both legal stack phases, orientations 0/1/2/3 and two full-word defaults. All
47 defined packet bytes, actual call arguments and saved registers agree.
This is a bounded diagnostic screen, not complete behavioral qualification.

The same receipt records **eight fired guest-only counterexamples**: at RNG2,
the observer replaces the incoming speed halfword with 1000, -1000, 32767 or
-32768, at each stack phase. With the original base 20 and sampled sine 0.5,
retail's horizontal velocity remains 10. The private C output instead gives
500, -500, 16383 or -16384. This incoming-home interference is a guest matching
probe, not portable C behavior available to an ordinary no-argument RNG.

No spill instructions are synthesized from the draft's extra NOPs. A future
layout reconstruction must preserve and independently prove this capture, the
shared scratch lifetime, all remaining roles/branches and relocation bindings.
Heading/vertical zero-range DIVU prefixes, SDK/native32 checks, the full caller,
both padders, complete-image gates and production adoption remain pending.

## Actual interfaces and continuation

The original factory `func_15167D84` is 34 words, currently linked literally,
and has the existing typed C interface
`u8 *(void *, s32, s32, s8, u8, s32)`. The target submits
`(&packet,0,0,-1,view,owner)`. On allocation success, the factory copies all 56
packet bytes to record+10 and stores the marker at record+48. Its allocator
and copy internals were inspected, not newly executed by this diagnostic screen.

The complete same-owner original `func_151B9CB0` contains the two literal
calls, at VA `151B9DCC` and `151B9E90`; both ignore V0. Its original slot has
147 body words and one alignment NOP, with a 120-byte frame. Its currently
linked implementation remains a placeholder. The original body reads either
a stored float-position pointer or three stored signed coordinates, emits a
configured loop followed by four additional calls, then updates or retires its
record. The second loop passes scaled vertical parameters as full words before
the callee's signed-halfword reads. Do not infer all formal C parameter types
from those callee loads alone; qualify those full-word caller values and the
local prototype before either routine is adopted.

Continue ordinary matching with this complete caller while retaining N339 as
a private, measured lifetime hold. N330/N332 and existing ABI deferrals remain
uninstalled/uncredited; the final27 assembly inventory stays closed.

## Review, bank and preservation

One focused, packet-only Claude advisory was attempted and completed through
the freshly verified existing claude.ai / firstParty / Pro route, using the
installed CLI 2.1.218. Initialization reports tools=[] and mcp_servers=[], with
zero tool calls. No account, provider, model, billing, installation or
permission-bypass changes were made. The packet has 1,339 words; the response
has 489. Packet SHA-256:
`e7ed1e6fe342df40bc66f8d1dccf6e98458ae2df44c5d2e993dc7c0276a01544`.

The suggested scratch-slot causality is **not established**: v39 recovers
SP+24 for radians while still rematerializing speed after RNG2. The second
suggestion, hoisting the conversion before the trig calls, also leaves the
same emitted lifetime. Neither inference is accepted as allocator proof.
No further call was spent on unchanged evidence. Codex remains the sole writer.

Ignored evidence lives under
`conker/build/game-next-function-151b9690-n339-private/`. The independently
read-back **385-file** `private-bank-v53.zip` is 3,049,023 bytes, SHA-256
`15156da283cc23d7c83481cd8f6dd6acbe2e76f1367322ec0782b5675beb671c`.
`private-bank-v53.json` records the verified inputs, zero installation/credit,
all eight counterexamples and preservation of the real tools sibling's
**358 existing states**. Frozen baseline inputs reuse N338's sealed independent
banks; the local Graphify query is retained, with no extraction/refresh claim.

All private candidates, failed probes, original inputs and banks remain.
N338's old successful replay archives and lossless compression receipts remain
valid; no further builds were deleted for this hold. Host Release and saves
were untouched. Root README aggregate rows remain unchanged because no new
function was accepted. No push was performed. The 90% goal remains active.
