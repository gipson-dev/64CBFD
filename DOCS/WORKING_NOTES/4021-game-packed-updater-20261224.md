# Packed record updater matches directly in C - 2026-12-24

The record updater `func_1516D678` now matches all 48 words after its seven normal relocations. The C code adds the velocity product directly to the running position and masks the fraction at the final byte store. This eliminates a temporary variable and all three instruction corrections from [Note 1394](1394-packed-record-updater-callback-and-guarded-match-20261015.md).

Dispatch sees the decremented timer. Only callback result 1 triggers removal. The updater rereads the binding and clears its lifetime halfword before cleanup. Other results use the current step and signed velocity after dispatch. The arithmetic wraps at 32 bits and stores a signed 16-bit whole coordinate plus an eight-bit fraction.

## Verification

- Run `python3 -B scripts/verify-packed-updater.py` from the repo. Both aligned references in protected Game data were verified at ROM 0x230310 and 0x231454. The real dispatch table has nine entries.
- The existing behavioral tests ran with current IDO output, linked words and retail bytes. They passed 1,536 guest cases, 152 injected access faults and 128 constructor and cleanup cases. A backed 256-entry fixture exercises unsigned indices beyond the nine retail callbacks. The callbacks and lower-level services are simulated.
- Native 32-bit tests checked 18,432 cases at each of -O0, -O2 and -O3 with UBSan traps and strict aliasing disabled. Treating any nonzero result as removal and losing the fraction were both detected.
- The private padded object matched production. Make rebuilt only the affected C unit. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,457 word guards across 1,754 functions and 4,161 guard-free functions (70.35% of 5,915).
