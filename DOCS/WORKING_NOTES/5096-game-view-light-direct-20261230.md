# Game scripted view light direct match

[updateScriptedViewLight](../../conker/src/game/generated_1199D0.c#L207)
(`func_150ECC70`) retains the signed range and radius clamps from
[Note 4759](4759-game-view-light-clamps-20261228.md). The zero selector
now returns before the script submissions. A jump to the next label
keeps the 220.0f height store before the shared light update branch.
IDO fills the delay slot with the preload for 6.0f.

The recovered schedule eliminates two instruction insertions and the
three related branch corrections. All 341 raw words and 76 relocation
sites match the fitted function. The frame remains 56 bytes. The slot
ends with 12 zero bytes. The six neighboring routines keep their raw
bytes and relocation bindings.

Run `PYTHONPATH=. python3 -B scripts/verify-view-light-clamps.py`.
The [verifier](../../scripts/verify-view-light-clamps.py) now requires
zero guard rows, identical raw and fitted payloads, and agreement with
the linked and retail slots. It passed 664 guest cases, 80 dispatcher
cases, 960 provider cases and 158 access fault pairs. The native harness
passed 376 cases each at -O0, -O2 and -O3 and rejected five mutations.

The private and production links reproduced the baseline ELF, with all
1,475 production object hashes, the map, binary and progress CSV unchanged.
The linked recount remains 5,919 exact with zero drift. The 67,108,864-byte
US ROM matches SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
