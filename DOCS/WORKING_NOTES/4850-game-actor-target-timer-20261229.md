# Game actor target timer

[updateActorTargetTimer](../../conker/src/game/generated_B3020.c#L3546) (func_1508D850) now matches the US function at ROM 0xBAD00 through 0xBAECC exclusive directly from C. All 115 words, the 80-byte frame and 16 relocation sites match before fitting. This retires every row in the [previous recipe](1593-actor-target-timer-complete-match-20261019.md).

## Source and script result

A signed local holds the distance-class threshold. Direct indexing keeps the original timer array across the notification call. Testing the eligibility mask with the context word first restores the retail instruction schedule. The code still reads the target again after publishing its low byte because that write can overlap the target slot.

The negative-target path returns zero. Other paths fall through in C. The MIPS script dispatcher observes the residual V0 and stores it at 0x800D3848, then publishes the result address at 0x800D384C. On the RNG path that value is the low 16 bits of the updated seed. Forcing a zero return broke the seeded control. Native code must not depend on the fallthrough value. The native harness checks side effects only.

## Verification

Run `python3 -B scripts/verify-actor-target-timer.py` in WSL after building US. It recompiles the owner, rejects any remaining timer guard and compares the raw and fitted payloads and bindings with the linked and prepared US code.

- All 115 instructions were reached in 316 guest comparisons over 158 fixtures and two stack phases. The tests checked 105 interrupted accesses and 32 more with the notification wrapper. The downstream script provider is modeled.
- The connected RNG passed 50 fixtures. Twenty returning caller runs and 24 script-dispatch cases checked the argument and stored result, including two real RNG seeds. Five additional guest cases cover wide target indices and MIPS shift counts.
- Native 32-bit runs passed 158 fixtures each at O0, O2 and O2 with UBSan. The harness rejected five controls. Neither live gameplay nor hardware exception behavior was tested.

The private build reproduced the complete 73-function object and ELF. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions match without drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
