# Paired effect emitter - 2026-12-22

func_150FC614 calls func_150FB8C0 at 0x150FC6FC with the actor, alternating side, overdue time, mode, slot and context. This was the last assembly definition in generated_128D70.c. The IDO object contains all 682 words in the 456-byte frame, with 73 original relocation bindings.

The emitter selects a pair of joints by actor ID. It either subtracts the first two transformed points or intersects the linked player's ray with the plane through three points. The main effect uses the resulting direction or projected hit. The state nibble gates the secondary spark and burst. The camera path independently submits the side-specific sprite and event 0x37. The host code sequences the random draws explicitly to preserve IDO argument evaluation order.

## Guard cost and remaining work

The conversion adds 335 expected-word guards. It provides no compiler-only matching credit. The raw object uses a different assignment of t3 through t9. It also reloads the aim flag at word 216 instead of word 252. Moving that independent stack load into the unconditional branch delay slot and moving the final projection store before the branch leaves 309 register-only differences. There are no inserted or omitted words. Recovering the retail schedule and allocation directly remains open.

Tools commit 92d858bb adds tests/test_game_paired_emitter_150fb8c0.py. It checks the original raw word and binding digests, reconstructs the one schedule change and follows temporary register definitions through 678 reachable words. It handles branch-likely annulment, call clobbers and path joins. The four remaining words duplicate delay-slot instructions. Individually mutating every guarded word caused the padder to reject all 335 stale inputs.

## Verification

Both raw and guarded MIPS variants passed 2,048 calls each through the update routine and linked cross-product helper. Controlled actor lookup, transforms, RNG and submissions exercised alternate joints, aim, missing links, masks and optional effects. The 32-bit native harness passed 65,536 cases at each of -O0 and -O2, including null actors and invalid sides. Twelve deliberate mutations trapped. The previous creation, update and event regressions passed again.

The 541-slot inventory now has 343 assembly entries covering 268,232 bytes with 204 frame candidates. Scoped Make ignored the shared Makefile and CSV timestamps and rebuilt the affected source with the updated guard table. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,708 converted functions matched with zero address drift. Of these, 4,001 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
