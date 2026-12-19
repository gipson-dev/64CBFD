# Note 3360 - Actor dimensions and subtype dispatch

The fallback in [Note 3359](3359-game-actor-joint-bounds-guarded-match-20261219.md) calls `func_1507C3E0`. At commit `77023d7f`, all 13 direct Game call sites were in byte-exact callers. The routine itself still differs in 312 of 320 slot words. This experiment adds no matching credit.

## Reconstructing the dispatch

Start from the semantic C in [Note 790](790-game-actor-dimension-helper-semantic-recovery-20261003.md). Initialize `scaled` to one at declaration. Keep the five early exits in order. Replace the subtype comparisons with one switch on the unsigned actor ID. Use a separate case for every ID from 0 through 4 and every other explicit ID in the original tests. Preserve the block order, fall through adjacent labels sharing a block and break before the next block. Keep the external float load for subtype 0x36.

IDO 5.3 at the existing O2/g3 settings produced three tables in the same order as retail. All 122 entries agree on the grouping of subtypes. Their code destinations differ.

| Subtypes covered | Retail base | Draft rodata offset | Entries |
| --- | --- | --- | --- |
| 0x75 through 0xBA | 0x8009B4A0 | 0x000 | 70 |
| 0x25 through 0x53 | 0x8009B5B8 | 0x118 | 47 |
| 0 through 4 | 0x8009B674 | 0x1D4 | 5 |

| Destination | Retail word | Draft word |
| --- | --- | --- |
| State-dependent group | 101 | 89 |
| 0x25 and 0x2E | 189 | 175 |
| 0x36 | 196 | 181 |
| 0x9A | 203 | 187 |
| 0xAC | 210 | 194 |
| 0x89 and 0xBA | 217 | 201 |
| 0x53 | 224 | 208 |
| Default | 241 | 224 |

Word indices start at zero relative to the function entry. A uniform address adjustment cannot resolve the different offsets. The draft ran against its own relocated tables in emulator memory. Binding those loads directly to the retail tables would dispatch into the wrong instructions.

## Verification and remaining work

The production control reproduced the current padded slot SHA-256 `d81006ca7298e61f20e168b71d899205a5fbb50c8661aec1abb59a74a3e64cbb`. Retail, the control and the draft agreed on all three output halfwords across 8,192 direct-entry MIPS tests. The fixtures crossed 256 IDs with 32 configurations covering early exits, optional outputs, state flags, scaling and attachment indices. They yielded 106 distinct output triples. Native 32-bit GCC at O0 and O2 reproduced all 49,152 output bytes per run after endian conversion. Changing one case in each table or changing the attachment threshold failed the comparison.

Retail has 317 body words and three trailing zero words. The current C produces 310 body words. The switch produces 291. Both C versions are frameless. Retail saves the return address and f20 in a 160-byte frame, stores the output pointers at sp+0xA4 through sp+0xAC, and initializes sp+0x64 to zero. The retail body contains no direct call. The reason for those saves is unresolved.

The next useful compiler experiment must address that frame and the lifetime of the expanded radius in f20. Check all eight destination indices against retail before using the existing read-only tables. No production source, object, linker configuration, guard or README count changed.

Local experiments are in `conker/build/game-next-function-1507c3e0-n749-private`. Run `switch749.py`, `control749.py` and `tables749.py` under WSL, then `guest749.py` under Windows and `native749.py` under WSL. These depend on local build inputs and prior private test harnesses.
