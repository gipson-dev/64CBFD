# Actor snapshot renderer private frame recovery - 2026-11-30

`func_151895F4` now has a private C screen with the original **144-byte
frame** and the literal lookup-output, saved actor-word and loop-count homes.
It is **not matched or installed**: the selected `index-first.c` emits
109 words against retail's 108, with 50 directly equal words. Saved-register
allocation and scheduling still differ. No guards or match credit are added.

Fresh production remains **4,760/5,525 (86.15%) total**, Game
**4,087/4,852 (84.23%)**, Init 492/492 and Debugger 181/181: zero address
drift, 765 different and **213 more C matches to 90%**. Root README aggregate
rows need no change. The accepted production inputs are from consumer
`a81d8202` /tools `629ed6f` and [Note 2783](2783-game-handwritten-huffman-parent-restoration-20261130.md).

## Target, source recovery and limits

The 108-word routine spans VA `0x151895F4..0x151897A4`, ROM
`0x1B6AA4..0x1B6C54`, in `generated_1B5CC0`. Its original assembly
prepares an actor's render data, validates a signed actor-pool index 0..24,
temporarily replaces the signed word at actor+0x94, renders matrix snapshots
with stepped opacity, then restores that word through a reloaded actor pointer.
The word's semantic role remains unknown; the draft uses `replacementWord`
and `savedWord` rather than a speculative material or pose name.

Preserve preparation before invalid-index returns, the count reload after
providers, the cached loop bound and the final actor-pointer reload. Provider
source confirms a single scalar output from `func_150849CC`, not an array.
The aligned census finds one literal entry pointer at ROM `0x232050` and no
direct call hits. Full callback/ABI, alias, arithmetic-domain, guest/native,
private/fault, padder/rebase and strict linked-image gates remain open.

The original private screen remains retained at 108 words/frame128/58 direct.
Separating initial and loop counts, introducing the real actor-pointer local,
ordering local declarations and initializing the loop index before opacity
recover frame144 and three homes. These are normal source variables and
operations; there is no padding array, physical-register binding or frame patch.
The new 109-word screen is a frame milestone, not a better complete byte match.

## Observed compiler and raw-owner evidence

Owned GDB observations capture the actual CFE/UOPT streams and completed
compiler children. Re-decoding those captures and comparing normal/traced
raw functions and pools gives:

| Screen | CFE local definition | UOPT local definition | Rounded locals | Saved | Outgoing | Frame |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| Earlier opaque-word | 52 | 56 | 56 | 48 | 24 | 128 |
| Selected index-first | 60 | 68 | 72 | 48 | 24 | 144 |

The selected optimizer's M-44 lookup address becomes SP+0x64, M-56 saved
word becomes SP+0x58, and M-12 loop-count spill becomes SP+0x84. Emitted
instructions verify those literal homes, without rebasing. Fired frame watches,
input hashes, exact compiler executables and terminal child/driver receipts are
checked. This proves the candidate's observed layout, not the historical cause
of retail's frame or complete private-state equivalence.

**71 complete-owner screens** are retained; 68 preserve all 14 raw neighboring
functions and initialized pools. Three older broad substitutions alter
`func_15188810` and remain rejected. The older failed source with a duplicated
local is retained separately. Signedness, byte widths, expression factoring,
local cursor, typed views and register hints produce no accepted match.

The focused suite passes **three fresh tests per selected tools root**, six
total, with three identical reports. Imported code and opened tools data match
exactly: primary 59/60, isolated sibling overlay 60/61, with only the verified
empty namespace shim extra. The real dirty sibling is preserved. Each root
freshly compiles the full owner using its expanded actual O2/g3/mips2/o32
recipe; no neighboring body or initialized pool changes. Missing-capture and
changed-neighbor instruction controls fail as intended. Captured debugger runs
are replay-validated, not described as freshly rerun in both suites.

Reproduce with `python3 -m unittest tools.tests.test_game_actor_snapshot_151895f4_frame -v`.
Transient source, compiler captures, hashes, screen audit and selected-root logs
are in `conker/build/game-huffman-parents-151f8994-n132-private/next-target-screen`.
`frame-audit-manifest.json` pins 15 production inputs and 27 private artifacts.
`screen-audit-v2.json`, `frame-pair-audit.json` and `HANDOFF.md` retain continuation.

## One bounded Claude advisory

One 1,830-word packet-only review completed through the existing claude.ai /
firstParty Pro route after live auth/help verification. Effective tools and MCP
servers were empty; there was no tool use, account/provider switch or retry.
Packet SHA-256 is `db604861749f780c370f5856e570ef3b1a250619390aba0f2083809fe24690a0`.

The literal register/branch observations are useful. The proposed signed-count
change alone still emits 108/frame128/58 direct; direct initial guards also
fail. Separating lifetimes helps, but the asserted frame cause is not established:
the observed local-allocation records explain this candidate's 144-byte frame.
No suggestion is accepted merely because the reviewer proposed it. Budget:
one attempted, one completed, zero remaining for this same question.

Next recover the matrix-count saved register, cursor/index/opacity roles and
the extra instruction without forcing stack layout. Then finish the open
semantic and linked acceptance gates before installation or credit. Four other
small original routines were screened for future selection; their assembly
excerpts are private diagnostics. The wider 90% goal remains active.

The shared root `make tools-check` passes. Tools commit
`287e27d54670f93ce71b2b13a528ad5bbfd98b99` banks the focused audit before
the consumer documentation/pin commit. All 5,083 prior production inputs and
4,659 frozen copies were verified before the documented non-code changes;
the actual dirty sibling's 356 dependency paths, two extra states and native
Windows Git status remain unchanged. No production rebuild is needed for this
private-source milestone. Prior installed Huffman semantic/image acceptance is
reused only for unchanged source/object/image inputs, not claimed as fresh tests.

Graphify's normal update refuses a reduction from 84,678 to 28,771 nodes and
retains the complete graph. The final scoped refresh preserves old IDs, extracts
the two new Python audit files and fingerprints the six documentation files;
it explicitly records a private milestone with zero matching credit. This is
not full-corpus extraction. The final graph receipt and committed bank retain
the measured ID count. The earlier failed compiler trace using an absolute
output path is excluded; accepted v2 captures use checked relative outputs.
