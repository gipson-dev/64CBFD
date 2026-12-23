# Reverse spray callback - 2026-12-22

The sole aligned pointer to func_15136AE4 in the retail image is D_80089AFC[5] at 0x80089B10. There are no direct Game calls. func_151349D0 indexes the table with the byte at emitter +0x27. The indirect call at 0x15134BEC supplies the sampled position, displacement and emitter pointer. The caller ignores the result.

The first random float determines a speed factor. Each component of the displacement is negated before multiplying by that factor. The callback then draws a float for the angle, two unsigned words for lifetime and alpha, and a float for scale. It submits all 16 arguments to func_151D9014, including the bytes at emitter +0xC and +1. The helper prototype moved above both uses without changing its signature.

IDO emitted all 86 words directly from C with a 120-byte frame and 12 relocation bindings. The complete game_161520 object matched including the separate func_15138BC0 translation unit. No guard rows changed.

Raw and padded MIPS each passed 2,048 direct calls plus 2,048 through the caller setup starting at 0x15134B78. The harness fixed the interpolation and jitter inputs, varied all three displacement components, intercepted the RNG and checked call order, both vectors and every outgoing argument. SDK32 native tests passed 65,536 cases per profile at -O0 and -O2 and rejected mutations to the velocity sign, alpha modulus and speed coefficient. These checks exclude the rest of the caller, the downstream effect implementation and live rendering.

The frozen 541-slot inventory has 308 assembly entries covering 250,344 bytes with 173 frame candidates. Scoped Make ignored Makefile and CSV timestamps. The changed source forced the affected object to rebuild. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,743 converted functions matched with zero address drift. Of these, 4,013 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
