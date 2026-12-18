# 3246 - Surface effect trio

Recovered `func_151C9198` in `generated_1F4650.c`. Both retail calls in `func_151C756C` (0x151C7918 and 0x151C7950) pass an output array, position and triangle. Their delay slots store the eighth argument using different registers. The fourth argument is unused. The caller remains a placeholder and receives no matching credit.

A failed basis calculation leaves all three outputs untouched. Otherwise the routine derives angles from the normal, adds 90 degrees to the first angle and requests resources 0x36 through 0x38. Each successful allocation initializes two matrices at offsets 0x90 and 0xD0. Failure in one slot does not prevent later attempts.

The overlays receive a 20-byte pair at offset 0x170. One variant selects resources 135 through 138 and the other selects 139 through 142. The entries use frame values 4 and 6 and both carry 62. The pair has unused padding bytes which retail leaves unspecified. Behavioral comparisons cover the defined fields.

## Verification

- IDO emitted 207 matching words, a 248-byte frame and 12 relocations. Five pairs of links agreed. The patch ledger was unchanged. All 45 other functions in the padded object stayed fixed.
- The 128 guest fixtures entered through both retail call sites with modeled helpers. They exercised all 207 instructions, both variants, both flag states, failed basis generation and all eight combinations of allocation results. Raw, processed, padded and linked code agreed with retail.
- The native 32-bit harness passed at -O0, -O2 and -O3 and detected all six mutations.
- Private and production Make matched the independent prediction across 1,455 objects. All 5,947 other function slots and 189,088 protected bytes stayed fixed. Production ELF SHA-256 is `306110175bc2479530cde2d4e12997faa522a9820c29ac63786c67233d5aa73d`.
- The sibling port already lists the 0x33C-byte slot. No port changes, gameplay tests or hardware tests were made.

The recount gives 5,210 / 5,527 overall (94.26%) and 4,537 / 4,854 Game (93.47%). Another 41 matches reach 5,251.
