# Actor linked-flag private compiler audit - 2026-11-30

`func_150619A8` remains private and unmatched. This investigation adds no
source installation, guard/profile change or matching credit. At its audit
boundary, accepted production was 4,758/5,527 (86.09%); the subsequent
[timed-motion match](2781-game-actor-timed-motion-direct-byte-match-20261130.md)
advances that baseline independently.

The 105-word/frame128 routine in game_83300 scans 25 actors and four links.
An aligned ROM census identifies the sole direct JAL at ROM0x462C0 /
VA0x15018E10 in the 35-word `func_15018DFC`, with no exact-word pointers.
The caller ignores V0; the conservative interface is void(void). Computed
reference absence is not claimed.

Fresh qualification passes **608 executions: 32 cases across original plus
18 new source/profile streams**, connecting the complete original 108-word
`func_150617BC`. Classifier and lookup remain opaque. Three effective controls
reject wrong actor count, flag bit and link bound. Thirteen ordinary-profile
owners preserve all 88 raw neighbors and initialized pools. Public memory
and calls do not establish private-register/access/fault-order equivalence.

Captured indices, subscript/byte addressing, first-loop induction, queue
cursors, named role lifetimes, register hints and explicit equivalent stride
expressions leave ordinary bodies at 101..107 words / frames128..144.
No-unroll retains 102/frame128. The diagnostic no_const_in_reg profile gives
retail's inline 812-byte stride chain and rematerialized table base but also
removes cached mask/queue/bound values retail retains. All five diagnostic
owners are unqualified; no broad normalization is installed.

Fingerprint-qualified read-only compiler observation first proves the
isolated body equal in payload/relocations to the complete current owner.
Normal and traced code, references, extents and pools agree; all owned
compiler processes terminate. The frame is 64 locals +16 outgoing +48 saved
=128 with no spill pool. Optimized ucode already has two rlda, three rldc
and one mpy. These are compiler observations, not recovered retail flags.

One bounded, packet-only Claude review completed through existing
claude.ai/firstParty Pro auth, without account/provider/model changes.
Effective tools=[] / MCP=[] and no tool use were verified. The leading
subscript prediction is rejected by measured 102/frame128 code; naming a
first-phase queue pointer also retains the multiply. Stage separation
motivated the independently validated ucode observation. No conclusion is
accepted merely because it was suggested. There are no further calls for
this unchanged question. Packet SHA-256:
`11a01bd7e68024ba5f8f7b28e1746a3eea5862aee348aed4d082fa0d54086bf7`;
answer SHA-256:
`2c61be2ce2b821d2ce597e0074038bc50850c21407102f84950f964985918aa4`.

Evidence and exact input hashes are retained under
`conker/build/game-actor-linked-flags-150619a8-n129-private` in AUDIT.md,
guest.json, caller-census.json, isolated-ucode/receipt.json,
ucode-summary.json, claude-review.json and resume-checkpoint.json.
Keep the function private until a materially new selective-promotion
explanation exists. Do not normalize frame, saved lifetimes, private array
placement or arithmetic broadly just to force a match. The 90% goal remains
active; this audit is banked with the next independently accepted C match.
