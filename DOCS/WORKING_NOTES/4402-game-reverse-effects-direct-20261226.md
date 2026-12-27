# Direct matches for the reversed-velocity effect constructors

The callback wrappers at 0x151AF338 and 0x151B50A4 each pass a position, three velocity components and the selector byte from offset 12. Their constructors reverse the incoming velocity and draw the variant before four more random samples. The two distinct tables remain separate.

| Native alias | Entry | Scale symbol | Direct words | Guards removed |
| --- | --- | --- | ---: | ---: |
| spawnReverseVelocityEffectA | func_151AF388 | D_800A9DD4 | 82 | 10 |
| spawnReverseVelocityEffectB | func_151B50F4 | D_800AA3E8 | 82 | 10 |

Both 112-byte frames now place the variant byte at 0x5F. Declaring it immediately after the velocity array and placing the second float sample last preserves the other stack slots. Isolating the 0.13000001f literal under IDO restores the opening load schedule. The build checks its bytes and both relocation offsets (4 and 16). Native builds retain the mapped variables. The second slot includes one trailing alignment word outside the 82-word function.

## Verification

Run python3 -B scripts/verify-game-reverse-effects.py under WSL. Both compiler outputs match the padded functions after binding their literal symbols. The linked bodies and caller windows match retail. Each constructor passed 416 guest cases covering all 82 instructions and 416 wrapper cases. The native fixtures passed 416 cases at each of -O0, -O2 and -O3 under UBSan and rejected 12 mutations per profile. The reused fixtures model the helpers and test the call windows. They do not cover complete callers or live gameplay.

## Production checks

The private and production padded objects matched both original objects byte for byte. The combined independent link and production ELF matched the baseline byte for byte. All 1,475 production object hashes, the map, decompressed image and progress CSV remained unchanged. Existing duplicate Make recipes remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,469 remaining guards cover 1,095 Game, 57 Init and one Debugger function.
