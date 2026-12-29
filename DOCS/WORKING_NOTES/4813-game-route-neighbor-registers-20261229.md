# Game route neighbor registers

[selectRouteNeighbor](../../conker/src/game/generated_B3020.c#L1366) (func_150888A8) checks five adjacent route IDs. An eligible nonzero class outside the requested class takes priority. Otherwise the first eligible class-zero ID wins, followed by the last requested-class ID. The empty result is 255. See [Note 1542](1542-five-neighbor-selector-byte-match-20261018.md) for the byte ABI and table layout.

The [previous pass](4805-game-route-neighbor-registers-20261228.md) left 52 guards. The loop now keeps the current ID as a byte and reads the second candidate's class directly. Both the initial lookup and loop cursor use the same table base expression. Nine more words match directly at indices 37, 39, 43, 44, 46, 49, 52, 72 and 82. This leaves 43 guards across 88 words. Thirty-six expected words changed. Remaining replacements, both table relocations and the eight-byte frame are unchanged.

Three of those guards now replace a byte mask with the retail register copy at indices 38, 58 and 78. The input is always 255 or a candidate masked with 255, so the mask cannot change its value. The verifier checks these exact opcode pairs. All other guarded instructions retain the retail opcode.

## Verification

Run `python3 -B scripts/verify-route-neighbor.py` in WSL after the US build. It checks the current preprocessing and IDO output against the guard offsets, binds the fitted object and compares it with the ELF and prepared image. It checks the direct calls at ROM offsets 0xB4674, 0xB4688, 0xB46D4, 0xB52C4, 0xB52DC, 0xB5F28 and 0xB5F84.

The Note 1542 oracle ran privately with the second-class mutation pattern updated for the direct field access. It ran with current compiler, fitted and retail code. All 7,776 category combinations in both modes and 1,280 byte sweeps passed, covering 85 reachable words. The complete 34-word caller at 0x15087DCC passed 144 cases. Other caller sites were checked statically. The 32-bit native harness passed 16,832 cases each at -O0 and -O2 and rejected nine mutations. No gameplay test was performed.

Private fitting preserved the complete 73-function object and ELF. Production Make preserved all 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. All 5,919 converted functions match with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
