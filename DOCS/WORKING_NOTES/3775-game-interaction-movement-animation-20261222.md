# Interaction movement animation - 2026-12-22

func_15064B94 was the last GLOBAL_ASM in generated_90840.c. All 19 functions in this file are now in C. The sole Game JAL is at 0x1504C2E0 in func_1504C0E8. The caller passes the actor, speed twice, a special clip and the input speed. The routine chooses a clip, playback rate and blend. Zero and 999 skip animation submission. It returns the selected value even when submission is skipped.

## Recovery

The alternate CBFD-Recompiled conker/src/game/game_90840.c provided the initial control flow. The raw draft used wrong-width integer reads, including for velocity, and was not a byte match. The reconstruction uses the existing actor fields, signed timer and byte tests, floating-point speeds, the controller button halfword and the retail no-argument helper declarations. The animation blend uses floating-point constants. The interaction byte at extension offset 0x1B2 still requires storage beyond the named struct126 fields.

For linked actors the current slot byte is biased by 100. D_800B85A4 + 100 * 0x32C equals D_800CC2D0 + 4. IDO retains the original symbol. Host C names the id field directly and assumes a valid biased slot, as in retail. The selector reads the current global actor for that index.

## Matching and verification

The 56-byte frame, 946-word span and 114 relocation bindings are preserved. Reading the command directly and selecting the alternate clip with a conditional expression recovered the compiler's loop-free branch layout. IDO emits the first 743 words directly. The 52 guarded positions cover floating-point register allocation, bias loads, constant scheduling, the timer branch delay and the running-clip assignment. No word was inserted or omitted. The helper call sites and relocation multiset are unchanged. The command dispatcher retains its existing separate optimization profile.

Both raw and guarded MIPS ran 2,786 input vectors from the retail call site with controlled helper returns. The test checked the actor and extension buffers, helper order, animation arguments, return value and transition global. It exercised 923 instruction positions. The other 23 follow unconditional branches and their delay slots, with no local branch targeting those positions. The cases included speed thresholds, linked actor ids, idle fallbacks, controller transitions, timers and random draws on both sides of the 988 threshold.

The same inputs ran in SDK32 C at -O0 and -O2 with undefined behavior traps. Both builds reproduced the guest return, helper order, clip, rate and blend bits, velocity, selected state writes and transition global. Both rejected mutations to the priority clip, random threshold and blend. The tests used extended storage and controlled endpoints, and did not run the full movement dispatcher or render animations.

The frozen 541-slot inventory has 328 assembly entries covering 256,064 bytes with 193 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,723 converted functions matched with zero address drift. Of these, 4,005 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
