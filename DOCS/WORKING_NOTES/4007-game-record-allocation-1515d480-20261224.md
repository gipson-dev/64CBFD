# Record allocation matches directly in C - 2026-12-24

Using `count * 0x60` directly for both allocation and clearing restores the 32-byte frame. IDO computes the size once and retains it across the allocation. The C routine preserves the original assumption that the allocator supplies a usable buffer.

## Verification

- Run `python3 -B scripts/verify-record-allocation-1515d480.py` from the repository root. Both call relocations and all 21 instructions match. Pass IDO a path relative to the game directory because it truncates absolute paths containing spaces.
- All eleven direct call windows passed across seven input counts and two stack alignments. The allocator and clear are modeled. The guest checks verify the size, allocation arguments and returned pointer even when the clear clobbers V0.
- The 32-bit native harness checks counts 0 through 256 at -O0, -O2 and -O3 with 16-byte sentinels on both sides of the arena. Both production compiler profiles ran. The main profile disables loop unrolling.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,613 word guards across 1,775 functions and 4,140 guard-free functions.
