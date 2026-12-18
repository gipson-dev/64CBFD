# 3240 - Attachment effect

Recovered `func_151C5280` in `generated_1F2730.c`. The direct caller `func_150701C4` loads the actor from 0x800D154C, passes priority 255 and sets mode 1 in the call delay slot.

A missing actor returns immediately. The routine scales the forward vector by 0.001. When the actor has model data it looks up descriptor 0x46 and transforms two attachment points. Either lookup or transformation failure returns early. Success triggers a position effect and sometimes a second effect. Without model data the endpoints are offsets from the actor's position raised by 106 units. Separate floating-point draws preserve the order of the final effect parameters.

## Match evidence

- IDO emits 194 words with 150 direct matches. The 44 expected-word guards change stack offsets only. The 232-byte frame becomes 224 bytes. Upper locals and incoming parameters shift by eight bytes. Two samples move from offsets 176 and 172 to offsets 136 and 140 after the pointer arrays are dead. No register, opcode, branch, relocation, saved register slot or outgoing argument changes.
- The descriptor lookup returns an address in a signed 32-bit integer. The corrected declaration matches its C definition, with an explicit pointer conversion at the call site. Raw and processed payloads and constant pools were unchanged after this correction. The private and production builds were repeated.
- The caller and all eight distinct helpers match their retail slots. All 20 relocation sites and five pairs of links passed. The seven other functions retained their code and relocations.
- Across 128 cases the MIPS simulations of raw, processed, padded, linked and retail code agreed with modeled helpers. The tests reached 193 instructions. Word 71 is bypassed by the unconditional branch or the branch-likely transfer that sets the same constant in its delay slot. Native 32-bit execution at -O0, -O2 and -O3 verified the calls, transformed vectors, random draws and 27 final arguments, and detected six mutations.
- Make agreed with the predicted ELF across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `770df28e638a49cde887118b5d1ffc0d9ee18e0e6a919a2a709f9e06fb86e67b`.
- The sibling port already registers the 0x308-byte overlay slot. No port changes or gameplay or hardware tests were made.

The recount gives 5,204 / 5,527 overall (94.16%) and 4,531 / 4,854 Game (93.35%). Another 47 matches reach 5,251.
