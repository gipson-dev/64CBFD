# Script record switches

The type-3 query and update handlers have separate C translation units. The existing Make literal-object rule binds each compiler-generated jump table to its own retail symbol. The sound dispatch table remains in generated_CBDB0. All 17 functions still link through that object.

| Handler | Direct words | Guards before | Guards now | Table |
| --- | --- | --- | --- | --- |
| queryScriptRecord (func_1509ED74) | 159 / 159 | 8 | 0 | jtbl_8009F43C_game |
| updateScriptRecord (func_1509E900) | 282 / 285 | 5 | 3 | jtbl_8009F3F0_game |

Naming the resolved actor index and the shared slot for commands 33 and 34 restores the query's 56-byte frame and incoming argument locations. See [Note 3124](3124-game-script-record-query-match-20261216.md). The update retains three checked words at 0x150, 0x160 and 0x164 in command 3. Its scale load and next argument fetch remain scheduled differently. The coordinate lookup behavior described in [Note 3125](3125-game-script-record-update-match-20261216.md) is unchanged.

## Verification

Run python3 -B scripts/verify-game-script-record-switches.py under WSL with tools commit 18addcb2. The verifier checks both fresh IDO slots against production, all 36 compiled table addends and their R_MIPS_32 relocations against the linked destinations, plus the six linked, guest and native tests. The query and update suites exercise 352 and 552 interpreter cases respectively and run the native harnesses at -O0, -O2 and -O3. These tests model helper boundaries and do not establish gameplay or hardware behavior.

The private and production objects agree byte for byte. Relative to the prior object only .rel.text, .symtab and .strtab changed. All 95 symbol records and 61 relocations agree after resolving names and ordering, and the string inventory is unchanged. The other 1,474 objects kept their hashes. Independent linking and focused production Make reproduced the baseline ELF, map, decompressed image and progress CSV. Existing duplicate Make recipe warnings remain.

All 5,919 linked functions match without drift. The audit retained 132 assembly slots. The full 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The 90,205 remaining guards cover 1,077 Game, 57 Init and one Debugger function.
