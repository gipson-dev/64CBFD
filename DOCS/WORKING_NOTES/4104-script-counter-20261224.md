# Script counter command 0xC0 - 2026-12-24

## Recovered behavior

func_15079B30 resolves selectors 0 and 1 to the current actor. Larger selectors pass the byte minus two to func_15083FB0 and stop on -1. Fields 1 through 3 select a wrapping 32-bit counter. Fields 4 and 5 temporarily switch the current actor and index, restart a changed script and restore both globals. Fields 6 and 7 write float fields on the subject. Fields 8 through 11 update the executing actor.

The definition follows func_15078A60 to keep the existing switch data offsets. IDO reproduces the 48-byte frame and the exceptional reuse of sp+0x28 from Note 3960. The portable path rejects invalid selectors because it cannot safely dereference an uninitialized destination. Note 4103 bounds that distinction for the modeled resource scripts. No gameplay claim follows from the cursor analysis.

## Object and linked checks

Before any instruction changes the 253-word IDO function matched 228 words after binding. Its 18 switch entries resolved to the original 17 distinct destinations. The raw candidate passed all 240 dispatcher cases. Four guards bind the two switch tables to their original symbols. Another 25 guards schedule the selector branches, current index and actor address loads, stride calculation and packed operands. The opening schedule adjusts three local branch displacements. No case body or stack fallback was added through guards.

The padded owner has two different unlinked words. The float stores now use D_800CC2D0 plus 0xC8 and 0xB8 in place of D_800CC398 and D_800CC388. Only those two relocation pairs changed. The private and production ELF SHA-256 is `1b7379136abd71a361d69c1f407c575e45bc50037ce5b3d1bde510716e942b4a`. The baseline ELF differences are confined to symbol and string table ordering. All decoded symbol attributes, the map and extracted image agree.

The focused Make rebuild held the other 1,474 objects fixed after checking the appended guard rows were local to this owner. Only game_A28B0.c.o changed among 1,475 objects. The progress CSV changed only the language of this 1,012-byte slot.

## Reproduction

Run these checks from the repository root against the built US checkout.

```sh
python3 -B scripts/verify-15079b30-script.py
python3 -B scripts/actor_resource_census.py
python3 -B scripts/verify-assembly-inventory.py --boundaries --registers --interiors
python3 -B tools/match_progress.py conker/progress.csv conker/build/conker.us.elf conker/conker.us.bin
python3 -B scripts/verify-us-rom.py
```

Both images passed 240 guest cases each. The SDK32 fixture checked valid operations, rejected fields and actor state at -O0, -O2 and -O3 with undefined-behavior traps. The census agreed on 2,410 cursor positions. All 541 original slots verified. 133 remain in assembly (85 Game, 47 Init and one Debugger). The remaining open frame review is func_15001460.

All 5,918 C slots match, including 5,245 Game slots. The independently rebuilt 67,108,864-byte US ROM passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
