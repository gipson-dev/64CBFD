# Packed actor scale command matches directly

`func_15076D3C` (`applyPackedActorScale`) now emits all 46 words directly under the existing IDO profile. Removed the 25 scheduling guards described in [Note 1962](1962-packed-scale-command-guarded-match-20261101.md). The entry at 0x15076D3C, 24-byte frame and void callback interface are unchanged. The only aligned pointer in the US image is the opcode 86 table entry at ROM 0x22B348. No direct JAL or J was found.

The external coefficient load scheduled too late. IDO places the 0.01f literal at the start of the isolated packed_scale unit's pool and schedules the load ahead of the byte decoding. Make binds it to D_8009A144 independently of the owner's existing jump table. The pool checker requires bits 0x3C23D70A and references at offsets 8 and 12. Native builds still read the mapped coefficient so aliasing remains observable. Both paths capture it once before stores and retain the actor pointer reloads.

Run `python3 -B scripts/verify-game-packed-scale.py` under WSL. It checks fresh compiler output, zero guards, the 13 bindings, production object, linked ELF, retail bytes, coefficient and callback entry. The private replay used the packed scale oracle with original assembly, direct IDO output, private and baseline padded objects, and the previous raw C control.

- 10,752 guest cases covered all 46 words at three placements and seven alias layouts. All four exact programs agreed on 60 fault prefixes.
- 1,024 cases executed the original 77-word scale helper with bounded nested providers. Another 480 exercised the dispatcher window, including skipped commands. These are bounded tests. Live gameplay was not tested.
- Native -O0, -O2 and -O3 each passed 2,048 cases with UBSan and canaries. All eight negative controls were detected.
- All 211 owner functions retained their code and relocation bindings. Only the order of relocation records within this function changed. The production object matched the private build and the other 1,474 object hashes stayed fixed. Existing pointer warnings and duplicate Make recipe warnings remain.
- Both links reproduced the baseline ELF byte for byte. The production map, decompressed image and progress CSV were unchanged. The pool checker rejected a one-bit change to the coefficient. All 5,919 linked C functions match without drift. The assembly audit retained 132 slots. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

90,576 guards remain across 1,162 functions, including 1,104 Game, 57 Init and one Debugger function.
