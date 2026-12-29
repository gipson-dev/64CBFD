# Game actor input movement

[updateActorInputMovement](../../conker/src/game/generated_11FF10.c#L371) (func_150F34F4) now emits 945 of 959 words directly. Truncating the turn delta to a signed halfword before subtraction preserves the low 16 bits of the heading on IDO. The pitch update reads the signed controller Y byte directly. The record scan initializes its own index. These changes remove 120 modifying rows without adding any new offsets.

The remaining 12 register differences exchange t0 and t1 for the table base and 0x32C stride. Words 745 and 746 load independent address halves in reverse order. All 167 raw relocation sites retain their original bindings.

## Verification

After a US build, run `python3 -B scripts/verify-actor-input-movement.py` in WSL. The [verifier](../../scripts/verify-actor-input-movement.py) checks each guard against compiler and fitted words and bindings, the linked and retail body, and callback 0x80086068 (ROM 0x22AB28).

The private movement recovery replay compared raw and retail code with the model for 2,496 cases covering 947 words, all stick bytes, cooldowns, actor aliases and nine provider mutations. Two independent text rebases passed 12 additional cases. The fitted body equals retail. Native 32-bit UBSan tests passed 130 cases each at -O0 and -O2 with eight negative controls rejected. The private driver used current provider prototypes for func_15052590, func_1505A3A8 and func_15073FA0. These tests model external calls and exclude hardware floating-point exceptions and live gameplay.

Independent fitting reproduced the entire 12-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
