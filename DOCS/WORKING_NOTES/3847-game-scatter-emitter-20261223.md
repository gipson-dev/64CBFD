# Scatter emitter update - 2026-12-23

func_15134908 allocates type 0x2A. The only aligned pointer to func_151349D0 is the update field at D_8008B4A8 + 42 * 0x34, VA 0x8008BD30, decompressed offset 0x2307F0. No direct Game JAL was found. The dispatcher func_151670C0 passes the node at its indirect call at 0x15167170 and saves the next node in the delay slot.

The update samples three coordinate pointers before the optional predicate. A rejected predicate releases the node immediately. Flag 2 skips emission once but still records the position. Otherwise the distance to the previous sample scales the fractional count. The count is capped at seven and the loop spends one unit while strictly above one, so it emits at most six times if callbacks leave the count alone. A null target still consumes the interpolation draw. Flag 1 decrements the signed lifetime and releases on a negative result.

## Compiler comparison

Scoping displacement to the active branch and width and fraction to the loop recovered the schedule. IDO emits all 178 words with 14 relocation bindings and a 160-byte frame. The native path sequences the three random offsets explicitly to preserve the IDO X, Y, Z order. The original seven callback addresses start at D_80089AFC and the predicate at D_80089B18 is separate. The callback declaration describes the arguments used by this caller. Individual providers have varying declarations and their results are ignored.

## Checks

Retail, raw relocated and padded MIPS each passed 768 cases through the linked two-row dispatcher and real predicate func_151BC580. The harness intercepted the random generator, emission targets and release helper. Cases covered all flags, seven table entries and a synthetic null entry, predicate bypass, rejection and acceptance, the strict threshold and cap, stack restoration and the complete 68-byte test record. Native 32-bit tests passed 960 cases per optimization level (-O0 and -O2) with undefined-behavior traps. Both rejected mutations to the predicate gate, skip mask, count decrement and expiry threshold. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,769 existing word guards. All 5,796 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 255 assembly functions occupy 212,768 bytes, including 118 frames for further caller and ABI review.
