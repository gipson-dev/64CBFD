# 3161. Effect descriptor dispatch

On 2026-12-16, `func_1518D1C0` in `generated_1BA1D0.c` replaced a seven-word placeholder. The linked 328-word function matches the US retail image. This brings the file to 53 of 61 exact slots and adds one Game match.

## What the routine does

A null owner returns zero. When replacement is requested, the routine scans two rows of 0x1A0 bytes. It saves the next link in the shared depth-indexed array before releasing records whose owner pointer or owner byte matches. The release may change that saved link. The selector then chooses one of 18 descriptors. Invalid selectors return zero after any requested cleanup.

The selector and value are signed halfwords. The replacement and priority arguments are bytes. The three revised caller files compile to the same objects across 435 functions. The final two parameters remain unused. The allocator `func_1518E3C4` copies twelve bytes, including the unwritten stack bytes at offsets 5 and 11.

## Why the result needs guards

IDO emits 328 words with a 72-byte frame. With the raw switch table bound, 173 words match directly. The ledger adds 156 expected-word checks for this routine. These cover the table binding, row-loop exit and temporary register allocation. The loop relies on `D_800DCE50 + 0x340 == D_800DD190` in this layout. The regression test checks that condition. Words 57 through 327 match under a single rotation of ten temporary registers.

The new 18-entry switch precedes 290 existing entries. Four additional checks keep the previous offsets in `func_1518FDC4` and `func_1519003C`. The file-wide table mapping stays unchanged. All 60 neighboring functions retain their bytes. The private screen checked 15 links across five placements and rejected 160 word changes and eight relocation changes.

## Verification

- Both the isolated and production builds compiled the four affected files. The other 1,454 objects matched the frozen baseline. The map and complete ELF matched the private build. The independently linked assembly reference and the image predicted from the prior ELF agreed without exclusions.
- The ELF changed at 1001 code bytes and 32 metadata bytes. The only symbol size change belongs to this routine. All 5,947 other named functions stayed fixed. The protected data audit covered 189,088 bytes across 720 owners and found zero changes.
- The new `tools.tests.test_game_effect_descriptor_dispatch` covers 3,072 guest cases, nine negative controls, 480 comparisons at 15 caller windows and 144 descriptor transfers to the allocator model. Twelve windows come from exact callers and three use retail code. The tests bound helper effects and do not execute whole callers. Native tests compared initialized fields for 2,016 cases each at `-O0` and `-O2` with UBSan.
- Both current suites passed 368 tests. Two historical suites for character effects and object attachment require missing private qualification directories. They were unavailable and are excluded from that count. Both tools checks passed and 11,426 unchanged shared files were verified. The separate tools checkout was left untouched.
- The PC port's sampled generated source contains empty stubs for the dispatcher and its helpers. Active host build provenance remains unverified. No host build, Release change or gameplay test was performed.

## Checkpoint

The production recount gives **5,125 / 5,527 (92.73%)** overall and **4,452 / 4,854 (91.72%)** in Game. Init remains 492 / 492 and Debugger remains 181 / 181. There is zero address drift. Of 402 remaining differences, 126 more matches reach 95%.

- ELF SHA-256 `912997890847813337c6e9ea1c593aecbb75d0abad1b31fb4761edde1624fb95`
- Private N527 evidence archive SHA-256 `9d7491b79bdbb122ba6a6d1705eb9bae763f07d605125c86c3bd3ee40d84760e`

The separate N526 ribbon renderer draft for `func_15197148` remains private and uncredited. It has the correct 556-word length and 312-byte frame with 442 different words. Resume at the early point copies and camera loads, then check the copy call and loop wrap.
