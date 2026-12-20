# Camera script commands

The script table at 0x800884D4 holds `func_15096D78` in slot 8 (ROM 0x22CFB4). There is no direct JAL to the handler in the US image. The arguments are a signed view index, a command and a pointer to the script words. Operands begin at word 2. Retail checks only the upper view bound.

Commands 4 through 9 return success. Command 17 returns success when the move helper runs. Other commands return zero, including those that update the camera. Command 12 queues an event with optional flags and a 16.16 scale. Commands 10 and 11 enter and leave the point setup mode. Command 13 explicitly breaks to the common zero return, preserving its exact switch destination.

## Verification

Raw IDO produced 521 words with 490 in the same positions and all 26 correct switch destinations. The native test independently reorders instructions and checks each temporary register substitution. The ledger covers 31 differing words and two table relocations. A separate low addend adjustment keeps the following query at 0x8009DF38 after IDO inserts the 104-byte table. All six neighbors remain unchanged.

Tools commit `6e5d1ac5` includes native checks at -O0 and -O2 and 450 MIPS comparisons against retail. The guest test covers commands -1 through 28, three views and five operand counts. It compares return values, calls and memory with controlled helpers. It detects a deliberately changed invalid-view return. This does not establish in-game behavior.

Production matches ROM 0xC4228 through 0xC4A4B. Isolated Make, independent prediction and production agree at ELF SHA-256 `ef6fb18e0f1625beef6e101f65169d1019b1f20b43e64f8b5ff15008536d77ed`. Checks preserved 5,925 other named functions, 1,454 other objects and 189,088 protected bytes. The host port already has generated references. No host files changed.
