# 3327 — Camera mode selection

The camera update at 0x1512E8E0 reads the mode from offset 8 of its current record and calls `func_1512FE00` at 0x1512EA28. Its production C body is still a placeholder. Only the mode helper earns credit here.

The 1,352-word caller has 49 direct retail calls into 23 function slots. Of those slots, only `func_1512E140` still differs. Its two calls are at 0x1512F748 and 0x1512FB0C. This count groups interior entry points with their containing slot. Two incoming calls from `func_15122C5C` remain present in production. Two further retail calls from `func_15128CB0` are absent at their original offsets.

Modes 1 through 30 index a 30-entry jump table. Eight unassigned modes use the default exit. The other entries select 21 calls to `func_15123934` and one actor-based update through `func_15128774`. Both providers already match. Mode 1 clears the fourth argument, modes 14 and 16 substitute fixed flags, and modes 21 and 22 set the float at camera offset 0x190 to zero and -30 respectively. Updates to the control flags at 0x84 read the value after the helper returns.

IDO generated all 266 instructions directly from C with a 40-byte frame and no word patches. The final slot includes two alignment words. The Makefile binds the compact read-only data reference to `jtbl_800A376C`. Each of the 30 compiler table entries resolves to its original destination after rebasing. The 120 production bytes match ROM offset 0x24822C. Five pairs of links verified all 24 external relocations. The neighboring camera update retained its original production bytes.

The guest harness executed every retail instruction across 2,048 cases including default modes, signed limits and changes to the control flags inside the mocked helper. Raw and padded runs agreed with retail. Native builds at -O0 and -O2 reproduced all seven trace words per case. The regression suite passed 774 tests. Integrated camera gameplay remains unverified.

The independent prediction, isolated Make and production Make agreed on ELF SHA-256 `fda83db55e69a09c312d05de15a5989977ccdd0af6e98b7531123460228a00e2`. All 5,947 other checked functions and 189,088 protected bytes remained unchanged. The compact object comparison excluded only source-path debug metadata in .mdebug.
