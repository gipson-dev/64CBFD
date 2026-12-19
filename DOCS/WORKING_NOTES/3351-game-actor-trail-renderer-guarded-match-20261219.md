# Note 3351 - Actor trail renderer callback

Selector 11 at `0x8008A2D0` routes the indirect call in `func_15147C4C` to `func_151B6928`. The renderer takes an actor, command cursor and signed 16-bit index. It returns the advanced cursor. Short trails and allocation failure leave it unchanged.

## Match

The selector 10 renderer in [Note 3194](3194-game-trail-renderer-match-20261217.md) differs by ten retail instructions. Selector 11 uses the 28-byte records written by `func_151B65D4`, with opacity at 0x10 and texture coordinate at 0x14. The camera-facing strip has half-width 10 instead of 35.

IDO emitted 483 words and a 256-byte frame. 467 matched directly. Sixteen expected-word guards adjust register allocation. The padder rejected both a wrong word and a wrong relocation at +0x60. All 13 relocations passed seven placements. The other 16 functions retained their code and bindings.

## Verification

The original dispatcher ran 256 cases against retail, raw and guarded MIPS with controlled helper calls. The tests visited 482 instructions. Word 111 is skipped by the branch-likely at +0x16C and the unconditional branch at +0x1B4. Native 32-bit GCC replayed the vertex and display list results at O0, O2 and O3. Eight guest and five native mutations were detected. No live rendering test was performed.

The independent image prediction changes the target slot and symbol size only. It agrees with the isolated and production Make builds on ELF SHA-256 `939c365440ab1dc85a5b4e7cc5f00e4263e8f599c114a75137b1e9ce13a9537e`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,313 / 5,526 (96.15%). Game 4,640 / 4,853 (95.61%).
