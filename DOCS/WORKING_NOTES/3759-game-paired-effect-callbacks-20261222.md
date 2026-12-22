# Paired effect callbacks - 2026-12-22

Three functions in generated_128D70.c now compile directly to 318 retail words with 35 relocations. The guard CSV is unchanged. Only func_150FB8C0 remains in assembly in this file.

| Function | Role | Words | Frame bytes | Relocations |
| --- | --- | ---: | ---: | ---: |
| func_150FC438 | Create | 119 | 160 | 21 |
| func_150FC614 | Update | 129 | 96 | 12 |
| func_150FC818 | Event | 70 | 24 | 2 |

func_15065A5C and func_15071278 call the creator at 0x15069BC4 and 0x15071294. It copies a 32-byte payload to offset 0x28, keeping retail's untouched alignment bytes. The optional camera effect is stored at offset 0x38. The cleanup helper now reads that handle through a volatile pointer, and its two callers use explicit pointer casts.

The linked dispatchers select func_150FC614 through D_8008A4E8[0x27] at 0x8008A584 and func_150FC818 through D_8008A8D8[0x25] at 0x8008A96C. Updates validate the owner ID and full state halfword before alternating emissions. The independent player timer consumes three random draws per request. Removal accepts pointer or identity matches. A swap gives the owner priority over the linked actor.

The MIPS harness executed both creator call sites, the linked allocator wrapper, bzero, memcpy and both callback dispatchers. It controlled allocation results, child submission, emission, random draws, timed requests and removal. It passed 1,024 creation attempts, 5,760 updates and 2,048 events. Native tests passed 65,536 iterations per optimization setting at -O0 and -O2. Twelve mutation runs trapped as expected.

The 541-slot inventory now has 344 assembly entries covering 270,960 bytes with 205 frame candidates. Scoped Make ignored unchanged Makefile and shared CSV timestamps. The production build preserved all 1,475 object hashes, the ELF, map and 189,088 protected bytes. All 5,707 converted functions matched with zero address drift. Of these, 4,001 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
