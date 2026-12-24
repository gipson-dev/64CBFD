# Owner matrix callback matches directly in C - 2026-12-24

func_15108D24 reads the signed state offset through a typed owner prefix and computes the address using the SDK size_t. It captures that state before rotation, reads the height after rotation, scales the nine basis elements and indexes the output as Mtx records using the live page byte. The compiler now emits the seven previously guarded register choices described in [Note 1913](1913-owner-matrix-scale-callback-match-20261031.md).

## Verification

Run `python3 -B scripts/verify-matrix-scale.py`.

- All 59 relocated instructions match the ELF and US image. The stack frame is 96 bytes. Exactly seven compact words changed. All 11 symbols and 77 relocation sites are unchanged, as is the complete padded object.
- The original dispatcher func_1513B83C selects the callback through slot 1 at ROM 0x22E6EC. The 360 dispatcher cases used simulated rotation and conversion. Another 384 cases used the original 116-word converter with four rounding modes and simulated rotation.
- The extracted C passed 24,576 UBSan cases across 32-bit and 64-bit builds at three optimization levels. The harness uses the compiler's size type and controlled rotation and conversion helpers. It covers all page bytes, four offsets, and independent changes to the saved state offset and live page. This does not establish gameplay or host-port behavior.
- Both verify-table-value.py and verify-record-command.py passed again. Make rebuilt generated_135D00.c once. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,254 word guards across 1,707 functions and 4,208 guard-free functions (71.14% of 5,915).
