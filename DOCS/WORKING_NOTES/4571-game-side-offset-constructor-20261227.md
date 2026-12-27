# Game side-offset effect constructor

[createSideOffsetEffect](../../conker/src/game/generated_1CC440.c#L210) (func_1519F1C8) now matches all 124 words and 10 relocations directly with the existing IDO profile. The 184-byte frame and byte-sized mode parameter are unchanged. All 51 guards were removed.

Initializing phase and state first, setting kind before style and assigning the mode after the rate restores the register lifetimes. Widening mode at the position query preserves the retail mask when IDO converts it back to the byte parameter. A failed query still leaves the original position bytes untouched.

## Verification

- [The regression](../../scripts/verify-side-offset-constructor.py) compiles the current translation unit and checks the raw and fitted slots against the ELF and US code image. The symbolic comparison covers four paths, all 80 payload bytes and all 28 request bytes, including previously unwritten stack bytes.
- Each of the retail, compiler and fitted streams passed 1,920 guest cases, 512 connected position queries and 80 connected factory cases. All 124 words ran. The oracle checked 795 public access boundaries. Two original callers covering three direct call sites passed 160 cases per stream, including cleanup. The neighboring pair regression passed 384 cases per image and 100 native cases per profile.
- Native 32-bit C passed 240 cases per profile with strict aliasing enabled and disabled at -O0, -O2 and -O3. The harness detected nine mutations. Native checks exclude uninitialized reads. Helper effects are modeled where the original code is not connected. No hardware or gameplay testing was performed.
- All 1,475 production object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. The assembly audit retained 132 entries. All 5,919 linked functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Existing duplicate Make recipe warnings remain.

84,954 guard rows remain across 949 Game, 56 Init and one Debugger function. The compiler-only counts are 4,297 Game, 436 Init and 180 Debugger.
