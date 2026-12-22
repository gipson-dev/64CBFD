# Shared assembly in the Game overlay - 2026-12-22

Retain the seven entries from 0x150A4FA0 through 0x150A5B8F in assembly. They occupy 3,056 bytes in three groups. Two routines originally marked for leaf review rely on nonstandard register contracts. The other five entries divide two routines across progress boundaries. Treat these groups as units when auditing a native port.

The [decision table](3733-game-shared-assembly.tsv) supplements the [frozen inventory](3626-assembly-ef2126c6.tsv). It records the original classifications, group addresses, hashes and direct transfers out of each slot. It leaves the inventory and conversion counts intact.

## Actor scan and continuation

In [D0F20.s](../../conker/asm/D0F20.s#L1470), func_150A4FA0 saves s0 through s7, fp, gp and ra in f0 through f9 and f15. It loads 0x150A5070 into ra. The jump at 0x150A5078 transfers control to the earlier interior label 0x150A3BAC with s0 set from t8 in the delay slot. At 0x150A5080 the scan restores the saved registers before returning. A C call with an ordinary return address would lose the continuation.

## Shared 0x40-byte frame

In [D2570.s](../../conker/asm/D2570.s), func_150A50C0 allocates the frame and saves ra and gp. At 0x150A5154 it jumps into 0x150A5174, inside the next progress entry. Branches from 0x150A5210, 0x150A5218 and 0x150A5220 revisit func_150A515C with that frame still active. The restores and stack release occur at 0x150A5364 through 0x150A536C.

## Shared 0x160-byte frame and register helper

func_150A5378 reserves 0x160 bytes at 0x150A5398 and saves ra at sp+0x158. Its jump at 0x150A5700 enters the dispatcher at 0x150A579C inside func_150A5708. The dispatcher has ten direct branches into the func_150A5828 range in addition to three calls to its start. The helper returns at 0x150A5934. Fourteen jumps from later blocks go back to 0x150A579C. The branch at 0x150A5818 reaches the outer exit at 0x150A5A48, which restores ra at 0x150A5AA8 and releases the original frame at 0x150A5AAC.

Eight calls from func_150A5378 reach func_150A5AB8. It converts coordinates from t0, t1 and t2, relies on live floating-point registers and produces a mask in t3. The first call at 0x150A54C0 finishes setting t2 in its delay slot and consumes t3 at 0x150A54C8. Preserve that private interface alongside the dispatcher.

## Evidence and limits

At commit 6f608d3f all 541 inventory extents matched the extracted US image and executable ELF sections. All 764 words in this group also matched the instruction annotations in D0F20.s and D2570.s, including alignment. The edge list decodes aligned direct branches, jumps and calls from retail bytes. It excludes indirect transfers and does not establish runtime reachability or original authorship.

The review leaves 374 assembly entries, including 326 in Game. No C conversion or guard removal is credited. The 5,677 converted functions remain byte-exact.
