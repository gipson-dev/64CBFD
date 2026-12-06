# Sequential point trail emitter - 2026-12-05

`func_151072BC` in `conker/src/game/generated_133190.c` replaces a zero-return
placeholder with the complete sequential-point trail emitter. The original
**210-word / 840-byte** body at `0x151072BC..0x15107604` now matches, with its
**168-byte frame**. Semantic C emits the same 210 words and all fourteen JAL
bindings; **208 words are literal matches** and two guards preserve retail's
commutative floating-multiply operand order. Nothing is inserted or omitted.

The accepted production recount is **4,875 / 5,525 (88.24%) total** and
**4,202 / 4,852 (86.60%) Game**, with Init 492/492 and Debugger 181/181.
Address drift remains zero, with 650 still different. The active 90% goal
requires 4,973/5,525: **98 more accepted matches**.

## Recovered state and behavior

The interface is `void func_151072BC(u8 *owner)`, matching the update callback's
single pointer argument and unused return. The emitter state at owner offset
`0x28` contains point count, current index, active trail pointer, point-array
pointer and a 48-byte parameter block. Recovered parameter fields cover spread,
width, direction-radius ranges, angular range, minimum/maximum, duration,
segment count and color ranges. The source names the state and fields rather
than encoding the routine as a large series of anonymous offsets.

An existing active trail returns immediately. An exhausted point sequence
sets the owner's signed timer to -1 and sets its retirement flag. Otherwise
the emitter captures a four-byte owner link and builds an 80-byte shared
`MapTrailPacket`: enabled 1, callback flag -1, randomized spread, fixed width
and minimum/maximum, and two adjacent input points as the endpoints. Two
independent randomized directions offset the interior points. Color, duration,
alpha and segment count are recovered with retail's unsigned remainder and
narrow-store behavior. Packet state is 1.

The allocator receives four extra bytes and the owner's live priority and
context bytes. Its returned pointer is always stored in the active-trail
field. Success copies the captured owner pointer to the returned record's
current extra-data pointer. The current sequence index increments after the
attempt, including allocation failure, using the live value after helpers.

`func_15107604`, an unchanged exact six-word cleanup consumer, reads the saved
owner from the record's extra data and clears that owner's active-trail field.

## Source refinement and floating-point boundary

The first full draft already emitted 210 words and the correct frame. Changing
local declaration order recovered retail's packet, captured-owner, direction
and random-draw stack positions, raising literal agreement from 166 to 208
words without changing the other 36 functions or any shared pools.

Native testing exposed a draft evaluation-order issue: a compound expression
could read a range before the random helper changed it, while retail reads it
after the call. The final C explicitly sequences the duration, alpha and segment
count draws before reading their mutable range fields. This source change
preserves all 37 raw function payloads/bindings and both padded owner objects.
The final source hash is
`11cd85bdc11cfd64b574a042b8d847f194200048bc1e5591321bd2ce9d77b520`.
The superseded draft, failed native-v1 transcript and native-v2 receipt with a
stale source-hash field remain historical private evidence. Final native-v3 and
the public replays compile and fingerprint the final selected source directly.

The two guards at byte offsets `0x128` and `0x1D0` swap only the source-register
fields of independent radius multiplies. All other 208 instruction words and
all fourteen relocation bindings equal a separately assembled retail body.
Both complete padders reject stale expected-word and relocation controls.
The normalized guest stream is literal retail. Raw multiplication agreement
is qualified for finite binary32 values; raw NaN-payload equivalence and
unmasked R4300 hardware traps are not claimed.

## Focused qualification

The complete aligned ROM scan finds no direct JAL or J transfer to the entry
and one pointer literal at ROM `0x22F0A0`, VA `0x8008A5E0`. The original
registry is **`D_8008A4E8[62]` in a 98-entry table**, with its extent verified
against the next symbol `D_8008A670`. Its separate ten-entry destructor table
is `D_8008A4C0`. The unchanged exact 45-word `func_15149264` dispatcher supplies
the owner argument at its update JALR at `0x151492B0`.

The independent guest contract runs **648 cases / 1,944 executions** across
retail, raw C and padded C. It covers active, exhausted, allocation-failure
and success routes; seven unsigned integer draws, three floating draws, two
direction calls; all four rounding modes and two stack phases. Providers
mutate parameters, color, point-array pointer, live index, count and record
extra pointer. Full packet and extra-data bytes, public memory, calls, saved
state, access traces and floating-point state agree within the stated domain.
All 205 reachable non-trap words are covered; the five unreached words at
indices `90,132,163,176,190` are explicit zero-divisor break instructions.
The valid contract does not execute those hardware trap paths.

