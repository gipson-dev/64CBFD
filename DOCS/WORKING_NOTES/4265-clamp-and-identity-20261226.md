# Integer clamp and identity filter

## Game

| Function | Name | Words | Guards removed |
| --- | --- | ---: | ---: |
| func_15143DA8 | clampIntegerToBounds | 24 | 9 |
| func_151640C0 | handleIdentityEvent29 | 29 | 9 |

The [integer clamp](319-game-integer-range-clamp-match-20260927.md) reads the input after ordering the bounds. IDO recovers the original argument home, load and register allocation without a volatile pointer or a cached pointer variable. A search of the US image found no literal function pointer or direct JAL to the clamp. Its behavior was tested by direct invocation.

The [identity filter](320-game-category-29-identity-filter-match-20260927.md) uses the existing OwnerIdentityState and callback signature. The source owner is captured before the current owner. Comparing the target tag first in the equality expression restores retail register order. The linked callback at 0x8008B378 is slot one of the table used by func_15163FEC.

## Verification

- `scripts/verify-clamp-and-identity.py` compares the compact instructions and relocations to the production slots and the linked Game code and data to retail. The clamp passed 729 MIPS cases including reversed and equal bounds and signed extremes.
- The filter passed 200 direct MIPS calls, 200 calls via the dispatcher and two short-circuit checks with a null owner. The downstream service was intercepted to verify the call count and object argument. Its side effects are outside this test.
- Native SDK32 checks passed 929 cases per profile at -O0, -O2 and -O3. All 162 neighboring compact functions retained their code and relative relocations. The unrelated pointer assignment warning in game_18D770.c also appeared before these edits.
- Production Make preserved all 1,475 object hashes, ELF, map, binary and progress rows. All 5,919 linked C slots match without drift. The assembly inventory remains 132. The complete 67,108,864-byte US ROM reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The remaining 1,284 guarded functions use 92,696 rows.
