# Actor state-three transition - 2026-12-22

## Game slice 11A680

func_1504A730 selects func_150EEDA8 through D_80086014[35] at VA 0x800860A0 (ROM 0x22AB60). Actor flag 0x200 at offset 0x25C suppresses the call. The second use of this table in func_15022998 accepts only indices 4 and 27.

On entry with actor byte 5 different from 3, the callback first sends the actor address, 15 and 0x437A0000 to the empty retail callback func_151045E0. The recovered declaration uses integer words, so the third argument preserves the bits of 250.0f without assuming a floating-point prototype. The callback then sets byte 5 to 3, clears the halfword at 0xE4 and sets the immunity byte to 255. It calls func_15052590 on every invocation.

## Symbol and image audit

IDO emitted all 21 instructions and two relocations directly. The zero at 0x150EEDFC follows the original endlabel and remains in the 88-byte slot. The new symbol size is 84 bytes. Before installing the source, changing only the ELF32 symbol size in memory from 88 to 84 predicted the complete padded object and linked ELF. The production files matched both predictions. The other 1,474 object hashes, map, guard CSV and 189,088 protected bytes stayed unchanged.

The linked ELF SHA-256 is 728e6180cdfa3e2da7af1c7ec02d689e57cf716d437d85f50ab41b4d53808f66. All 541 original assembly extents retained their hashes. The linked recount reached 5,631/5,631 exact with no drift. The complete 67,108,864-byte US image matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The earlier angle regression expected the whole 11A680 object to match its original copy. It stopped on the size difference. A private rerun checked that copy against the frozen pre-conversion object and compared the current object and ELF byte for byte with the size-only predictions. The original angle and channel cases then passed, including 524,288 native calls and 18 mutation controls.

## Behavior

The 5,120 direct MIPS cases checked every incoming state byte, five immunity values, four signed halfwords and the order of both actual callees. The test selected the early return in func_15052590. Another 512 cases ran the dispatch block at 0x1504AB00 with flag 0x200 clear and set. Two native 32-bit builds passed 131,072 calls and rejected 16 mutations. No host port or gameplay test was run.
