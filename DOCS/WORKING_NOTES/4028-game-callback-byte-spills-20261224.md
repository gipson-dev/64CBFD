# Packet and owner callbacks match directly in C - 2026-12-24

Two Game routines now save and reload unsigned byte flags directly. Each previously needed two word guards.

- `func_1515BAE0` matches 68 words after nine relocations. Declare the signed word callback index before the byte completion flag. Assign the packet result directly to the byte so that 0x100 becomes zero and 0x101 becomes one.
- `func_151A4ECC` matches 44 words after one relocation. The byte flag and `!failed` together recover the spill and reload at SP+0x1B. This supersedes the guarded implementation in [Note 1689](1689-linked-owner-retirement-match-20261024.md).

## Verification

Run `python3 -B scripts/verify-callback-byte-spills.py` against the current sources. The earlier qualification tools describe historical guarded snapshots and expect their original source forms and guard counts.

- Both raw bodies match the linked ELF and retail bytes after relocation. Neither has a direct Game JAL. The packet descriptor at 0x23131C points to the first routine. The second occupies index 10 in the 98-entry update table.
- Packet checks covered all words in 264 modeled guest cases. Three UBSan native profiles each ran 256 cases. Widening the byte result incorrectly was detected.
- The link checks covered all words in 8,192 modeled cases plus 48 alias and helper mutation cases. All 45 parent words ran across 216 connected cases. Three 32-bit UBSan profiles each ran 65,536 cases with eleven negative controls. External helper results were modeled.
- Both private padded objects matched production. Make rebuilt both affected units. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,432 word guards across 1,746 functions and 4,169 guard-free functions (70.48% of 5,915).
