# Attachment emitter

## Callback and behavior

`void func_1518D6E0(Emitter1518 *self)` replaces the placeholder in `generated_1BA1D0.c`. The US image has a callback pointer at ROM 0x23061C (0x8008BB5C) and no direct JAL. The constructor at 0x1518E3C4 allocates the effect, while 0x1518E308 clears the 100 slots starting at offset 0x48.

The callback checks the actor tag and visibility, selects a setup by variant and actor type, then updates children using bone matrices or offsets. Detached children inherit horizontal velocity clamped to [-10, 10]. The release velocity at motion offset 0x30 and spawn parameters at 0x3C are separate. Replay case 22 distinguishes them. Empty slots form a circular list. A failed allocation consumes an interval and stops the spawn loop.

## Matching evidence

The unadjusted IDO -O2 -g3 owner produces the 416-byte frame and 750 words, of which 267 match directly. The test derives 483 guarded rows from compiler output, including saved-register reassignment, stack temporaries, delay-slot scheduling, branch distances and reuse of the floating constant 1.0. The generated-object padder preserves all 60 neighbors. The linked slot matches the 3,000 bytes at ROM 0x1BAB90, SHA-256 `94d64974ef498d0b8fca531460518b6c7179f2b70a2820d875a9fc83dab1bce3`.

Image prediction, mirrored Make and production agree at ELF SHA-256 `7cdc0291ca7aa06e63fbf5a0d6f8b79328c39133b5a0e77877d02cc658c02469`. All 5,914 other sized functions, 1,454 other objects and 189,088 protected bytes were preserved. The production recount reports 5,480 / 5,510 exact and zero address drift.

## Reproduction and limits

Run `python3 -m unittest tools.tests.test_game_attachment_emitter_1518d6e0` on Linux with the built US checkout, Unicorn and 32-bit GCC. Retail and direct IDO agreed across 2,048 synthetic cases and 35,394 modeled helper events. Coverage reached 743 of 750 retail words. Unreached indices were 27, 301, 320, 354, 503, 686 and 730.

Native C matched 736,348 bytes across 512 cases at each of -O0 and -O2 with undefined behavior traps. Comparisons cover helper events, initialized spawn fields, the emitter header and four exercised slots, and selected fields of eight children. The native comparison excludes unspecified stack bytes. Deliberate changes to spawn alpha and the horizontal velocity cap both changed the results. Helper implementations and live gameplay were outside this test.
