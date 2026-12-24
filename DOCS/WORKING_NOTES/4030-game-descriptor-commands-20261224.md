# Descriptor command handlers match directly in C - 2026-12-24

Four Game handlers process command zero and swap descriptor pairs for command 0x2D. Reading the two compared words directly lets IDO put the second event word first in the branch at +0x84. This removes one guard per handler. Each body matches 42 words with a 24-byte frame and one helper relocation.

| Handler | Caller | Registration or direct call ROM offset | State |
| --- | --- | --- | --- |
| func_150F07E4 | func_151A8A20 | 0x234428 | pointer at +0x60 |
| func_151A8A78 | func_151A8A20 | 0x23442C | pointer at +0x60 |
| func_151A4CE0 | func_15147D1C | 0x22EE70 | pointer at +0x98 |
| func_151BC5A4 | func_15134C98 | JAL at 0x16216C | inline at +0x40 |

## Verification

Run `python3 -B scripts/verify-descriptor-commands.py` against the current sources. It reuses the earlier semantic models and native harnesses without the old snapshots' guard assumptions.

- All 168 relocated instructions match the retail image and linked ELF. The 4,096 guest cases covered all commands and four relationships per command. Each handler reached 41 words. A duplicate load at +0x80 is skipped on the normal path.
- The 640 connected caller cases and 192 helper cases visited all words in each caller and helper. Lower release providers and unrelated callbacks were modeled. No gameplay session was run.
- The four 32-bit native harnesses ran the current C callers at -O0, -O2 and -O3 under UBSan. Each rejected a wrong reverse companion byte at -O2.
- All four private padded objects matched production. Make rebuilt the four affected units. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,424 word guards across 1,738 functions and 4,177 guard-free functions (70.62% of 5,915).
