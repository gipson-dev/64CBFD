# Owner mask effect

Game `createOwnerMaskEffect` (`func_151B9F00`) emits all 97 words and eight relocations directly from C. This retires all 25 rows from [Note 2620](2620-game-owner-mask-effect-guarded-byte-match-20261121.md).

Scoping the owner index to the player mask selection keeps the opening stores in retail order. The typed effect header names the signed payload offset at 0x50 and restores the operand order for the destination address. On successful creation the function copies the eight-byte owner and identity prefix to the variable tail.

## Verification

- `python3 -B scripts/verify-owner-mask-effect.py` compares raw, padded and linked code with 388 bytes at ROM 0x1E73B0. The guest checks passed 3,331 cases per stream, all 96 reachable words and 97 fault prefixes. The complete 93-word caller `func_1514F194` passed 384 cases per stream and three negative controls.
- Native 32-bit checks passed 3,840 cases and six negative controls each at -O0, -O2 and -O3. The fixture uses the current SDK size_t declaration for its instrumented copy. Native checks cover defined owner and identity fields. Guest traces also cover the copied padding.
- The historical caller census applies a Game ROM mapping to Init memcpy. The verifier uses that census for calls and pointers only. It checks the 44-byte Init copy routine separately at ROM 0x22EC0 and the 440-byte Game factory at its Game offset. Both match. The execution tests model helper behavior.
- The production build preserved all 1,475 object hashes, ELF, map, binary and progress rows. The six existing IDO pointer/integer warnings elsewhere in the owner were identical after normalizing line numbers. All 5,919 linked C functions match with zero drift and 132 assembly slots remain. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,986 of 5,246 direct matches (75.98%). Overall, 4,588 of 5,919 match directly (77.51%). The 1,331 guarded functions use 93,330 rows.
