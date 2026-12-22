# Pending actor actions - 2026-12-22

## Dispatch and state changes

func_15019130 calls func_150636F0 only if D_800CC2B0 is set and ignores its result. Its declaration now reflects the void return. The dispatcher resets the global flag before visiting 25 slots. It skips inactive actors, missing state and empty command bytes. It publishes the slot and actor, then reads the pending bits in order 1, 4, 8, 2, rechecking after each handler. A handler may alter later work. The byte at state + 0x1B4 is beyond the named fields of struct126 and remains a byte access. The func_150FFCC8 call uses typed pointers for the 32-bit guest arguments. Its existing definition in generated_12C1E0.c still represents these arguments as s32, so native port reuse requires a consistent pointer interface. Each processed actor ends with a cleared pending byte.

The final bit dispatches on the action byte with bit 7 removed. Actions 0x18 and 0x41 request mode 6. Actions 0x14 and 0x3F select modes 2 and 18 respectively. These four increment the halfword counter and notify the camera when present. Action 0x24 handles a trace response and conditional sound. Action 0x3B computes four vectors before emitting an effect. Action 0x23 sends the alternate camera notification.

## Jump table and matching

IDO emits all 179 words, including the original 0x80 frame. Four typed vector pointers avoid unnecessary saved registers. Eight reserved bytes preserve the original vector offsets. Placing this definition after the two existing switches preserves their compact table offsets. Two checked relocation rows at +0xF0 and +0xF8 bind the new table at compact .rodata + 0x138 to jtbl_800996D8_game and remove the compact addend. These are the only CSV changes. All 46 table entries resolve to the original branch targets in both the regular and -Olimit 5000 builds. No instruction scheduling or control flow was patched.

## Verification against 31e40546

The 1,536 MIPS cases exercised every action byte, optional camera, changing pending flags and handler arguments with controlled callees. The native 32-bit tests covered all nonempty flag combinations, all action bytes, two trace responses, inactive and missing-state slots, and the upper scan bound. All 15,360 calls passed and ten mutations failed.

The shared CSV rebuild left all 1,475 object hashes, map and ELF unchanged. The ELF SHA-256 is 498bc97eb3e973532861791f9107993fb60d4d0a7d48d199c1e2eac0b20c2636. All 189,088 protected bytes match. Only the dispatcher's language classification changed in the aggregate and Game CSVs. The linked recount gives 5,583/5,583 exact with no drift. The independent US ROM check reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No PC port or runtime change was required.
