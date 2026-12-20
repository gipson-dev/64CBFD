# Task menu

`func_1503FB40` draws up to 19 rows, scrolls by one or three tasks and blinks a reset prompt for locked entries. It returns the selected task, -1 for cancel or -2 to continue. Both shoulder bits trigger a reset and suppress button input during the countdown. The table must be nonempty for scrolling. The separator uses the previous row's alpha.

## Compiler and limits

The controller sampler retains its no_const_in_reg flag. A second IDO invocation builds the menu with default optimization flags. Of 515 raw words, 450 match at their original positions, including all 23 calls. The 47 checked adjustments cover scheduling, stack slots, operand order, loop register allocation and branch distances. One omits a dead copy to v0, overwritten on both loop paths. The independent schedule derives the 514 retail words from raw output without reading the patch ledger.

## Verification

Run `python3 -B -m unittest tools.tests.test_game_task_menu_1503fb40` with the US image, production ELF, IDO, Unicorn and 32-bit GCC. All 480 traces agreed across retail, unadjusted MIPS and native C at -O0 and -O2. These use controlled task, text and reset helpers with the real axis sampler. Changes to the return value, scroll step and opacity each triggered differences.

The US image contains no direct JAL, J or literal pointer to the entry. Indirect reachability and live rendering remain unverified. The PC port has an empty generated wrapper and was left unchanged.

The prediction, isolated Make build and production ELF agree at SHA-256 `d8185fbff4665844ff1885b004fb27d838d0c90960c6d1e74d13caf4f09c2541`. Both neighboring functions, all 5,922 other linked functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. The image audit accounted for 16 metadata changes.
