# Four-handler effect reset matches directly - 2026-12-24

The effect reset in `func_151C9ED4` now emits all 25 words without the four frame corrections described in [Note 353](353-game-four-handler-event-broadcast-match-20260927.md). The entry at `func_151C9BA0` passes the owner to this routine before looking up the attached actor.

The reset shares one writable pointer word with four receivers, all using selector 0x21. The definitions of `func_15160274`, `func_151A561C` and `func_151494E0` take an s32 address. The second receiver, `func_1515572C`, takes a pointer. Expressing the common address as a 32-bit word at each call and converting it back for the second receiver lets IDO retain the address in s0. A separate address local produced a 48-byte frame. The direct version uses the original 40-byte frame with the record at sp+0x24. The casts depend on the N64 pointer width.

## Verification

Run `python3 -B scripts/verify-effect-reset-broadcast.py` in the US build environment with Unicorn.

- The test binds four call and two data relocations from a fresh IDO compilation and checks the complete 100-byte retail range at file offset 0x1F7384. No guards remain on this function.
- The 192 guest cases start at the retail caller and stop on return to 0x151C9BBC. The four receiver stubs vary which handlers modify the shared pointer, overwrite temporary registers and change the global flag. The test checks the order, selector, stack address, owner restoration and final byte clear at D_8008CD00 with adjacent bytes intact. It does not execute the full receiver bodies or the remaining caller.
- Each of -O0, -O2 and -O3 passed 32 native 32-bit UBSan cases covering all write combinations with a null or present owner.
- The compact object preserved symbols and relocations. The full 46-function padded object matched production. Make rebuilt one owner and preserved all 1,475 object hashes, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes. A follow-up dry run was current.
- The 541 original inventory slots still include 136 assembly slots. All 5,915 linked C functions match. The full 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,731 word guards across 1,792 functions and 4,123 guard-free functions.
