# Actor texture rotation dispatcher guarded byte match - 2026-11-29

Accepted production is **4,737 / 5,528 (85.69%) total**, **4,064 / 4,855
(83.71%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **791
different**. This adds one matching function; conversion rows and denominators
are unchanged. **239 more** reach 90% at **4,976 / 5,528**. Tools
`72f9f9e87d9b217f278f11305acdd56e662a517e` was committed before source installation.

`func_15062E24` occupies 103 words at `0x15062E24..0x15062FC0`
(ROM `0x902D4..0x90470`) in `conker/src/game_83300.c`. The recovery replaces its
zero-return placeholder with a semantic seven-argument `void` dispatcher. Local
declarations describe the 12-byte texture-section records and six-word vertex
rotation helper. Shared headers and compiler profiles are unchanged.

The function gates on the category's coordinate-table entry, scans 25 actors,
and selects nonzero-state actors with the matching unsigned ID and enabled byte.
It reads two unsigned section spans, optionally doubles them in 32 bits, chooses
the active vertex page and dispatches the requested vertex/coordinate range with
the signed integer angle converted to binary32. Each call reloads the coordinate
slot; callback changes to tables, actor state and page remain visible. Guest-only
incoming-home mutations distinguish the first four reloaded parameters from the
three cached parameters. Portable native tests exclude those home mutations and
cross-width actor-state aliases.

The selected retail `-O2 -g3 -mips2 -o32` mixed C/ASM owner emits 103 words with a
104-byte frame and 79 directly identical bound words. Twenty-four expected-word
guards normalize the complete routine: fourteen frame/incoming-home words and
ten register-role or independent scheduling words. Two guarded words exchange
LO16 bindings. There are no insertions or omissions. Both whole-owner padders
produce identical objects; all 88 neighboring functions, pools and 89 exported
definitions are preserved. The independent generated-padder reference is built
from frozen retail layout and the original ROM qualified by its frozen hash;
there is no `asm/83300.s` file.

The private-frame proof maps raw SP to retail SP by eight bytes, checks all 36
own stack-access instructions and ten saved-register pairs, and bounds accessed
private storage to 76 bytes. All seven public incoming homes retain their
effective addresses; no SP-derived address escapes as a helper pointer. The
composed live-state proof checks 89 packets and 96 universally quantified edges,
including the loop backedge, all GPRs/FPRs, V0/F0/F1, HI/LO, modeled FCSR/CC and
ordered effects. Ten semantic/role controls and three frame controls reject.
Physical private RAM addresses, hardware fault addresses, stack exhaustion and
unmasked R4300 FP traps are outside this relation.

The execution receipts include:

- 76 known-bit checks across four rounding modes, including signed integer
  conversion; masked SSE supplies concrete binary32 values, not R4300 hardware
  NaN/denormal/trap emulation.
- 3,696 three-stream guest executions: 1,008 leaf cases and 224 cases connected
  to the original 250-word texture helper. All 103 dispatcher words and 240 helper
  words execute. Eight negative-span words and an extra return pair remain outside
  this unsigned-span contract. Sine/cosine implementations use common finite
  result hooks; their implementation is not claimed as executed.
- 1,728 SDK32 C executions at O0/O2/O3, comparing all 42,577 canonical public
  bytes per case, callback arguments/observations and rounding modes. Seven
  behavior controls and two specific ABI errors reject under strict aliasing,
  LTO and trapping UBSan.
- 7,428 own-access cut groups, 1,407 sparse-fault groups and 390 sparse groups
  repaired by callbacks before access. Prefix effects correspond under the frame
  mapping; normalized boundary states are literally identical. The fixture is
  immutable, each machine owns its memory, and every test row/cut is retained.
- 96 connected caller executions over both original JAL sites in one 23-word
  caller window, including the 55- and 39-vertex requests and second coordinate
  offset 55. Static outer-caller evidence supports the installed `void` contract;
  it does not prove historical source spelling or absence of computed routes.

The actual five-command GNU Make generation recipe reproduces the selected raw
owner and both padded owners with no new warnings. Sixteen real GNU links cover
four HI16/LO16 data seams and entry deltas; unexpected bindings reject in both
padders. Two whole-image links and the independent full-byte predictor agree
without exclusions. Exactly 334 ELF bytes change: 332 target-code bytes and two
function-size bytes (`12 -> 412`). All other named definitions, addresses and
string multiplicities remain unchanged. All 189,088 protected data bytes across
720 owners remain exact. The predicted ELF SHA-256 is
`10f0b2b387727ae75dc45da6b208388f7136b27f398fb698f555e53a09b87066`.

The replay packet contains 22 task files and 51 immutable qualified snapshots.
Its independent tools root has 2,634 frozen dependency hardlinks and separate
task copies. Dynamic Python AST reads are included in the data-closure audit;
both proof engines resolve through the selected tools root. Shared tools smoke
checks pass. The real dirty tools sibling, its 356 dependency paths and two extra
states remain preserved. The host port is unaffected; its Release stays frozen.

Both independent tools roots pass seven fresh tests before installation and
seven after installation: **14 preinstall and 14 installed tests**. Selected-root
imports and data reads, including the two dynamically read Python AST engines,
are audited and compared. The first packaged replay passed its native, guest,
structural and access tests, then exposed a fixture newline rewrite in the audit.
Its failure is archived. The corrected audits compare immutable text/binary
fixtures without rewriting them; `fixture-newline-reconciliation.json` records
restoration from the unchanged qualified snapshots. The corrected complete
replays use the final task fingerprints.

Production Make uses unchanged flags and hash-qualified objects. The existing
header bytes are unchanged; timestamp-only header/CSV invalidations are excluded
from dependency scheduling, and every resulting changed object/input is audited.
The source and appended guard rows are the only production edits. All preceding
guard bytes remain intact. No compiler warning is added.

Codex performed this qualification without Claude or subagent calls. The root
README changes only its two aggregate matching rows; five concise indexes link
here. Graph acceptance requires retaining all 81,638 incoming IDs and prior
qualification metadata, updating the current definitions, observing the actual
detached commit-hook writers terminate, and atomically publishing the retaining
scoped AST result. This is scoped retention, not a full-corpus extraction.
Graph, commit and immutable-bank receipts live under
`conker/build/game-actor-texture-rotation-15062e24-private/`.

The read-only host sample
`64CBFDOGL/recomp_scene/intro_effect_dispatch_out/func_15062E24.c` contains only
initialized locals and a null statement. Active host selection is unverified;
that sample establishes no active host implementation. No host edit, build or
launch was performed, and Release remains frozen. The real dirty tools sibling
is preserved. Commits remain local, with no push.

The 90% goal remains active. Pin the next candidate from the sealed N103 bank
without credit until its gates pass. Keep `func_1514EECC` parked and retain the
`func_150AE280`/`func_150A6760` mixed-boundary handoffs.
