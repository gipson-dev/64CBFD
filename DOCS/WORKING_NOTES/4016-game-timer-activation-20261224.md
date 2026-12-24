# Packed timer activation matches directly in C - 2026-12-24

The dispatcher at 0x150AE0F8 uses the command nibble 0xB to select entry 10 of D_80088420, stored at ROM 0x22CF08. It strips the command bits from the index and passes the request pointer as the second argument. No direct JAL was found.

`func_150A0264` returns zero for an active record. Otherwise it activates the record, clears the running flag, copies the low four bits of the request's second word into the kind and clears the value. Reading the kind before clearing the value preserves an in-place request. Named bitfields reproduce all 27 instructions and both relocations without the 12 register corrections from Note 405. The little-endian GCC layout keeps the status in the first byte, shared with the reset and command handlers.

## Verification

- Run `python3 -B scripts/verify-timer-activation.py` with Unicorn installed. It compares the raw IDO object after relocation with the linked ELF and retail image. Guest checks cover all 10 indices and all 256 status bytes through both the original dispatcher and a direct in-place call, for 5,120 cases.
- The native 32-bit harness checked 81,920 combinations per profile at -O0, -O2 and -O3 with UBSan traps. It also tested reset, activation, starting and ticking together. A deliberately premature counter clear failed the alias check.
- The separate timer update `func_150A019C` retains its two endpoint relocation guards. The unroll-disabled pointer loop emitted 204 bytes for a 200-byte slot and was not installed.
- The private padded object matched production. Make rebuilt the timer owner and reran the mode-8 heading pool check during the camera owner rebuild. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,504 word guards across 1,758 functions and 4,157 guard-free functions (70.28% of 5,915).
