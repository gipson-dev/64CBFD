# Note 3352 - Attachment trail update callback

The exact caller `func_1506FB60` calls `func_151C6A28` at +0x34 with the actor, side byte, slot 255 and context zero. The routine transforms three attachment points, subtracts the base from the third point to obtain a direction and updates the active side. Effect 27 supplies a trail when enabled. A single sample retains its start point. Longer trails extend the endpoint by 10 percent along the line from the origin to the start. The saved record stays unchanged.

## Match

The original 210-word slot has a 304-byte frame. IDO produced 195 matching words directly. Eleven expected-word guards reassign the matrix base and side index. Two swap independent instructions around the direction update and two move the 100-byte trail copy four bytes lower in the same frame. The generated object's sole float literal matches the 1.1f at `D_800AAC04`. The Makefile binds its pool there. All 22 relocations passed seven link placements and the seven other functions retained their code and bindings. The padder rejected a stale word and an unexpected relocation at +0x44.

## Verification

Retail, raw and guarded MIPS agreed on 2,048 inputs. Controlled helper calls exercised null actors, invalid sides, rejection, missing matrices, lookup failure, disabled and empty trails, and 851 emissions. Native 32-bit GCC replayed the call sequences, directions and endpoints at O0 and O2. Four deliberately changed builds failed comparison. The helpers were simulated. No live gameplay test was performed.

The independent prediction covers the target slot, its symbol size and two symbol and string swaps. It agrees with the isolated and production Make builds on ELF SHA-256 `bdbe5a650a8ddd1e713c60a470a98f31cab33c2a7c1d1ebd2d66cc35593bd1ce`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,314 / 5,526 (96.16%). Game 4,641 / 4,853 (95.63%).
