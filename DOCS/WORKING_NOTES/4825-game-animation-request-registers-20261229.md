# Game actor animation selector

[applyActorAnimationRequest](../../conker/src/game/generated_58F80.c#L1891) (func_1502FBE8) now matches all 98 words and 22 relocations directly from C. The selector reads the pending request byte directly and keeps the selected index across the resource call. A request of 255 clears the pending byte and selects index zero. The valid-frame path saves the current frame before resetting the field. Both checks of D_800C35EA read the live mode.

## Verification

After a US build, run `python3 -B scripts/verify-animation-request.py` in WSL. The [verifier](../../scripts/verify-animation-request.py) checks the 64-byte frame, original stack slots, absence of guards, all compiler and fitted bytes and bindings, retail bytes and dispatcher call at ROM offset 0x592A8.

The original [Note 1230](1230-game-complete-actor-animation-selector-byte-match-20261010.md) model expected raw compiler spills at 0x30 and 0x34. That expectation failed after the compiler started using retail offsets 0x34 and 0x38. The private replay used the retail reference for all three bodies and updated the frame and reset mutations to target the current expressions.

All 982 guest cases passed with all 98 instructions reached. Further checks covered 18 alias cases, 456 fault prefixes, 135 rebased cases and 96 dispatcher cases. Each native 32-bit build at -O0 and -O2 passed 34,750 cases and detected three mutations. The production selector also passed 48 cases connected to [applyActorResource](4824-game-actor-resource-registers-20261229.md). Other callbacks were modeled. Hardware gameplay was not tested.

Independent fitting reproduced the entire 38-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
