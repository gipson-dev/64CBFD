# Game billboard pair pool

[attachActorBillboardPair](../../conker/src/game/generated_100810.c#L71) (func_150D3360) emits 376 of 450 words directly, up from 367. The frame remains 520 bytes with 35 relocation sites. See [Note 3913](3913-game-linked-billboards-20261223.md) for the caller and overlapping payloads.

## Shared constants

The 16 floats starting at D_800A09EC cover two billboard packets, trail updates and the spray routine. IDO now places them in retail order. Native builds retain the existing globals. Including D_800A09E8 introduced a mismatch at word 258. None of 448 store ordering trials with that extra literal preserved every direct site.

Words 310 through 318 now match directly. Six existing guards at words 355 through 360 track the resulting floating register changes. The remaining 74 guards keep their previous replacement words. The build checks all 64 pool bytes and 32 relocation sites. Each of the 48 individual float or addend mutations was rejected.

## Verification

The raw, fitted and retail guest runs agreed across 384 cases, including the real caller, with 131,368 captured payload bytes. Native -O0 and -O2 each reproduced the 255,420-byte trace and detected two negative controls using the current sound callback prototype. These checks cover modeled behavior, not gameplay visuals or audio.

Only generated_100810.c.o changed among 1,475 objects. Production matched the isolated link. The prior ELF differs in 197 symbol and string table bytes with the same decoded symbols and attributes. The map, binary and progress CSV are unchanged. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The ledger has 75,799 entries comprising 72,948 modifications and 2,851 checks. Guarded functions remain at 798 Game, 50 Init and zero Debugger. Assembly retention and conversion credit are unchanged.
