# 3236 - Burst parent and children

Recovered `func_15177F90` in `generated_1A5440.c`. The routine creates a type 0x3A parent even when the child count is zero. It stores either a source pointer and sentinel or packed coordinates. Each type 0x3B child consumes four integer random draws for its angle, radius, height and lifetime. Failed allocation stops the loop without removing earlier children.

## Match evidence

- IDO emits all 182 words and the 240-byte frame directly. Keeping the Y origin in a separate local and guarding the do-while loop preserved register allocation. No word guards or compiler profile changes were needed. All eleven relocation sites, ten link checks and ten unchanged neighbors passed.
- Three call sites are present in the exact `func_1509DD50` and `func_15183290` bodies. The fourth at 0x15026D08 belongs to the unfinished `func_150265CC`. The two calls in `generated_1B0740.c` pass byte-sized count and variant values through an existing wider declaration. The recovered callee masks both arguments. This verifies the N64 calling convention at those sites. A future shared header should reconcile the separate source declarations.
- Each 56-byte copy includes 13 bytes inherited from stack storage. The MIPS harness seeded those bytes and verified their preservation. The native harness checks the initialized fields, leaving the inherited values unspecified. No deterministic values were assigned to the retained ranges.
- Across 128 MIPS simulations with modeled helpers, retail, raw, compact, padded and linked code agreed. The tests included a 255-child burst and failures on parent and child allocations. They reached 179 instructions. Words 117 through 119 handle a negative conversion input, which cannot occur after masking to 16 bits. Native 32-bit C passed at -O0, -O2 and -O3 and detected six mutations.
- Private and production Make agreed with the predicted ELF across 1,455 objects. All 5,947 other functions and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `b2f96c25e804454c43b3129baeb8d80c67fd5119f74713eee767b4010797d79e`.
- The sibling port already registers this address and 0x2D8-byte slot in its generated overlay. No port changes or hardware or gameplay tests were made.

The recount gives 5,200 / 5,527 overall (94.08%) and 4,527 / 4,854 Game (93.26%). Another 51 matches reach 5,251.
