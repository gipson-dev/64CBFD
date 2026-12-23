# Actor preset dispatch - 2026-12-23

func_15194FF4 notifies the target through func_15190518 before reading its ID. The calls at 15194D8C and 15194DB0 supply attachment flags 0 and 1. The call at 15063210 supplies 1. All three ignore the result. Both translation units now declare the same void function with two actor pointers and a byte flag.

The two tables at 800A84C0 and 800A86A8 select 33 IDs. With D_800BE616 clear, the routine requests preset 300. Otherwise it requests 250 and can attach a 12-byte payload containing 125, 5 and a source pointer. Type 255 with a nonzero one-based slot selects the corresponding actor in D_800CC2D0. On successful attachment the routine copies the payload to offset 0x90 and checks the current target state before setting byte 0x1AC. That offset lies beyond the documented fields of struct126, so the shared layout stays unchanged.

## Matching and verification

- IDO emits 122 of 123 words. Four guards bind switch references to GameData, six adjust branches and two move the flag store before the branch and restore the saved return address in the delay slot. There are 93,561 guard rows in total.
- All 145 compiler table destinations matched after accounting for the inserted word. Retail, raw and padded MIPS each passed 6,144 cases covering all 256 IDs, both modes, all three call sites and a direct flag of 255. Controlled helpers changed the ID during notification and replaced the state pointer during creation. The test executed retail memcpy and checked the payload, sentinels, flag and stack return.
- Native builds at -O0 and -O2 each passed 82,944 cases across slots 0 through 26. Both rejected deliberate changes to ID 59, payload value and flag store.
- Production Make rebuilt both translation units with Makefile and guard CSV timestamps ignored after review of the appended rows. All 1,475 object hashes, the ELF, map and 189,088 protected bytes were unchanged. All 5,767 converted functions matched with no address drift.
- All 541 original slots verified. The 284 remaining assembly entries span 239,112 bytes with 146 Game frames for review. The full US ROM matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
