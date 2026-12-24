# Script cursor paths to counter operands - 2026-12-24

## Result

None of the nine embedded 0xC0 bytes from Note 4102 were reached through the modeled cursor transitions. Both code images produced 2,410 distinct resource and position pairs. The next step for func_15079B30 is a private C candidate. Keep the invalid-field tests from Note 3960 as a separate requirement for matching the original stack behavior.

## Method

Run `python3 -B scripts/actor_resource_census.py` from the repository root. The verifier searches every byte from the first named script to the directory in each populated resource for an invalid selector with a writing operation. It explores resources 15, 33, 57, 70, 71, 76, 83, 84 and 165 from every named entry, also allowing entry plus five when the dispatcher advances after a lookup targeting the executing actor. A retry revisits the same position.

The guest call sites identify the skip operand from the unsigned load in each delay slot. The 32 commands include wrapper 0xB6, which replaces operand two before calling the 0xA1 handler and preserves its first operand. Explore both outcomes of conditional skips. All 297 encountered skips use labels. Guest func_15075400 agreed with the independent label walk after accounting for the dispatcher's five-byte advance. No numeric skips appeared in these paths.

Opcode 0x08 replaces the cursor unconditionally. Guest func_15075DE8 agreed with the lookup model at 298 positions. For a zero ID operand the probe uses one representative current ID. The census checks every named lookup separately. A control that follows only sequential advances through padding, including past 0x08, reaches resource 57 offset 103 and resource 71 offset 1088. Both disappear when the restart is respected.

## Scope

This checks named resource scripts, fixed command operands, local cursor updates and the fallback directory pointers. It does not simulate arbitrary external cursor writes, mutable script bytes, execution outside these resource intervals or gameplay. The 240 guest cases per image in `scripts/verify-15079b30-script.py` still reproduce the invalid-selector stack dependency. Production and conversion counts are unchanged.
