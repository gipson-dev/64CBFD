# Projectile launch - 2026-12-24

Converted `func_151C0698` in `conker/src/game/generated_1ED0F0.c`. Both action callers now use ProjectileExclusions, a count followed by three actor pointers. The calls at 0x150701A0 and 0x150704CC pass one and three exclusions respectively. The latter can select a partner for aiming. Declaring mode as s32 preserves both caller objects. Only its low byte reaches the projectile. No aligned Game data references were found in the slot.

The launch routine chooses a muzzle origin, traces from an optional alternate aim point, builds a 124-byte descriptor and copies a 208-byte payload on success. Allocation failure can still produce muzzle effects. Keep the two groups of IDO random draws in duration, opacity and size order. Another compiler may evaluate the nested arguments differently.

## Linked effect return

Note 3677 previously described func_151B8668 as void. The call at 0x151C0E54 stores v0 at payload +0x8C for cleanup by func_151C1570. The wrapper now returns func_15134908's pointer directly. Its 35 instructions still match without guards.

## Verification

- Run `python3 -B scripts/verify-151c0698-projectile.py` with IDO and Unicorn. All 768 unpatched comparisons passed, 256 direct and 256 through each original action caller. The test runs the actual trace retry logic and linked coordinate wrapper with controlled collision, allocation, transform, sound and effect helpers. It compares the descriptor, payload, helper arguments and final shot memory. Trace rejection, allocation failure and success were observed.
- A private 32-bit native harness exercised the alternate aim, failed trace, failed allocation and optional link at -O0 and -O2. It caught flag and threshold mutations. No host-port or gameplay acceptance claim.
- IDO emitted 665 words with 66 relocations and a 776-byte frame. The 143 guards align branch scheduling, floating constants, temporaries and stack offsets. Six insertions and two omissions restore the 669-word slot. All 32 call sites retain their target helpers.
- Make compiled the three affected units with the updated shared type. All 1,475 object hashes, map, ELF, binary and 189,088 protected bytes were unchanged. All 5,911 converted functions match after linking. There are 96,512 guard rows and 4,111 guard-free C functions.
- The complete 67,108,864-byte US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. The original 541 slots now include 140 remaining assembly routines occupying 86,128 bytes.

Four Game frames remain for ABI review. Check func_1510E950 next, starting with the three direct calls from func_1510E7A4, func_1510E82C and func_1510E8BC.
