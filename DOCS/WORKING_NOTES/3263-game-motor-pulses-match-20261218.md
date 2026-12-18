# 3263 - Motor pulses

## Four controller ports

`func_1501905C` calls `void func_1501C1B0(void)` at 0x150190C0. The recovered body in generated_48FD0.c occupies ROM [0x49660, 0x499EC). Each port has a 0x68-byte record in D_800BE760. A failed probe clears its availability byte. A newly detected motor starts stopped with a one-unit on interval and two-unit period.

Forced stops clear the request and motor state. Suppression flags gate pulse processing. An active request advances elapsed time by D_800BE9A4. The timer wraps only when it exceeds the period. Equality with the on interval switches the motor off. The function records the request for the next update and clears the three one-shot flags after all four ports.

## Verification

The 72-byte frame, 227 words and 68 relocation sites match without instruction guards. Five link comparisons passed. All seven other object functions and their pools stayed fixed. The caller, _MakeMotorData, osMotorStart and osMotorStop match retail.

The guest tests compare the original, raw, compact, padded and linked versions over 128 four-port scenarios. Branches skip three duplicated instructions at 0x1501C2C0, 0x1501C3A8 and 0x1501C4B0. Tests verify that no branch targets those copies and cover the remaining 224 instructions. Native 32-bit GCC builds at -O0, -O2 and -O3 reproduced state and SDK call order with modeled motor helpers. Six mutations were caught, including both boundary comparisons.

Production Make reproduced the predicted ELF across 1,455 objects. The comparison preserved 5,947 other function slots and 189,088 protected bytes. The symbol table reordered func_150FAA40, D_800A6B5C and D_800A8B58. Every symbol retained its address. The target size grew from 12 to 908 bytes.

ELF SHA-256 `cebe2403542c17f3aadce0eb80c20f525a7950c22c4946369b5f297ba7fe36d3`. The sibling port references this routine in recomp_scene. No port changes or physical Rumble Pak tests were performed.
