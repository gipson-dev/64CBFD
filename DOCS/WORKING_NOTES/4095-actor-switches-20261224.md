# Four Game switches without guards - 2026-12-24

Each routine now compiles with its jump table at the start of its own read-only section. The existing literal-object rule binds the section to the retail table. The C bodies retain their original control flow and helper calls.

| Function | Unit | Retail table | Entries | IDO words |
| --- | --- | --- | ---: | ---: |
| func_1511DD98 | scene_sound.c | 0x800A3218 | 54 | 117 |
| func_150636F0 | pending_action.c | 0x800996D8 | 46 | 179 |
| func_1507DF10 | actor_response.c | 0x8009B884 | 6 | 53 |
| func_15137610 | impact_response.c | 0x800A4650 | 115 | 139 |

Each function lost two HI16/LO16 binding guards. The scene table moved 216 bytes out of the combined pool and the impact table moved 460 bytes. One expected input in func_1511E780 and four each in func_15139D74, func_1513A6E0, func_1513ABB8 and func_1513B0F8 shifted by the corresponding amount. Their replacements and linked addresses stayed unchanged.

## Verification

Run `python3 -B scripts/verify-actor-switches.py` with the production US build. The test checks the 488 compiler words, ordered relocations, 221 table destinations, linked data and absence of guards. It exercises all byte selectors with four input variants. The 4,096 MIPS dispatches supplied expected helper trace checksums and state values for SDK32 at -O0, -O2 and -O3. Helpers are controlled. The pending action fixture backs the known struct126 prefix with enough storage for the byte at 0x1B4. The test checks dispatch decisions and selected scalar arguments. It does not exercise actual sound playback or rendering.

The pickup caller passed 2,112 retail comparisons in `python3 -B scripts/verify-1511df6c-pickup.py`. The 184 functions in the four production objects retained their code and relocation bindings. Only generated_142560.c.o and generated_90840.c.o changed among 1,475 object hashes. The section differences were confined to .rel.text, .symtab and .strtab.

The production ELF, map, progress files, extracted image and 189,088 protected bytes matched the frozen baseline. All 5,916 linked C slots matched. The 63 direct streams and final US ROM passed [Note 4092](4092-direct-rom-streams-20261224.md). SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Guard-free C reached 4,284 of 5,916 (72.41%). The ledger has 96,934 guards across 1,632 functions. Game remains at 5,243 of 5,330 with 87 assembly slots.
