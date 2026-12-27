# Init VI manager

[viMgrMain](../../conker/src/game/generated_vimgr.c#L69) at 0x10003658 retains its function-local static retrace countdown. The compiler already emitted all 101 instructions correctly. The ten old guard rows kept the instruction words and redirected five pairs of HI16 and LO16 relocations from .bss to D_80037E30.

The generated slice keeps text and discards the compact BSS. The [padding tool](../../tools/pad_generated_object.py) now accepts the retail base of the primary object's BSS. The Makefile supplies it only for generated_vimgr.c.o. This preserves the original addends and the 80-byte frame. No instruction replacements remain. The 408-byte slot includes a trailing alignment nop. osCreateViManager still registers the thread entry at ROM offsets 0x35D0 and 0x35F4.

## Verification

- The [regression](../../scripts/verify-vi-manager.py) compares the IDO and fitted instructions, checks the ten zero-addend sites and every relocation target, rejects malformed bindings and independently binds the raw body against the ELF and US image.
- Twelve MIPS traces cover six retrace periods with and without a notification queue, counter interrupts, unknown messages and 32-bit counter wrap. SDK32 with UBSan passed at -O0, -O2 and -O3. Reversing the countdown or dropping timer dispatch failed at all three levels. The harness models the OS calls. No hardware or gameplay run was performed.
- Twelve padding tests passed. The private and production objects match the previous object byte for byte. All 1,475 object hashes and the ELF, map, binary and progress CSV stayed identical. Existing duplicate Make recipe warnings remain.
- All 5,919 linked C functions match with zero drift. The audit retained 132 assembly entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

85,921 guard rows remain across 970 Game, 56 Init and one Debugger function. Compiler-only matches total 4,276 Game, 436 Init and 180 Debugger.
