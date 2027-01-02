# Linked actor transform

[Note 2279](2279-game-linked-actor-transform-match-20261111.md) qualified
func_15102D90 with 64 guard rows and one inserted word. The constructor
copies an ActorLink12FDD0 at offset 0x110. Reusing that type in the owner
keeps the input vectors relative to the owner and the output pair relative
to the link. Comparing the actor identity first restores the load registers.

Only this function uses -Wab,-noxbb, selected as compile index 1. IDO
now emits the 80-byte frame and all 74 words. The three calls keep
their original relocations at words 40, 52 and 63. The 17 remaining
guards cover vector setup and branches between words 18 and 39.
The 47 removed rows all modified code. One private trial saved another
row by placing the second input and both outputs on one line. Keep
each pair together while investigating the underlying instruction order.

## Checks

Run `python3 -B scripts/verify-linked-actor-transform.py` in the WSL
build environment. It compiles the installed source using the Make profile,
checks the raw and fitted words and linked US slot, then runs the original
oracles with the temporary object. The historical reports always set
source_installed to false for temporary objects.

- 2,048 guest cases covered 72/74 retail words. The caller window at
  0x1513D038 passed 4,096 cases. The three helpers were modeled.
- A private SDK32 fixture used the shared link layout with offset checks
  for the actor and outputs. UBSan at -O0, -O2 and -O3 passed 2,048 cases
  and nine negative controls per profile on aligned, disjoint inputs.
- The private object, ELF and binary matched production. Private map
  differences were limited to paths. Targeted Make preserved all 1,475
  object hashes, ELF, map, binary and progress CSV. All 5,919 linked
  routines matched. The complete US ROM retained SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5434-private.
