# Actor record request callback: func_15071FDC

Accepted 2026-12-03.

Restores `void func_15071FDC(void)` in `conker/src/game_981E0.c`, replacing
the zero-return placeholder. Retail span `0x15071FDC..0x150721A4`, prepared
offset `0x9F48C`, 114 words / 456 bytes, frame 64. The address-based function
name is retained because a stronger gameplay name is not yet established.

In mode zero, the routine finds the first actor with the current tag plus one
among 25 entries, validates its one-based selector against record zero, copies
the reversed angle and fixed height, then copies three floating parameters.
The missing-selector case intentionally yields zero and can match marker zero.
The tag increment is 32-bit: tag 255 becomes 256, so it cannot equal a byte.
In the other mode, the signed counter threshold is 113: the high path clears
the third parameter and requests ID 0x2E5; the low path requests 0x32 and can
set the height to record-zero Y plus 800. Both update the actor counter to 50.
The mode-zero request ID is 0x194. The request uses seven o32 argument words:
record zero, ID, 1.0f, 2.0f, 6.0f, 0.0f and zero. After the helper, the routine
reloads the attachment and camera, writes the attachment flag, and sets camera
bit 0x400 when the camera exists. The volatile-qualified pointer slot preserves
the original pointer reload boundaries; captured local pointers preserve the
retail no-reload intervals inside each branch.

The three parameters at struct127 offsets 0x2D8, 0x2DC and 0x2E0 are declared
as f32, replacing 12 bytes of padding. IDO and native32 agree on all 325 existing
member offsets and nonpadding widths, size 812 and alignment four. No float
type punning or layout drift is introduced. The shared-header audit includes
571 conservative owners, 587 actual compiler invocations and 5,625 fixed
functions. Of those objects, 564 are byte-identical. Seven change only complete
nonallocated ECOFF metadata; controlled historical/current/new headers reproduce
every metadata record with zero exclusions. Two initially rejected minimal
audio-debug records close by complete object identity. `bzero` is an additional
Make dependency despite an include graph that excludes structs.h: production
retains its original recipe and requires complete object identity, for 572
audited production objects and 588 compiler invocations. It remains handwritten
and receives no conversion credit.

The selected C body emits 114 words and frame 64. Forty-five relocation-aware
expected-word guards implement four proved structural relations: dead address
setup moved into the opening branch delay, one independent pure pair exchanged,
an equivalent shared counter-store tail, and caller-dead camera scratch-register
allocation. No words are inserted or omitted. The branch-likely tail executes
exactly one identical counter store on either path. All resulting words and
named relocations equal the original assembled routine. All 90 expected-word
and relocation corruption controls reject drift; six independent transformation
controls also reject changed semantics. All existing guard bytes are retained.

Two complete five-stage mixed-owner Make recipes preserve 327 neighbors and
all pools. The actual generic padder agrees byte-for-byte with independent
original-target substitution. The generated-only padder cannot process this
ordinary owner because the pre-existing func_1506EE60 overflow trampoline has
20 raw words in a 19-word slot; its exact pre-existing rejection is retained.
No generated-padder success is claimed and no production padder is changed.

The ABI audit checks 347 target CFG states and 129 caller states, including
floating branches and likely annulment, and scans 518,220 Game words for
external control edges. The prepared input has no direct entry J/JAL and no
external interior entry. One allocated data literal identifies D_800863FC[94];
the original func_1506AD30 indirect dispatch ignores the callback return and
overwrites its camera scratch registers before use. Original helper instructions
establish the seven-word mixed integer/float o32 ABI, including stack arguments.
RA at frame offset 36 and the flag at 44 survive seven outgoing-home clobbers.

Execution evidence: 998 cases / 2,994 guest executions; 364 normalized/retail
fault-prefix executions; 36 original indirect-caller-window executions; all
998 legal cases at native O0/O2/O3 (2,994 executions), separate translation
units, strict aliasing and trapping UBSan; 12 effective native semantic controls.
All 112 root-reachable words execute in each stream. Two static duplicated
instructions are unreachable and remain checked literally. The cases cover
all 25 scan positions plus the ignored 26th entry, all byte tag/auxiliary
patterns, signed counter boundaries, legal actor/table aliases, raw float
payloads, signed zero, subnormal, finite, infinity and NaN addition, angle wrap,
and helper mutations of attachment, camera, current actor and public fields.
Caller-clobbered GPR/FPR and HI/LO values and all seven outgoing homes are
poisoned. Public memory, request arguments, helper observations and saved state
agree; retail and normalized full machine states and access prefixes agree.
These are bounded ISA/C contracts, not gameplay, full helper execution or FCSR
acceptance claims.

Sixteen independent GNU links cross four low-half carry boundaries, preserve
all record-zero label aliases, and move slot/mode/tag/constant/helper placements
independently. Their raw and retail streams pass 144 rebased guest executions.
The every-byte full-image predictor includes all 571 header objects, with zero
comparison exclusions. Exactly 488 image bytes differ, including 382 target
code bytes, target extent 12->456 and ten symbol row moves. Every other symbol
definition, section geometry, address, pool and all 189,088 protected data bytes
across 720 owners remain fixed. Independent original substitution produces the
same ELF SHA-256 c356135b92db27c170687086bb4250b76960f9f9f6ec24a87f5b745599e8d12a.
The production basename game_981E0.c.o must be retained in private link trees:
GNU ld otherwise synthesizes a different STT_FILE name and string geometry.

One focused packet-only Claude review was reconciled. Its early-height and
early-flag suggestions did not improve the measured candidates and were rejected.
Codex owns all source, builds and validation. No second writer or host changes.

Both isolated tools-root pre-install and installed replays passed. Actual
production rebuilt all 588 compiler invocations with the original profiles;
all 572 production objects, seven complete metadata transitions and the full
predicted image passed their audits. Fresh matching recount: **4,822/5,525
(87.28%) total**, Game **4,149/4,852 (85.51%)**, Init 492/492 and Debugger
181/181; zero address drift, 703 different, **151 more to the 4,973 required
for 90%**. README changes contain only the two aggregate matching rows.

Retained-ID Graphify reconciliation, local tools-first and consumer commits,
immutable committed-bank qualification and hook producer observations are
recorded under the ignored N198 evidence packet as those final bookkeeping
steps close. No push, host build or gameplay acceptance is implied. The wider
90% goal remains active; held candidates and handwritten/shared exclusions
are preserved.
