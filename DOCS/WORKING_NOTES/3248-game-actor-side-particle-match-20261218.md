# 3248 - Actor side particle

Recovered `func_150BCBBC` in `generated_E8C10.c`. The 40-byte wrapper `func_1506F004` loads the current actor from `D_800D154C` in the delay slot at 0x1506F018. The wrapper still matches retail and ignores the return register.

The type read precedes the null check in retail. Pass a valid actor. A type other than 32 returns 1. As in neighboring `func_150BB760`, the remaining paths have no defined C return value and callers must discard the result. An inactive actor produces no effect. Otherwise a random bit selects zero or one attempt. The routine samples a radial offset, two sizes, a direction near the heading or its opposite, rotation and velocity. It submits a 150-tick descriptor through `func_15132A4C`.

## Verification

- IDO emitted 255 matching words with a 304-byte frame. The five single-precision values at ROM offset 0x2449A4 match the compiler pool. Ten ledger rows bind only the high and low relocation pairs. All 31 relocations agreed across five pairs of links. The other eight functions in the padded object stayed fixed.
- The 128 guest cases entered at the linked caller and checked retail, compact, padded and linked code with modeled helpers. Coverage reached 252 instructions. The null-only delay slot is outside the valid input domain. A second iteration is unreachable because the initial count is at most one, so the back edge and its delay slot never execute.
- The native 32-bit harness passed at -O0, -O2 and -O3 and detected six mutations. It checks the defined descriptor fields, both directions, allocation outcomes and the explicit early return.
- Private and production Make matched the independent prediction across 1,455 objects. Seventeen symbol entries changed order. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `149bf88b80b08b97c0a0ac8384fcd7f525e4e7f6643b8926771f17d271e22292`.
- The sibling port already lists the 0x3FC-byte slot. No port changes, gameplay tests or hardware tests were made.

The recount gives 5,212 / 5,527 overall (94.30%) and 4,539 / 4,854 Game (93.51%). Another 39 matches reach 5,251.
