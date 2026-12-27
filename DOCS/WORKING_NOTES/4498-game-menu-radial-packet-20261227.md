# Game menu radial packet

[emitMenuRadialPacket](../../conker/src/game/generated_E4070.c#L1010) (func_150B879C) builds the descriptor selected by radial dispatcher entry 25. The callback captures the bonus before the random draws, then copies it only when allocation succeeds.

Moving the allocation pointer declaration before the packet restores the packet base at sp+0x30 in the 168-byte frame. The private compiler comparison isolated 42 stack displacements, all reduced by four bytes, with unchanged relocation bindings. This retires 35 of the 54 guards from [Note 2541](2541-game-menu-radial-callback-guarded-byte-match-20261118.md). Seven stores still use different registers. The 19 remaining rows cover words 106 through 123 and word 125, including the height load and flag combination. The 142 instructions and three alignment words retain their original layout.

## Verification

Run `python3 -B scripts/verify-menu-radial-packet.py` from the repository root after building. The test compares raw, retail and independently padded code. All three now use retail pointer offsets. Applying the old four-byte correction a second time failed the nested factory argument check.

- 3,072 guest cases reached all 142 callback words. The 195 dispatcher cases checked all 15 incoming arguments. The 80 connected factory cases used the original factory, helper and memcpy with allocation modeled.
- Native 32-bit builds at -O0, -O2 and -O3 each passed 8,192 cases and rejected 17 mutations.
- The full 21-function object including the jump table stayed identical. Focused Make preserved all 1,475 production object hashes, the ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. No live gameplay was tested.
- All 5,919 linked C functions match without drift. The audit retained 132 assembly slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,776 guard rows remain across 1,016 Game, 57 Init and one Debugger function.
