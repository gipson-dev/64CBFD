# Bone command writers and float pool - 2026-12-22

## Final two assembly entries in generated_61490.c

Both routines return the output cursor advanced by eight bytes. The only direct caller is func_15033FE0. Its type 0x8A path calls func_15034420 at 0x15034128. Types 0x28 and 0x77 call func_150344A0 at 0x150340EC. No absolute pointers to either entry were found in the extracted image.

- func_15034420 converts a signed 32-bit mounted gun rotation to a signed halfword. Shifting the narrowed angle by four and subtracting that share from the original halfword recovers the register choices for bone commands 0 and 24. All 32 words match after four relocations.
- func_150344A0 uses the signed halfword at actor offset 0x2E6 and the negated signed halfword at 0x2E4 for commands 18 and 14. Negation precedes the float conversion. All 39 words match after four relocations.

## One guard removed

The three scale expressions use 65,536 units per turn and divisors 360, 3,600 and 18,000. IDO emits the exact float words at pool offsets 0x94, 0x98 and 0x9C. The second jump table now starts at 0xA0 without the translation guard at func_1503453C + 0x84. All 37 first-table and five second-table destinations were checked against the extracted image after applying the existing four-byte text padding before the second dispatcher. The slice now builds from C alone. Its 52 guards in func_150341BC and 18 in func_15034728 remain.

## Verification against 8d5d3b1b

The linked dispatcher passed 3,072 MIPS cases over four actor slots and all three type routes. Native 32-bit tests exercised both writers across 65,536 signed inputs at two optimization levels, for 262,144 calls. All 16 mutations failed. The earlier conditional writer and actor regression suites also passed.

Of 1,475 production objects only generated_61490 changed. The padded text differs in three load addends, with six relocation records now based on jtbl_80097C80_game. The 719 compiler invocations preserved the linker map and all 189,088 protected bytes. The ELF changed only in .symtab and .strtab. Six entries changed position, with all 20,299 records identical after sorting by name, value, size, info, visibility and section. Every other byte matched the baseline. The new ELF SHA-256 is 426f5bd390d83535d3c211106d9aa8d4bb9744ea22be175ecaf2df7498d421f5. Only two language tags changed in the Game and aggregate reports. The linked recount reached 5,592/5,592 with zero drift. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host build or gameplay claim.