The original dispatcher runs **128 cases / 640 executions** connected to each
complete child stream, including two result-poison routes with 0 and
`0xFFFFFFFF`. It reaches 38 of 45 dispatcher words and all 205 non-trap child
words. Post-callback timer and retirement paths include 78 bounded release
cases. The separate six-word cleanup runs 28 times on actual created links.
All destructor-table branches and the release provider's implementation are
not claimed as covered.

Native SDK32 qualification runs **512 cases through direct and volatile typed
callers at O0, O2, O3 and LTO: 4,096 executions**. Separate target, providers
and caller compile against canonical typed owner/state/parameter, point-array
and record objects. Strict aliasing, trapping UBSan, LTO type checks, explicit
rounding and disabled FP contraction are enabled. Full call/public/final
transcripts and floating-point status match literally. Eight negative
controls are effective: active gate, sequence exhaustion, enabled byte,
width, heading, packet state, extra-data size and index advance.

Native comparison observes all 73 initialized packet bytes and the four-byte
extra link. It does not read output buffers before initialization or claim
the seven unwritten packet bytes `3,53..55,77..79`. Guest checks separately
compare all 80 bytes with varied initial stack values. The native domain uses
valid indices, counts and objects and finite binary32 values. New binary
transcripts are archived losslessly with gzip after literal comparison.

Literal guest first-access checks pass 301 cut pairs, 301 sparse-memory pairs
and 40 invalid-pointer/stack pairs, 32 reaching a fault. These compare retail
and normalized instruction prefixes; portable C invalid-pointer behavior and
hardware trap acceptance are not inferred. Sixteen actual GNU links rebase
all fourteen JAL bindings to five movable providers through four address seams.

## Owner, image, production and checkpoint

Both complete padders equal an independent original-function substitution.
All 36 neighbors, four GLOBAL_ASM references, allocatable pools, register
metadata and the `D_800A2420` binding remain fixed. The existing O2/g3 MIPS2
O32 profile is retained. All prior guard bytes are preserved before the two
new expected-word rows.

Actual five-stage baseline and selected owner recipes each invoke IDO once;
five separate source screens also ran during refinement. Namespace replays
compile their own frozen baseline and candidate. The production build uses
one compiler invocation for the one changed owner, then recounts the actual
linked ELF. All 712 production object fingerprints are audited.

Independent baseline, original-substitution and candidate full links agree
with the zero-exclusion image predictor. The ELF changes **626 bytes: 624 code
bytes and two symbol-extent bytes**, changing this function from 12 to 840
bytes. All 5,948 other named function bodies, addresses and extents remain
fixed. All 720 protected data owners / 189,088 bytes remain exact. There is
no ELF growth or symbol/string permutation. The predicted and adopted ELF
SHA-256 is `e0989149799720f20607178b78c964a2f65072684840033880a9f6de8be995c7`.

The five-group target suite passes before and after installation in the
embedded tools namespace and an independent frozen overlay that preserves
the real sibling's conflicting dirty work. `make tools-check` passes. The
committed audit reuses installed receipts after exact fingerprint checks;
unchanged broad suites are not presented as fresh runs. Tools are committed
before the consumer adopts the pin. The root README changes only its two
aggregate rows; detailed updates stay in DOCS.

The retaining scoped Graphify refresh reconciles 33 C definitions, four
GLOBAL_ASM references and nine task Python files, retains all old IDs and
neighbor qualifications, and waits for actual detached hook producers to
finish before final publication. It is not a full-corpus extraction. Frozen
and independent artifact banks remain immutable. No remote push or host-port
edit, build or launch is included.

## Local evidence and next lead

Evidence is under `conker/build/game-trail-packet-factory-151072bc-n254-private`:
`caller-census.json`, `sequenced-source-selection.json`, `objects-screen.json`,
`semantic-screen.json`, `native-qualification.json`, `caller-screen.json`,
`fault-qualification.json`, `rebases.json`, `actual-Make-and-links.json`,
`image-qualification.json`, `production-audit.json`, two namespaces' receipts
and the final checkpoint/continuation audits. Preserve the baseline and
independent private-artifact bank; superseded private results add zero credit.

The next unchanged zero-return lead is `func_15108E10` in
`generated_135D00.c`. Graphify was queried before recovery. Freeze a fresh
task and qualify its full body, callers, helpers, owner and complete linked
image before adoption. The older visibility decoder `func_150A6760` remains
parked and uncredited; Note 2777 records its prior private work.
