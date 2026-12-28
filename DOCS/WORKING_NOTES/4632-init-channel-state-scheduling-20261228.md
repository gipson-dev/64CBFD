# Init channel state scheduling - 2026-12-28

[initializeAudioChannelState](../../conker/src/init_B1B0.c#L1739) (func_1000E934) now emits 64 of 88 words directly. It retains the 112-byte frame and all 22 relocation sites from [Note 4349](4349-init-channel-state-20261226.md). This is a reduction from 27 to 24 scheduling guards.

Initialize the channel counter before the table pointers and the 16-slot bound after them. Advance the 0x100 cursor before the 0x8000 cursor. Advance the state pointers before stepping to the next pair of tables. These independent changes recover the bound at +0x60 and the increments at +0x98 and +0xD0. No stores were reordered in the C source.

## Verification

Run [verify-init-channel-state.py](../../scripts/verify-init-channel-state.py) in WSL after building the US image.

- The verifier pins the three recovered instructions and the direct calls at 0x1500006C and 0x151DDBF4 against the US code image. Both call sites are static checks.
- Five paired MIPS runs checked both tables before each of three player stops, the subsequent state clears and all twelve record sentinels. The stop and clear providers were modeled.
- Native checks passed at -O0, -O2 and -O3. Each profile rejected three deliberate errors. No gameplay or hardware test ran.
- All 49 neighboring functions and relative relocations were preserved. The private fitted object matched the baseline exactly. Focused Make preserved all 1,475 production object hashes, the ELF and its 20,292 symbols, map, binary and progress CSV. Existing pointer and duplicate Make recipe warnings remain.
- All 5,919 linked C functions matched with zero drift. The assembly audit retained 132 entries. Independent US ROM reproduction matched all 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Counts

The ledger falls from 83,115 to 83,112 rows across 973 guarded functions (917 Game, 55 Init and one Debugger). Functions without guards remain at 4,329 of 5,246 Game (82.52%) and 4,946 of 5,919 overall (83.56%).
