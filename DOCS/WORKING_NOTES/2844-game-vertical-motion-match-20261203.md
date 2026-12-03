# 2844 - Vertical motion natural C match

Accepted 2026-12-03.

`func_1505A770` in `conker/src/game_83300.c` replaces its zero-return stub
with vertical velocity and position integration. VA `1505A770..1505A9AC`,
prepared `87C20..87E5C`: **143 words / 572 bytes**, frame zero. All143 words
emit naturally from the existing O2/g3/mips2/o32 profile, with **zero guards,
insertions or omissions**. No shared declaration, type header or guard CSV
changes. The local prototype is recovered as `void(struct127 *actor)`.

Production: **4,819 / 5,525 (87.22%) total**,
**4,146 / 4,852 (85.45%) Game**; Init492/492, Debugger181/181, zero drift,
706 different. Required4,973: **154 more** to the active90% goal.

When actor offset28 is nonzero or vertical velocity is positive, the routine
captures gravity times the global step, truncates elapsed-time/step to a signed
count, then subtracts the captured decrement and advances height by velocity
times0.05 for each step. Otherwise it subtracts gravity times elapsed time and
advances height by updated velocity times elapsed time times0.5. Each branch
finally clamps velocity below-500. Negative and zero counts skip integration
but still reach that clamp. Independent decrement-before-division scheduling
and branch-local clamps recover the original register allocation and unrolled
loop. The existing field names and the original external step value are retained.

The compact compiler pool is16 bytes: two0.05f values followed by8 zero
alignment bytes. All four pool relocations belong to the target. The owner
Make rule selects the already supported `RETAIL_RODATA_SYMBOL := D_800994E0`.
The first two floats equal the unchanged retail data at E0/E4; the second
load uses E0+4. No pool is inserted into runtime data, and unused alignment
has no consumer. Original E4 bindings canonicalize to the same parent plus4.
The complete Make dry plans have3,842 command lines and714 identical compiler
invocations; exactly one padding command gains this literal-parent option.
Wrong-parent and unrelated-profile controls reject changes.

Both complete five-stage old/new owner Make recipes pass. The old object is
identical to production; all88 other functions and runtime pools remain fixed.
Both generic and generated padders produce the same complete selected object
and match independent original-target substitution under the audited parent
alias. The generated inventory is explicitly ROM/layout-derived, rather than
claimed as recovered original assembly. All143 inputs/operations are proved
defined from A0 and constants; saved registers and SP remain untouched.

Seven prepared direct JAL sites are7CB94,7F85C,8161C,82980,86648,DED68,F076C.
Each passes an actor in A0. Complete post-return CFGs discard V0/F0/FCC before
use. `func_15052260` can carry unconsumed F0 through its return; its sole parent
`func_1504CB98` discards that value before another call. That forwarding path is
closed, and the fallback target never defines a V0 return. Original caller
windows execute the actual JAL, delay instruction and return boundary, including
the sixth caller's independent store to actor offsetB8.

Guest qualification runs720 cases /2,880 executions across original, raw C and
both padded streams, visiting every143 word. It also runs168 caller windows,
240 access-cut prefixes and120 executions of actual GNU-linked rebases. Four
placements exercise low halves7FFC,8000,FFFC,10000 with independent time, step
and literal addresses;20 actual GNU links include the real raw compiler object
and its pool. Full machine states, access traces, public bytes and guards agree.

SDK32 native qualification runs720 cases /2,160 executions at O0/O2/O3 with
strict aliasing and trapping UBSan. Twenty-five legal time/step actor-field
storage views cover reload-sensitive aliases. All public and retained bytes are
checked; NaN class tolerance applies only to written float outputs. Ten semantic
wrong sources fail. Eleven register/ABI/word controls and five image corruption
controls also reject changes. Conversion cases use finite s32-representable
quotients and bounded positive loop counts; floating exception/FCSR or hardware
trap equivalence is not claimed by these host/oracle tests.

Independent substitution and selected C predict the same complete ELF:
`227efe9417547c1bc9c1e97d8c8da3cb6b583d004bc17091137cb89b580e1679`.
All505 differing bytes are accounted for:445 target code bytes, the16->572
symbol extent and closed serialization of five named-symbol positions.
Every image byte is compared, with zero exclusions. All720 protected data
owners /189,088 bytes retain SHA256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
Production uses the one qualified compiler command. Unchanged guard/layout/
function-header timestamps are suppressed only after content verification;
the source is forced through its actual Make recipe. All other frozen inputs,
including the previously qualified debugger object and header metadata, stay
unchanged. Prior broad header checks are reused, not reported as fresh builds.

Both isolated tools roots pass fresh pre-install and installed-source replay,
with pinned dependency closure and identical reports. Fifty-one independent
qualified artifacts and the frozen6,126-input baseline preserve provenance.
Shared tool checks pass. Graph refresh retains prior IDs and reconciles the
changed source and task ASTs; it is a scoped refresh, not full-corpus extraction.
Tools are committed before their consumer. Committed replays and drift controls
close the bank after both local commits. No push or host edit/build/launch;
frozen Release, parked candidates and the dirty real sibling tools are preserved.

Next: the remaining ordinary shortlist identifies `func_15040D9C`
(`game_6E240`,140 words, frame8, no calls) as a bounded framebuffer candidate.
Inspect its callers and dynamic buffer aliases before freezing a new packet.
The neighboring `func_1505A9AC` is a substantially larger actor-state stub;
adjacency alone does not give it priority. No next-candidate credit is claimed.
