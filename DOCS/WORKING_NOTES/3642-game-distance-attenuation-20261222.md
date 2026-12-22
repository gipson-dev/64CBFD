# Distance attenuation callbacks - 2026-12-22

[generated_191C30.c](../../conker/src/game/generated_191C30.c) now compiles func_15165B80 and func_15165BB0 directly from C. The wrapper has 12 instructions and a 32-byte frame. The evaluator has 51 instructions, a 48-byte frame and one trailing alignment word. Neither requires word guards.

## Caller evidence

The dispatch sequence at 0x1516497C in func_1516489C reads the signed index at record+0x12, selects a callback from D_8008B394 and stores the result from f0. Slot zero is func_150FCF1C. Slot one is func_15165B80, which forwards the position at +0x108, radius at +0x114, range at +0x118 and slope at +0x11C.

The only two direct calls to func_15165BB0 occur at 0x150FCF98 and 0x15165B98. The evaluator spills a2 and a3, then reloads both as single-precision floats. This resolves the ambiguity in [Note 704](704-game-global-position-query-match-20261002.md). The register loads alone did not establish integer parameters. Using 2007.0f and 9005.0f in [the other caller](../../conker/src/game/generated_129EE0.c) reproduced its entire padded object. The evaluator returns one below the radius and zero above radius plus range. Both endpoints use the linear expression, which can give a nonzero value at the outer boundary.

## Verification

All three raw call relocations resolved to retail. The MIPS suite ran 1,296 cases from the dispatch block through the result store, including both callbacks, signed coordinates, null position and exact boundaries. It controlled the player origin and ran the real vector length routine. Native tests used axis-aligned inputs and a substitute length routine, with 864 calls across -O0 and -O2 and 16 rejected mutations. The preceding particle scale suite passed again. These are code checks without visual or gameplay acceptance.

Of 1,475 inventoried production objects, only generated_191C30.c.o changed. The full object and ELF each matched a prediction that changed only the ELF symbol size of func_15165BB0 from 208 to 204. The assembly symbol previously included the alignment word. The slot still spans 208 bytes. The map, guard table and 189,088 protected bytes stayed identical.

The linked recount found 5,541 exact C functions, including 4,868 Game, with no drift or differences. [Independent US ROM verification](../../scripts/verify-us-rom.py) matched 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Next callback

The pointer at 0x80088E94 is the update field of D_80088C90[43] using the 12-byte SceneAction layout in game_30E90.c. Trace the record update call before converting func_15116984. Its flag gate calls func_151169B4 only when bit 1 at +0x73 is set.
