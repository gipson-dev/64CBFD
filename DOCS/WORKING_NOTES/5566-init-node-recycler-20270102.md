# Init node recycler guard reduction

In func_10009BE4 the pointer receiving the retained value now exists only
during the write, after the odd-pointer sentinel exit and before the node
is unlinked. This keeps both memory accesses in their original order.
See [Note 593](593-init-single-node-release-recycler-match-20260930.md)
for the active and reusable list contracts.

IDO now places the manager address high half in the sentinel branch delay
slot. Only the manager register differs at +0x10 and +0x30. Both ledger
rows check the original D_800406A0 bindings. The remaining 14 guards at
+0x40 and beyond are unchanged. The 54-word body retains its 24-byte
frame. Init now uses 5,260 guard rows and the project uses 64,781.
This is still guarded C.

The compact object changed only within +0x0C through +0x38 of this routine.
The fitted 15-function object, private ELF and binary matched the baseline.
Production retained all 1,502 object hashes, ELF, binary, map and progress
file. All 5,919 converted functions and the full US ROM matched.

Run python3 -B scripts/verify-init-node-recycler.py under WSL with GCC.
The freestanding i386 harness extracts the installed function and layouts.
It checked the sentinel and all 252 combinations of active length 1..8,
removal index and spare length 0..6 at -O0, -O2, -O3 and -O2 with LTO.
This models the manager aliases and stubs the sentinel call. No hardware
or gameplay execution is claimed.

The declaration screen compiled 400 groups and the parameter screen
compiled 245, with overlap. A combined positional comparison found this
reduction. For the next Game trial, examine the scoped copy of the trail
record in func_151C6A28. Its preliminary score improved from 15 to 14
positions. That score alone does not establish a safe ledger change.
