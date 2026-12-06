# Actor-linked traced trail factory - 2026-12-05

`func_15107700` in `generated_133190.c` replaces its ABI-only NULL placeholder
with the complete actor-linked trail constructor. Its 121-word / 484-byte
slot at `0x15107700..0x151078E4` now matches retail. Semantic C also emits
121 words with the original 288-byte frame. Forty-two expected-word guards
implement a proved instruction permutation and derived branch successor.
Every raw instruction has unique provenance; no words are inserted or omitted.
The instruction multisets differ only in one branch displacement, 64 to 65.

Production is **4,873 / 5,525 (88.20%) total**, **4,200 / 4,852 (86.56%) Game**,
Init 492/492 and Debugger 181/181. Address drift is zero; 652 functions still
differ. **100 further accepted matches are needed for 4,973/5,525 and 90%.**

## Recovered body and data

The existing twelve-word pointer-return ABI is retained: actor, signed-short
heading/pitch/duration, pieces, float width/spread, signed-short minimum and
maximum, color bytes, priority and context. The signature cleanup in Note 2899
received zero credit; this task supplies and qualifies the complete body.

A missing actor model returns NULL. Otherwise the constructor captures a
twelve-byte actor/selector/heading/pitch link and builds the shared 80-byte
`MapTrailPacket`. Duration -1 uses 300 with the enabled byte clear; other
signed-short durations retain their value and set enabled. Pieces, width,
spread, range, four color components and state 2 are copied from the inputs.

The direction helper produces an actor-relative point and origin. Three
ordered binary32 subtractions form the fifteen-word collision-trace packet.
No hit returns NULL. A hit copies the endpoint, fills the two fractional
points and submits the trail allocator with twelve extra bytes. On success,
the link is copied to the returned record's named `extra` field, then the
record pointer is returned. Allocation failure returns NULL.

The explicit local enabled value preserves the retail frame. The four-byte
character aggregate preserves the original unaligned LWL/LWR color read and
aligned private SWL/SWR copy. The named shared packet and record fields retain
their SDK32 layout; no shared header or other function body is changed.

Seven packet bytes (3, 53..55, 77..79) and three link bytes (5, 10, 11) remain
unwritten, matching retail. Guest checks compare all 80 packet and 12 link
bytes, including these values. Native checks observe the 73 initialized
packet bytes and nine initialized link bytes, explicitly excluding the ten
indeterminate values. Output buffers are not read before their providers
initialize them. No portable value for the unwritten bytes is claimed.

## Qualification

The closed proof covers seven paths in two stack phases: fourteen terminal
segments. All 288 frame bytes and 48 incoming argument-home bytes agree at
every helper and return, with arbitrary public/exposed-packet effects,
ordered FP subtraction values/status, pointer return and saved-register
preservation. All five relocations survive the closed permutation. Seven
semantic negative controls are effective. The original and raw code each
reach 119 words; duplicate original words 17/92 and raw words 18/92 are
unreachable and still covered by complete-byte substitution/provenance.

An independent guest contract passes **420 cases / 1,260 executions** over
original, raw and normalized streams. It covers missing models, trace and
allocation failure, success, signed argument boundaries, all four color
alignments, all four rounding modes, FP extremes and provider mutations.
It compares all twelve input words, all fifteen trace words, the complete
80-byte packet, 12-byte link and 100-byte trace buffer. There are 151 distinct
unwritten packet variants. Original and normalized code also agree on every
literal register, memory access and FP state; raw observables and return agree.

Native SDK32 qualification uses separate target, providers and typed
twelve-word caller translation units. Direct and volatile routes pass
O0/O2/O3/LTO: **512 cases per route, 4,096 executions**. Strict aliasing,
trapping UBSan and LTO type checks pass against actual `u8` array color
storage at all four alignments, shared packet fields and named record layout.
Every call's arguments, defined packet bytes, full public state and native
FP status are compared as a complete binary transcript, together with final
state and pointer return. Inexact subtraction outputs vary with rounding mode.
Six source mutations produce different transcripts. Native qualification is
for the defined finite binary32 domain and explicit unwritten-byte boundary.

The complete aligned-ROM census has three JAL sites and no literal/J targets.
The exact argument and continuation windows are connected to the whole
factory for **288 cases / 1,440 executions**:

| Original parent | Call / return PC | Window words reached |
| --- | --- | ---: |
| `func_150265CC` | `0x15028F1C` / `0x15028F24` | 36 / 36 |
| `func_150B54A8` | `0x150B5698` / `0x150B56A0` | 40 / 41 |
| `func_150DFEFC` | `0x150E01C4` / `0x150E01CC` | 41 / 43 |

All twelve forwarded words are checked against independent formulas, with
complete child packets, public effects, pointer return, saved state and
parent/child FP status. Actual post-call branches and poisoned ignored results
0/FFFFFFFF pass. Positive call-site durations reach 114 child words; the
special duration -1 paths are covered by the standalone guest/proof tests.
Unreached window words are nonzero-divisor BREAK instructions. These are
bounded caller windows, not full execution of the unmatched 3,451-word or
199-word enclosing parents. The 241-word parent remains byte-exact and unchanged.

All original providers are byte-exact in the frozen ELF: direction 48 words,
trace 356, fractional points 38, trail allocation 235 and memcpy 11. Literal
original/normalized fault checks pass 240 first-site cuts, 240 sparse prefixes
and 35 invalid pointer/stack pairs, including 30 reaching modeled faults.
Raw invalid-C fault ordering and hardware traps are not claimed. Sixteen
actual GNU links move five JAL bindings through four call-address seams;
the routine has no HI16/LO16 relocation pair.

Both complete padders equal an independently assembled original substitution.
All 36 raw/padded neighbors, four GLOBAL_ASM references, pools and register
metadata remain fixed, including `D_800A2420`. Four stale word/binding controls
fail closed. The actual five-stage owner recipe is qualified before and after
conversion; the prior baseline recipe is reused only after exact input/raw/
padded-byte checks. Production invokes IDO once and rebuilds only this owner.

All **712 production objects** are audited. Independent baseline, candidate
and original-reference full links agree with the zero-exclusion predictor.
Exactly 380 image bytes change: 378 code bytes and two size-metadata bytes,
expanding the symbol from 28 to 484 bytes. All 5,948 other named functions,
720 protected data owners and 189,088 protected bytes remain fixed. ELF SHA-256:
`726bbe6cbc6908ca421240e04b6357869789ef0ae4ddc4fc34d26165fa2fb241`.

The five-group public packet passes freshly in embedded tools and an
independent frozen dependency overlay before and after installation. The real
dirty sibling tools checkout is unchanged. `make tools-check` passes. Committed
byte audits reuse those exact installed receipts rather than claiming extra
fresh suites. Retaining Graphify AST reconciliation covers the one source
owner and task Python files, retaining old IDs and neighbor qualification.
It is not a full-corpus extraction.

## Evidence and continuation

Evidence is in `conker/build/game-burst-factory-15107700-n252-private/`.
The pre-install audit verifies 7,545 live inputs, 7,473 frozen copies and
1,150 predecessor private artifacts. Final closure independently banks the
task evidence and committed inputs. Earlier banks and parked N243/N192 work
remain intact; mutable live source is never hardlinked into the frozen bank.
No host-port edits, builds, launches or Release changes are part of this work.

The next read-only lead is `func_15107C1C` in the same owner. Recover the
complete factory, incoming ABI and helper contracts before selecting C; the
lead itself is uncompiled and uncredited. The 90% goal remains active. Tools
are committed before consumer source, guards, documentation and pin. No push.
