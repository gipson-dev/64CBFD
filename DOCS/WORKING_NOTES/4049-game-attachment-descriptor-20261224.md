# Attachment and descriptor routines match without guards - 2026-12-24

Both routines now index a byte array to give IDO the retail operand order for a single unsigned pointer addition. The direct compiler output matches every word after relocation.

| Function | Direct words | Frame | Guard removed | Previous recovery |
| --- | ---: | ---: | --- | --- |
| `func_150C5BD4` | 40 / 40 | 24 bytes | +0x88 | [Note 1642](1642-attachment-position-guarded-c-match-20261020.md) |
| `func_151A7950` | 80 / 80 | 48 bytes | +0xB0 | [Note 2264](2264-game-descriptor-record-constructor-match-20261111.md) |

The attachment callback keeps the live identity check, matrix fallback and unsigned 64-byte matrix stride. The constructor uses the signed count after the copy to calculate the end pointer. The three endpoint stores still read the count individually.

## Verification

Run `python3 -B scripts/verify-attachment-descriptor.py` with the US inputs, SDK32 compiler and MIPS binutils.

- Attachment tests covered 1,112 guest runs per stream, 56 caller cases across all 79 caller words and 90 cases with the original transform chain. Three native profiles passed 544 inputs each. Nine incorrect variants were detected.
- The descriptor object matched the original assembly bytes and relocation entries. Tests covered 120 guest cases, 193 access fault prefixes, 40 cases with original memcpy and bzero, and 12 cases at each of two call sites. Only the call windows were exercised. The allocator was modeled. Three native profiles passed 60 cases and nine controls each. No gameplay or hardware checks were performed.
- Make rebuilt generated_F2820.c and generated_1D4E00.c once each. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,228 word guards across 1,702 functions and 4,213 guard-free functions (71.23% of 5,915).
