# Owner switch tables match without guards - 2026-12-24

The classifier `func_1514CA80` uses four contiguous tables at `jtbl_800A59AC`. IDO already emits the correct offsets of 0, 0x2EC, 0x3C4 and 0x410. The ten-entry table for `func_1514EA1C` starts at 0x800A5E20, leaving a 60-byte gap after the classifier tables. Compiling the mode dispatcher in [owner_mode.c](../../conker/src/game/owner_mode.c) gives it an independent section base. Both functions stay in the same retail object. Eight classifier guards and one mode guard were removed.

## Verification

- [verify-owner-switches.py](../../scripts/verify-owner-switches.py) checks 439 classifier words, 84 dispatcher words, table bindings and signed carry across rebases. The private compact objects supplied all 280 compiler jump targets. Each matched the linked ELF and US image after relocation. The guest models passed 14,130 classifier and 720 mode cases on both private and production output.
- Both bodies matched the source used by the native tests. The classifier passed 207,314 cases per profile and the mode harness passed. These are model and native checks only.
- Make ran two IDO compiles. All other compact function bodies and relocations in the owner unit stayed unchanged. All 1,475 production objects were audited. The rebuilt object matched the private prediction. The entire ELF, map, extracted binaries and progress files remained byte-identical. All 189,088 protected Game data bytes passed the layout audit. The subsequent Make dry run was current.
- The original 541-slot inventory still has 136 assembly slots. All 5,915 linked C functions match. The complete 67,108,864-byte US ROM matched directly and by SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,015 word guards across 1,661 functions.
