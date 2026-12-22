# Paired fade builder - 2026-12-22

func_151CB5FC builds two pairs of sprites for the marker crossfade in [Note 3742](3742-game-marker-crossfade-20261222.md). The two calls at 0x151C9D88 and 0x151C9E98 select modes 1 and 2. Both pass a signed index and a fifth argument on the stack. Index -1 clears flag 4.

Each side starts with resource 123 visible and 124 transparent. The builder sends both to update slot 5 and copies the shared 88-byte MarkerFade151CB970 state to offset 0x70 only on success. An allocation failure leaves subsequent submissions independent.

All 199 words and 14 relocations match directly with a 232-byte frame and no guards. The 3,072 MIPS cases covered direct entry and both callers, four owner slots, all 16 allocation masks and 16 input combinations. Tests ran the linked submission routine with controlled allocation and copy hooks, comparing the full destination buffers and surrounding bytes. Native 32-bit checks passed 65,536 cases each at -O0 and -O2. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,687 converted functions matched with zero address drift. Of these, 3,981 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
