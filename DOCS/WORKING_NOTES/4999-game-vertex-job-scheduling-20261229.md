# Game vertex job scheduling

[processVertexJobs](../../conker/src/game/generated_1A48C0.c#L158)
is the native name for `func_15177A94`. Each pass now has its own job
pointer. The cursor no longer needs a volatile qualifier to keep its slot
at sp+0x68. Initializing the first index inside the nonempty queue check
and adding the X and Z offsets before the original coordinates recover
retail register allocation. Both additions promote signed halfwords to int.
The deformed buffer still supplies Y.

Compared with [Note 3399](3399-game-vertex-jobs-match-20261219.md), direct
matches rose from 155 to 312 of 316 instructions. Four guards remain at
zero-based words 17, 127, 128 and 130. Retail skips the second index reset
when the queue starts empty. IDO places that reset in the delay slot of the
second count check. The guards move the reset and both halves of the
buffer selector address together and retarget the first branch.

The [verifier](../../scripts/verify-vertex-jobs.py) checks fresh IDO output,
all four guards, the caller at 0x15019374, the linked slot and its three
padding words. Raw and retail helper traces and vertex buffers agreed in
1,152 simulated cases. The linked vertex job test also passed. The private
32-bit native harness matched all 1,152 retail buffers at -O0 and -O2
after converting the halfword byte order. Both builds rejected an inverted
in-place flag. These fixtures simulate deformation and matrix helpers.

The adjacent function stayed unchanged. The private and production links
matched the baseline ELF. All 1,475 object hashes, the map, binary and
progress CSV were preserved. All 5,919 converted functions match at link
time. The 67,108,864-byte US ROM passed with SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
