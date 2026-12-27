# Game texture tile builder

[emitTextureTile](../../conker/src/game/generated_215960.c#L1753) (`func_151ED29C`) now emits all 101 words and eight relocation sites directly. This retires all 88 guard rows from [Note 2393](2393-game-texture-tile-display-list-builder-match-20261113.md), including the omitted shift mask.

The byte calculation shares a local with the subsequent height check. Initializing the power-of-two search after loading the width restores register allocation. The four SDK size indices select shifts of 2, 1, 0 and 0 in the linked table. The IDO build uses the MIPS variable shift directly. Portable C keeps an explicit five-bit mask. Tests of other size indices apply only to the mapped guest image.

The byte output can overlap the descriptor, so both dimensions are read again after that store. The format must be read before emitting the pipe sync. Size reads for the two tile commands remain separate so intervening stores can affect the descriptor.

## Verification

- Run `python3 -B scripts/verify-texture-tile.py` after building. It checks the fresh IDO body and relocation bindings against production and the bound bytes against the ELF and US reference at ROM offset 0x21A74C. The historical guest and fault tests both consume the unpatched object in an isolated directory.
- Private and installed runs each passed 7,200 ordinary cases, 10,240 cases across all 256 guest size bytes, 3,024 overlap cases and 96 fault prefixes. The call window at 0x151ED478 passed 288 cases per stream. These checks cover the call window only.
- Native 32-bit checks passed 4,096 cases at each of -O0, -O2 and -O3 with strict aliasing both enabled and disabled. All six negative controls failed as intended, including a late format read. No hardware or gameplay test was run.
- Focused Make preserved the complete 27-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,709 guard rows remain across 1,000 Game, 57 Init and one Debugger function.
