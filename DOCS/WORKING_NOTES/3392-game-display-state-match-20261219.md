# Note 3392 - Display sprite population and sound control

The recovered `void func_15179008(s32 player)` maintains a randomized timer and dispatches five states. It prepares a 300-pointer array, populates up to four slots per update, waits for a mode or timer change, and marks sprites for removal in groups of four or in a single sweep. It adjusts sound parameters using the population and releases the sound and array once the count reaches zero.

Retail clears the array before its null check. The recovery preserves this ordering and assumes allocation succeeds. The four direct calls at ROM 0xDD510, 0x10C14C, 0x122B48 and 0x137EDC pass zero and ignore the result. All four rebuilt objects retained their original bytes after correcting their declarations.

## Verification

The 304-word slot at ROM [0x1A64B8, 0x1A6978) matches all 1,216 bytes. IDO produced 303 words directly. A single expected-word guard reverses the operands of a BEQ at offset 0xF8. Two relocation bindings point to the retail jump table at 0x800A71F0. All five compiler-generated case offsets resolve to the retail destinations. No compiler profile changes were needed.

Tools commit `e8d4042b` checks 420 cases for each BEQ operand order, including all states, unknown selectors, timer expiry, player-specific gating, sound parameters, slot clearing and cleanup. Native 32-bit builds passed 420 cases each at -O0 and -O2. The fixtures model external helpers and successful allocations. Live gameplay, actual sound and hardware remain untested.

The isolated and production builds reproduced predicted ELF `440b8fff5d5af19bec02615d96aba9f81739c7f6b2fc6b17c47683b7cdb13027`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol entries moved.

Total 5,345 / 5,514 (96.94%). Game 4,672 / 4,841 (96.51%). All 169 remaining differences are in Game.
