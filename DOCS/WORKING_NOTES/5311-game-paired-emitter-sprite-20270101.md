# Game paired emitter sprite scheduling

In `generated_128D70.c`, `emitPairedActorEffect` (`func_150FB8C0`) now
sets the sprite mask before the final color byte. An IDO-only label follows
the first color byte. Words 632 and 633 now match directly, bringing the
compiler match to 432 of 682 words. The remaining 250 guards preserve the
retail encoding. The 456-byte frame and all 73 relocations are unchanged.

The tools test at `30f29ced` checks the raw compiler output, the disjoint
stack stores and temporary lifetimes, then checks register use along the
control-flow paths. Both installed tests passed. Across 2,048 emulated
calls, the candidate matched retail helper traces including stack bytes
at 25 sites. Native objects matched at -O2 and -O3. At -O0 the only
disassembly change reordered three independent stores.

Production verification preserved all 1,475 object hashes, ELF, binary,
map and progress CSV. The 67,108,864-byte US ROM matched SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`. The guard recount,
native names, Debugger float and assembly retention checks passed.
