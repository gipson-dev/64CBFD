# Horizontal camera radius - 2027-01-02

[adjustHorizontalCameraRadius](../../conker/src/game/generated_157840.c#L730)
(func_1512C20C) now emits all 156 words with 16 relocations and the
112-byte frame. Declaring yaw inside the active request and target inside
the radius check, with explicit returns after both active paths, restored
the opening position copy, branch displacement and horizontal setup.
The compiler now emits the NOP at word 32. All 14 neighbors were unchanged.

Four guards remain. IDO clears the request before storing the adjusted
heading in both fallback paths. Retail reverses those stores at word
pairs 142/144 and 149/150. The [camera tests](../../tools/tests/test_game_camera_radius.py)
check these pairs, both call sites and the entire linked function.
The function remains guarded and earns no additional guard-free credit.

Replaying the [Note 3195](3195-game-camera-radius-match-20261217.md)
fixtures through both retail call sites passed 256 guest cases covering
153 words. Indices 119, 138 and 145 were unvisited. Eight guest mutations
were detected. Native runs passed 256 cases at each of O0, O2 and O3 and
detected five mutations. Helpers were simulated. The full caller and live
gameplay were outside this replay.

The private link reproduced the ELF and binary. Targeted production Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
