# Command 61 actor effect - 2026-12-23

The retail word at ROM 0x22AD04 is D_80086150[61]. func_15071D38 invokes the callback at 0x15071D60, passing D_800D1580. The aligned Game scan found no direct JAL to func_15070300.

## Actor selection

Type 0x77 uses the current actor. For slots zero and one a nonzero signed partner index at D_800E0BCE selects a second actor and forces the active path. Type 0x28 uses func_1507515C and immediately reads the linked actor's state. Both the link and the state must exist. All other types return. This preserves the precondition identified in Note 3925.

The callback updates D_800D1580 to 5, 9 or 10. The last case decrements the current actor's 16-bit counter at state offset 0x12C and selects mode 2. The active path passes the selected actors and current source to func_151C0698. The fallback calls func_1506CE6C. The optional effect requires a matrix and a low nibble other than 15.

## Verification and remaining compiler work

IDO emits the full 228 words, 176-byte frame and 45 relocations. The compiler holds the actor in a register longer than retail. This shifts branches, mode assignment and subsequent register allocation. The conversion uses 132 guards with no insertions or omissions. Prioritize the first actor spill at 0x1507034C when reducing this count.

Private tests in conker/build/asm-3926-private ran 512 cases via the retail dispatcher with the real MIPS actor lookup. Retail, raw and padded MIPS agreed on the helper trace, command and counter. The harness modeled downstream helpers and RNG draws. Native 32-bit -O0 and -O2 builds matched the 39,296-byte trace and rejected changes to the partner slot bound and random modulus. The fixture uses the exact 0x4065C290 float at D_80099EA8. Gameplay and a missing type 0x28 link were not tested.

All 1,475 production objects, ELF, map, decompressed image and 189,088 protected Game bytes stayed identical. All 5,873 converted functions match. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. Of the original 541 slots, 178 remain in assembly totaling 139,332 bytes.
