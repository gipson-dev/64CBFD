# Init startup payload scheduling - 2026-12-31

[runGameStartupThread](../../conker/src/init_1050.c#L29) names the entry
`func_10001194` passed to osCreateThread for thread 3. After reading
the payload header, IDO folds the jump to resolvePayload. It now uses
v0 for the payload ROM address at words 74, 75 and 77. Word 74 matches
retail directly. The subtraction and stack spill still require guards.

The raw function retains its 80-byte frame, 163 words and 62 relocations.
The other two functions in the unit are unchanged. Direct matches
increased from 87 to 88 and guards fell from 76 to 75.

The [startup verifier](../../scripts/verify-startup-payload.py) checks
the ledger, fitted bytes and eight cold and warm runs against retail
with 21 modeled calls per run. It checks the transfer size and ROM
address at raw stack offsets 0x2C and 0x48 and retail offsets 0x28
and 0x44. Both framebuffer pointers and all 508 decoded page entries
agree. The next entry remains untouched. Five thread contract tests
check construction, caller arguments, stack and thread extent.

A private 32-bit native harness ran 32 cases at each of -O0, -O2 and
-O3 with UBSan. Each profile rejected a one-byte payload size change.
The existing signed index comparison with the unsigned page count
was allowed as a warning. These tests model the platform services.

All 1,475 production objects, ELF, map, binary and progress CSV stayed
byte-identical to 4113014e6. All 5,919 linked functions match. The
67,108,864-byte US ROM passed SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
