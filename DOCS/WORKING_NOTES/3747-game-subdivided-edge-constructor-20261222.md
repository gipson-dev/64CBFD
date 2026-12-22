# Subdivided edge constructor - 2026-12-22

func_15106F98 builds a subdivided edge with (1 << depth) + 1 points. It copies the 48-byte parameter packet into the state and requests 0x48 bytes plus twelve bytes per point. If the allocation succeeds, the state starts at effect+0x28 and the points at effect+0x70. The routine sets both endpoints before calling func_151070F8. The recursive helper remains in assembly.

The JAL at 0x150B63F0 in func_150B6110 uses depth 4 and mode 1. The JAL at 0x151054A4 in func_151050B0 uses depth 3 and mode 2. Both callers pass the width, mode, slot and context on the stack. The allocator's seventh argument is a byte count. This owner uses the existing integer ABI convention from generated_1028F0.c. The legacy declaration in functions.h still types that word as a pointer.

All 88 words match directly from C, with three call relocations, a 136-byte frame and no CSV entries. The 1,024 MIPS checks ran both JALs and delay slots, the linked allocation wrapper and the original recursive subdivision helper. The pool allocator, zeroing, copy and random provider were controlled. All 256 slot values and both allocation outcomes were checked against an independent point calculation, including the four-byte gap and end canary on success. The native 32-bit harness covered depths 0 through 6 across 65,536 cases each at -O0 and -O2. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,689 converted functions matched with zero address drift. Of these, 3,984 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
