# Owner swap callbacks match directly in C - 2026-12-24

Event 0x2D exchanges a selected word and its companion identity byte. Each callback takes the same three arguments as before. Typed views of the payload and record let IDO compare the second word in retail operand order, removing one branch guard per function. The first match wins when both candidates have the same word.

| Callback | Registry ROM offset | Record word | Identity | Instructions | Alignment words |
| --- | --- | --- | --- | --- | --- |
| func_1510A870 | 0x22F400 | 0x28 | 0x2C | 23 | 0 |
| func_1510A8CC | 0x22F408 | 0x28 | 0x2C | 23 | 2 |
| func_1518A360 | 0x22EB18 | 0x188 | 0x18D | 23 | 1 |
| func_150E2FC0 | 0x2301C0 | 0xDC | 0xDA | 23 | 1 |

## Verification

Run `python3 -B scripts/verify-owner-swap.py` against the current sources.

- Raw IDO produced all 92 instructions without relocations. Each slot including alignment matched the linked ELF and extracted US image. Each entry has one literal pointer and no direct JAL in that image. The tests call the handlers directly. Gameplay dispatch remains unobserved.
- The 1,152 MIPS cases include overlapping payloads, high argument bits and equal candidate words. The 12,288 native cases cover every byte event and four match combinations at -O0, -O2 and -O3 under 32-bit UBSan.
- All three private padded objects matched production. Make rebuilt all three units and the separate 10EF60 wrappers. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,428 word guards across 1,742 functions and 4,173 guard-free functions (70.55% of 5,915).
