# Queue dispatch matches without guards - 2026-12-24

The 33-word dispatcher in `generated_50D80.c` now indexes a pointer to an array of 12-byte queue records. IDO places the live table address before the byte offset in the unsigned addition at +0x3C. This removes the single guard from [Note 569](569-game-table-record-dispatch-match-20260930.md). The 56-byte frame, saved registers and three relocation sites remain unchanged.

## Verification

Run `python3 -B scripts/verify-queue-dispatch.py` with the US inputs and SDK32 toolchain.

- Exercised both direct calls at 0x150241F0 and 0x150245B4 in 192 sequence cases. An additional 240 cases connected the dispatcher to the original router and both lookup helpers, reaching all 33 dispatcher words. Downstream providers were modeled.
- The SDK32 harness passed 518 cases at each of -O0, -O2 and -O3 with LTO. It alternates the queue pointer between calls, checks all five arguments, and uses a null table for nonpositive counts. Three incorrect variants were rejected. Gameplay was not tested.
- Make compiled generated_50D80.c with its three existing profiles and combined the selected functions into one identical object. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,226 word guards across 1,700 functions and 4,215 guard-free functions (71.26% of 5,915).
