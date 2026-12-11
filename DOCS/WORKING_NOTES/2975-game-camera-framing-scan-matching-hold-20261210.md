# Camera framing scan matching hold - 2026-12-10

`func_151219D0` remains a production placeholder. Its typed private draft and
caller repair are banked, **uninstalled and uncredited**. The best direct-word
screen is **138 words / frame 24 / 21 direct words**, against the complete
**140-word / frame 24** retail routine. The different lengths and instruction
multisets prevent a closed scheduling normalization. No guards, profiles,
headers, production code, objects or matching counts changed.

Accepted production remains **4,939 / 5,527 (89.36%)**, Game
**4,266 / 4,854 (87.89%)**, zero address drift, 588 different. Init 492/492 and
Debugger 181/181 remain exact. **36 more** matches reach the current 90%
threshold of 4,975. These are the N331 actual recount, freshly protected by
verification of all 14,424 current input hashes and 14,380 frozen copies.

## Original, actual types and caller

- Owner: `conker/src/game/generated_14EE80.c`; original `conker/asm/14EE80.s`.
- VA `151219D0..15121C00`; ROM `14EE80..14F0B0`; 140 words, frame 24.
- Original SHA-256:
  `c279ac733801ef42284639f33364152894d6ba00665fe1d5bfdd231529d13d07`.
- Baseline consumer `3d79f1a0134dcf63940fb4d1918087d34cd4d40b`;
  tools/pin `fba5a200bfecb138a4203d2bf7c340a18d1af8a1`.

The observed API is `void(struct108 *)`. The routine has no calls and saves
F20/F22 at SP+8/SP+16. The actual SDK declares `struct127 D_800CC2D0[26]`,
stride 812, with float X/Y/Z fields at 20/24/28, and signed-byte
`D_8008FD8C`. The six actual `struct108` output fields are `unk2BC`, `unk2C0`,
`unk2C4`, `unk2F8`, `unk2FC`, and `unk300`.

The first pass retains X/Z minima and maxima and sums Y. Retail still compares
the unused minimum X; no hardware/FCSR explanation is claimed. The first
captured signed count supplies the Y divisor. It stores maximum X, midpoint Z
and mean Y plus 150, then reloads the signed count once for a second extent
scan. The depth uses conditional negation, followed by ordered comparisons,
a minimum radius of 300 and a further distance of 100. The final doubled
distance is an addition of the value to itself.

Complete ROM scanning finds one literal JAL, at VA `15128600` / ROM `155AB0`,
in the 80-word `func_15128540`; its result is ignored. No literal pointer word
was found. Computed callers are not excluded. The caller currently has an
implicit target declaration. `caller-owner-v29.json` qualifies a local
`void func_151219D0(struct108 *)` declaration plus an explicit pointer cast:
all 45 raw functions, bindings and pools are unchanged, and the complete
before/after padded owner equals frozen production byte for byte. The repair
stays private with the target; no shared-header fanout was introduced.

## Bounded compiler findings

The original full-owner recipe is O2/g3/mips2/o32. The baseline raw and actual
padded owner reproduce frozen production, with three functions and zero prior
owner guards. The private drafts preserve the two raw neighbors and pools.

| Source shape | Words / frame | Direct words | Decision |
| --- | --- | --- | --- |
| Initial typed draft 4 | 138 / 24 | 19 | Different layout and allocation |
| Explicit endpoint 8 | 137 / 24 | 4 | Extra move and different layout |
| Shared scalar lifetimes 6/7 | 141/140 / 72 | 20/21 | Reject larger frame |
| Direct global count 10..13 | 140 / 24 | 13..14 | Reject third signed count read |
| Compact clamp 17 | 139 / 24 | 10 | Adds a branch; still different |
| Separate coordinate temporaries 33 | 138 / 24 | 21 | Two count reads; private screen |
| Asymmetric endpoint 34/35 | 137 / 24 | 4 | Does not close the match |
| Reused half and register hints 37..40 | 138 / 24 | 16 | No useful improvement |

O1 changes the frame and a neighboring function. O3 changes a neighbor.
O2/no-unroll preserves neighbors but has the same 138/24/19 root result.
No alternate compiler profile is adopted. Diagnostic shape masking does not
establish word equality. The original's initial default copies, one second-pass
table address, clamp rematerialization, register lifetimes and schedule remain
unresolved. A matching length alone is insufficient.

An older auto-decompiled external source was read as a source-shape reference.
It uses incorrect integer coordinate accesses and is not adopted. The private
source uses the actual SDK types instead.

## Review, bank and acceptance boundary

One attempted/completed Claude review used the existing claude.ai/firstParty
Pro route, verified effective tools=[] and MCP=[] and emitted zero tool calls.
Packet SHA-256:
`04e76100f742092d26fe61d5212097e787bae93f97cc1e6c3f76d6f820794980`.
The asymmetric endpoint suggestion was tested and did not improve the result.
Its speculative scheduler explanation and moving an output store were not
accepted. Its description of the address materialization as the only structural
gap was corrected: initial copies and the final constant sequence also differ.
No further review call is available for this question.

The screen is not a guest/native behavioral qualification, a fault-prefix
proof, a full-image candidate audit or production acceptance. Those checks,
source fitting and every adoption gate remain open. No hardware/FCSR or
gameplay claim is made. The next ordinary Game target is `func_150CE200`, the
148-word/frame-80 owner-projection and framebuffer bounds updater in
`generated_FB600`. Its actual factory payload, callback and helper types must
be audited before fitting. N330 and N324 remain private/deferred; the final
27-function inventory stays closed.

Private evidence is at
`conker/build/game-next-function-151219d0-n332-private/`.
`candidate-v33.c` SHA-256:
`f376120c6d49764c686bf134941565e80a92ad8d8e72515407a2a7f6eda6aab4`.
Raw SHA-256:
`9faf24388952776006d7271d6cb17b1ffc906f7801b5a62f088f4e95632344b9`.
The independently read-back `private-camera-screen-v41.zip` has 351 files,
267 unique blobs, SHA-256
`490fbb9e950d27353be13d1036763d5e357dd4e334a85f9f5037390a5581c60d`.
The frozen baseline and all original private artifacts are retained. All 358
dirty sibling-tools states were rehashed and preserved. Root README remains
unchanged; the prior release/build cleanup evidence and frozen host boundary
remain intact. Goal active; no push or pause.
