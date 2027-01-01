# Four-head lookup matches directly

[findNodeInSelectedColumns](../../conker/src/game/generated_1D92F0.c#L1044)
(`func_151AE590`) now declares the successor pointer inside the traversal
loop. Each iteration reads the successor before comparing the key, including
on an immediate hit. IDO emits the branch-likely sequence and the next key
load in its delay slot. This removes the seven guards described in
[Note 4374](4374-game-four-head-lookup-guards-20261226.md), including the
extra instruction previously inserted by the padder.

[The verifier](../../scripts/verify-game-four-head-lookup.py) requires an empty
guard list and compares all 44 compiler words and four relocation sites with
the production object. It checks the ELF and US image, 6,336 guest cases,
1,792 caller windows, fault prefixes, and the successor read on an immediate
hit. Native 32-bit UBSan tests cover 9,216 cases per optimization level
with seven negative controls.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
