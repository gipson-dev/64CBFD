# Actor fragment effects - 2026-12-24

Converted `func_150D5A6C` in `conker/src/game/generated_1028F0.c`. Two actor update calls at 0x150501DC and 0x150504D4 and script command 32 at 0x1509D760 pass selector 255 and context 1. Added the missing declaration in generated_C9EC0.c. No aligned Game data pointers into this routine were found.

The routine emits three common pieces and then actor-specific pieces beginning at table index two. It flips a usable triangle normal against motion. On a miss or degenerate triangle it uses reverse motion, or an upward normal when stationary. The hit flag still controls the camera-dependent surface effect. Preserve the order of random draws and the original unwritten descriptor padding.

## Verification

- Run `python3 -B scripts/verify-150d5a6c-fragments.py` with Unicorn and IDO. All 288 comparisons passed before patching, half through command 32. The test uses retail geometry, controlled collision and random helpers, and compares event order, actor state and 124 bytes per fragment. Both actor update call instructions were checked statically.
- Private 32-bit native stationary tests passed at -O0 and -O2. Both caught changes to the flags and lifetime modulus.
- Raw IDO produced 583 words, a 448-byte frame and 93 relocations. The 48 guard rows cover motion and zero scheduling, branch layout, output pointer versus speed constant allocation, and loop registers and spills. Two insertions balance two omissions. The adjacent glow routine retains its paired compiler profile.
- Make compiled the owner twice and caller once. All 1,475 objects, ELF, map, binary and 189,088 protected bytes stayed identical. All 5,909 converted functions match after linking. There are 96,098 guard rows and 4,111 guard-free C functions.
- The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. All 541 original slots were audited. The 142 remaining assembly routines occupy 91,448 bytes.

Six frames remain for caller and ABI review. Resolve the six interior references before converting func_151D3480. No host-port change or gameplay acceptance claim.
