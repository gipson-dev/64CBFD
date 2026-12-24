# Display-list triangle bounds - 2026-12-24

## Recovery

func_15001460 now builds the corner references, XZ boxes and Y intervals directly from C. The caller func_15003668 supplies a 32-bit display-list address at 0x150036C4, 0x150036EC and 0x150037C0. A null list returns immediately. Command 1 updates the vertex cache. Commands 5, 6 and 0x1x emit one, two and four triangles. The fourth triangle's last index combines bits from both words. The signed opcode 0xDF ends the list.

The unusual cache loop uses the decoded count as its exclusive upper bound. Keeping the start subtraction in a halfword and using a separate vertex cursor gives the original pointer loop. The repeated min/max comparison is present in the retail code. No guard or assembly wrapper is required.

## Incoming bounds

The first cache slot controls the unsigned address test even when the triangle refers to other vertices. At or below 0x100000 the routine still copies references but skips both the extrema computation and the full-range override. The retail compiler puts the cache at sp+0x94 and the prior extrema at sp+0x70 and sp+0x68 in a 312-byte frame. The same six incoming halfwords reach the outputs on the cold and prior-pass paths from Note 3965.

This behavior is specific to the verified IDO build. The portable branch uses static storage initialized to zero and retains subsequent values across calls. It cannot reproduce arbitrary preexisting stack bytes on the first call. The SDK32 fixture uses host-order command words. Gameplay and native port integration were not exercised.

## Reproduction

Run in the built US checkout with the MIPS tools, Unicorn and GCC available.

```sh
python3 -B scripts/verify-15001460-bounds.py
python3 -B scripts/verify-scene-allocation.py
python3 -B scripts/verify-assembly-inventory.py --boundaries --registers --interiors
python3 -B tools/match_progress.py conker/progress.csv conker/build/conker.us.elf conker/conker.us.bin
python3 -B scripts/verify-us-rom.py
```

Both code images passed 54 caller cases apiece. Changing the unsigned comparison threshold failed the equality case as expected. The native fixture exercised cold, reused and override bounds at -O0, -O2 and -O3 with undefined-behavior traps. The neighboring allocator passed 72 guest cases and 72 native cases at each optimization level.

The last GLOBAL_ASM in game_2DF70.c is gone. The production rule now compiles the source directly. All 324 words and 16 relocations match the old slot. The raw allocator, adjacent return and their 25 relocations still match. The focused production rebuild left all 1,475 objects, the map, extracted image and ELF unchanged. Only the language of this 1,296-byte slot changed in progress.csv.

ELF SHA-256 remains `1b7379136abd71a361d69c1f407c575e45bc50037ce5b3d1bde510716e942b4a`. The independent US ROM reconstruction matched all 67,108,864 bytes at SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Inventory

All 541 original slots verified. The frame review queue is empty. 132 assembly slots remain (84 Game, 47 Init and one Debugger), totaling 69,572 bytes. The next audit should reconcile the remaining leaf and special-case classifications with later retention decisions. All 5,919 C slots match, including 5,246 Game slots.
