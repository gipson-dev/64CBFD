# Game elevated burst guard reduction

[emitElevatedBurst](../../conker/src/game/generated_1F4650.c#L1011) (func_151C9740) uses the actor argument directly for the offset test and the height query. The flag is a comparison result, so reading its low byte as signed for the first test preserves both possible values. Removing the extra local pointer brings the IDO stack frame from 0xA0 to the retail 0x98.

The 224-word function retains 18 relocation sites and needs 27 guards instead of 72. The remaining differences cover the flag evaluation, branch scheduling, pointer copy and temporary register allocation. The routine remains guarded.

## Verification

[verify-elevated-burst.py](../../scripts/verify-elevated-burst.py) checks a fresh compile, every expected and replacement word, and the fitted object against the linked ELF and US image. The two calls at image offsets 0x9D6BC and 0xAAD00 both pass slot 255 and context 1 in the source. The test checks their linked call and delay-slot instructions.

- Raw and retail MIPS produced identical ordered effect traces in 128 cases, visiting 220 of 224 instructions each. The unsigned conversion correction is unreachable for the bounded random value. The raw interpreter adds signed byte loads for the flag.
- The native SDK32 harness passed 128 cases per profile at -O0, -O2 and -O3 with strict aliasing disabled. It rejected eight negative controls. Live gameplay was outside these tests.
- The other 44 raw functions in the owner were unchanged. All 1,475 object hashes, ELF bytes and 20,292 symbols, map, binary and progress CSV stayed identical. Existing duplicate Make recipe warnings remain.
- The 5,919 linked C functions match without drift. The assembly inventory retained 132 entries. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

83,725 guard rows remain across 929 Game, 56 Init and one Debugger function.
