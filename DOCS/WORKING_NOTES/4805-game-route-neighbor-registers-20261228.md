# Game route neighbor registers

[selectRouteNeighbor](../../conker/src/game/generated_B3020.c#L1366) (func_150888A8) checks five adjacent route IDs. An eligible nonzero class outside the requested class takes priority. Otherwise the first eligible class-zero ID wins, followed by the last requested-class ID. The empty result is 255. See [Note 1542](1542-five-neighbor-selector-byte-match-20261018.md) for the byte ABI and table layout.

Initialize selected and fallback together, compare the sentinel first and reuse kind for the first candidate's class. The compiler now emits eight more retail instructions at word indices 10, 30, 31, 47, 50, 54, 66 and 67. This leaves 52 guards across 88 words. Eighteen expected instructions changed with the register allocation. All remaining replacements, both table relocations and the eight-byte frame are unchanged.

## Verification

Run `python3 -B scripts/verify-route-neighbor.py` in WSL after the US build. It checks the current preprocessing and IDO output against the guard offsets, binds the fitted object and compares it with the ELF and prepared image. It checks the direct calls at ROM offsets 0xB4674, 0xB4688, 0xB46D4, 0xB52C4, 0xB52DC, 0xB5F28 and 0xB5F84.

The Note 1542 oracle ran with current compiler, fitted and retail code. All 7,776 category combinations in both modes and 1,280 byte sweeps passed, covering 85 reachable words. The complete 34-word caller at 0x15087DCC passed 144 cases. Other caller sites were checked statically. The 32-bit native harness passed 16,832 cases each at -O0 and -O2 and rejected nine mutations. No gameplay test was performed.

Private fitting preserved the complete 73-function object and ELF. Production Make preserved all 1,475 object hashes, the ELF with 20,292 symbols, map, binary and progress. All 5,919 converted functions match with zero drift. The inventory retained 132 assembly entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
