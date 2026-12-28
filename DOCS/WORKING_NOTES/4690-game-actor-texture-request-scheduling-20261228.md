# Game actor texture request scheduling - 2026-12-28

[consumeActorTextureRequest](../../conker/src/game/generated_142560.c#L473) (func_15116110) now emits 24 of 27 words directly, up from 20. The 40-byte frame and call relocation are unchanged. Three guards rotate independent ANDI instructions at offsets 0x30 through 0x38 so the asset ID mask precedes both texture byte masks.

When the actor has no cached handle, the routine requests a texture record and clears the packed request even if the helper returns zero. The low 15 bits select the asset. The size argument retains the entire arithmetic right shift by 15. Two signed halfword intermediates supply the low bytes for record fields 0x12 and 0x13. Both signed shifts fit their destinations. The local declaration of func_15195FB0 now matches its seven-argument definition in generated_1C2C60.c.

## Verification

- Run `python3 -B scripts/verify-actor-texture-request-scheduling.py` under WSL with Unicorn, the production build and US image. The test compares the target, both callers and the wrapper with the ROM and ELF.
- Raw and linked guest code each passed 6,144 cases across direct entry, func_150C7968 and func_1511A6FC. The real wrapper reads the display list and forwards all seven arguments. Registration and animation update are modeled. The tests check cached handles, zero returns, request clearing, caller writes and stack restoration.
- The SDK32 harness passed 262,144 cases each at -O0, -O2 and -O3. All profiles rejected reducing the size argument to one bit and taking the second byte from the wrong shift. Gameplay and hardware were not tested.
- The other 80 raw functions retained their bytes and relocations versus 5a35f2fa3. All 767 native aliases are distinct. Existing duplicate Make recipes and unrelated native return warnings remain.
- Independent linking and production preserved all 1,475 fitted objects, the ELF including 20,292 symbols, map, binary and progress CSV. All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The 67,108,864-byte US ROM verified against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
