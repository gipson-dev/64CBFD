# Note 3381 - Surface quad basis

The direct call at 0x1513D634 (ROM 0x16AAE4) belongs to `func_1513D594`. It passes the two axes at offset 0x110 and releases the allocation if the builder fails. The wrapper `func_1513D668` calls that owner at 0x1513D6E4. The previous symbol occupied 28 bytes. The recovered code fills the 1,028-byte slot at ROM 0x16ABAC.

The slope path projects each horizontal component using the plane slopes and adds the half-unit vertical bias. The triangle path normalizes two edges and combines them with scaled angle components. Both paths preserve the original failure returns. The draft's adjacent float locals are represented as complete three-component vectors.

## Compiler and guard accounting

The normal owner compile supplies every neighboring function. Only this function uses the additional IDO -Wo,-no_const_in_reg profile. IDO emits 254 words with a 192-byte frame. Of these, 65 already agree at the same retail offsets. The guard ledger checks 184 raw words. Five unchanged epilogue words move as a group. This match depends substantially on the guards.

The first projection reschedules the Z length calculation and vertical spill. The second carries width X through a floating-point move on the nonzero path and a reload on the zero path. The triangle path swaps the equivalent input and output address registers for the in-place normalization calls and rotates the floating-point temporaries. The last three rows expand the final component and success sequence to restore a hazard NOP earlier in the schedule, an exit branch and a repeated success constant. All eight calls retain their original targets.

## Evidence

Tools commit `55471c9e` reverses the adjustments and checks 1,440 cases including signed and wrapped angles. The private sweep exercised 30,720 cases covering all 256 angle bytes, both modes, five dimension pairs, four failure settings and three slope pairs. Raw and retail guest runs agreed on helper calls and arguments, return values and all six output words. They reached 254 retail instruction addresses. Addresses at word indices 79, 146 and 251 were not visited. The same sweep passed native 32-bit builds at -O0 and -O2. Geometry helpers were modeled. Live rendering remains unverified.

Isolated Make, independent prediction and production agree on ELF SHA-256 `b8c1e2c77d24051520886860d4de830b5e6538e24d71085e141aa9a747f9eb26`. The image changed only in the target slot and its symbol size. Checks preserved 5,925 other functions, 1,454 other objects and 189,088 protected data bytes.
