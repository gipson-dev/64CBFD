# Scene allocation and PI access - 2026-12-24

[Note 4091](4091-game-assembly-20261224.md) identified the scene allocator as the next conversion candidate. The caller at 0x150038A8 invokes func_15001A08 with no arguments. The explicit void prototype in game_305D0.c preserved its object byte for byte.

## Compiler evidence

In [game_2DF70.c](../../conker/src/game_2DF70.c), the PI access declarations agree with libultra/os/piacs.c. Assigning the volatile PI status read to its own local in the loop condition keeps the status in v0 and the register address in v1. IDO emits the cartridge address using IO_READ. The old assembler encoded a HI16/LO16 relocation pair for D_A0000000. The compiler supplies the identical linked KSEG1 bits directly. The other 25 relocation sites and bindings match. The original comparison, busy wait, access ordering, allocation paths and resets remain intact.

The mixed assembly rule now accepts the existing slot-tail option. The compiler emitted 256 bytes for the allocator and an adjacent eight-byte return for func_15001B08. The padder verifies adjacency and exact extent without word guards. The recorded 264-byte slot receives one conversion. The linker symbol D_15001B08 remains at the exclusive end of the checksum window. The 64 words read by func_150AEB9C produce 0xB4E42D60.

## Reproduction

Run `python3 -B scripts/verify-scene-allocation.py` from the built US checkout in WSL with Unicorn available. The verifier compares raw IDO output with the padded owner, then checks the ELF, extracted image and reference window. The 72 MIPS cases cover three scenes, two cartridge bases, three cartridge words and four PI status sequences. The SDK32 fixture passed the same cases at -O0, -O2 and -O3 with undefined-behavior traps. These tests simulate PI reads and allocator calls. Physical cartridge timing remains untested.

The private link and production ELF match the previous ELF byte for byte. Of 1,475 object files only the allocator owner changed. The map, extracted image and all 189,088 protected Game data bytes stayed fixed. The progress change is confined to this slot. The independent 67,108,864-byte ROM check passed SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Inventory

The full boundary, register and interior audit verifies all 541 original slots. The remaining 134 assembly slots occupy 71,880 bytes, including 86 Game slots (59,468 bytes), 47 Init and one Debugger. [Note 3813](3813-game-frame-ownership-audit-20261222.md) explains why the decoder entries share a frame. The adjacent-return rule here cannot handle their shared register state.

Game reached 5,244 of 5,330 slots (98.39%). All 5,917 linked C slots match. Of those, 4,287 compile without word guards (72.45%). The ledger stays at 96,831 rows across 1,630 functions.
