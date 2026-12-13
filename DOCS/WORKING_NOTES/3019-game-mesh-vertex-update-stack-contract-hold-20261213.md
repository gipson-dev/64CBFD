# Mesh vertex updater: unresolved stack contract - 2026-12-13

`func_1511B7D4` remains **private, uninstalled and uncredited**. The canonical
source still contains its original zero-return placeholder; the production
ELF and all matching totals remain at the banked N376 result: **4,979 / 5,527
(90.09%)**, Game **4,306 / 4,854 (88.71%)**, Init **492 / 492**, Debugger
**181 / 181**, zero drift, 548 different, **272 more** to active 95%.
The root README is unchanged. This is the seventh private hold.

The original routine is 148 words, frame 144 bytes, VA
`0x1511B7D4..0x1511BA24`, ROM `0x148C84..0x148ED4`. It updates selected
packed vertex coordinates using the two preceding 0xA0-byte records and
`sinf`/`cosf`. Its fixed table at `D_800A2F70` starts with count eight;
the `(vertex, parent)` pairs are `(0,0), (1,1), (2,0), (3,1), (4,0), (5,1),
(6,1), (7,0)`. The retained degree coefficient is `0x3C8EFA35`.
Only two populated parent slots and indices 0/1 are established; no larger
original C array extent has been inferred or used to force the frame.

The strongest natural C candidate emits **148 words / 144-byte frame**, with
**75 direct words** and all 83 raw neighbors unchanged in its 84-function
owner. The whole baseline owner recompiles byte-identically through the
actual five-stage ASM-processed Make route. Its 790 existing guards, ten
GLOBAL_ASM references and existing pools remain fixed. No profile override,
padding, frame guard, insertion or omission was added. The candidate has not
passed object, guest/native, whole-image or production adoption gates.

The first source shape emitted 145 words / frame152; explicitly retaining
the coefficient emitted 143 / frame160. Reusing ordinary temporaries and
reloading the vertex selector across stores recovered 147 / frame144.
Gating the coefficient after the original nonempty-loop test recovered
148 / frame144. These are measured source changes, with failed and superseded
probes retained. Remaining stack homes differ: original parent slots at
SP+0x5C/0x60 and cursorSP+0x8C; strongest candidate parentsSP+0x88/0x8C and
cursorSP+0x84. Those differences have not been hidden by guards.

The adoption blocker is concrete. If `record + 0x3C` is nonzero, the original
skips parent/cursor initialization but still reads them. Relative to function
entry SP, the original parent slots are **-0x34/-0x30** and cursor **-0x4**.
The complete original 127-word/frame64 `func_15113E54` dispatches the pointer
at record+0x38 using the active flag and record+0x6E gate; it does **not**
establish record+0x3C==0. The registry pointer is the first field of entry13
in `D_80088C90`, ROM `0x22D7EC`, VA `0x80088D2C`.

Eight complete original dispatcher/target guest runs provide four paired
witnesses across entry-stack phases0/8 and equal/changed angle caches. Each
primed stack returns with the expected cache/count updates. Each unprimed
stack reaches the same callback and faults at **0x1511B844**, reading a pointer
from the uninitialized parent slot. These are bounded guest witnesses,
not observed gameplay crashes. Higher-level record definitions, a guaranteed
same-stack predecessor sequence or the original source's intended bug/contract
still require evidence. A portable C nonzero+3C path has not been recovered.

One focused Claude Code Pro review used existing claude.ai/firstParty auth,
safe mode, tools=[] and mcp_servers=[], with zero tool uses and no account,
provider, model or persistent configuration change. Its count-gated coefficient
suggestion was independently compiled and accepted. Unconditional initialization
was rejected as an adoption fix because it changes the original skipped path;
its exact-two-element-extent inference was not accepted as proven. No second
call or automatic retry was made. The reviewer and independent actual-caller
witness agree that the nonzero+3C contract remains unresolved.

Candidate SHA-256: `66ecba7522daa5691d7834b8f5b7bdf30e2e7772dd7d77dfb72206bf65620b45`.
Original 148-word body SHA-256: `d854e50369f2b66bff7bbe2b25e2e5b25544109f2612af8cda1ba8310c0c12f2`.
Baseline owner SHA-256: `2b9b19fc96415544ea868b5972cc154f214c6ebe46965b2d1704aad01e2cc536`.
Review packet SHA-256: `e1a375da9c81e982fe0944f33ca4466dbfa6192312bd85e7b59f36d3c7810e22`.
Review answer SHA-256: `3d094b0e8b9a23e60933524fa0773e932c0158b0e0fadeeb35000414dd66bdad`.
The ignored `game-next-function-1511b7d4-n377-private` bank preserves the
committed input registry, source probes, complete original body/dispatcher,
actual compiler commands/objects, failure logs, review and caller witnesses.
Host source, frozen Release, saves and real sibling Tools edits are unchanged.

- [x] Pin original body, registry, complete dispatcher and default owner recipe.
- [x] Recover a natural 148-word / 144-byte candidate and preserve all neighbors.
- [x] Prove the missing input gate with complete original caller witnesses.
- [ ] Establish the nonzero+3C stack/source contract before adoption.
- [ ] Qualify the remaining C scheduling/stack homes and all adoption gates.
- [ ] Continue ordinary Game matching elsewhere toward 95%; keep this hold uncredited.
