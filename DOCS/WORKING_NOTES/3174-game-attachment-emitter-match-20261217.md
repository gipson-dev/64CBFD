# 3174 – Attachment particle emitter

## Result

`func_150F5C98` replaces the three-word stub in `conker/src/game/generated_1228D0.c`. The retail interval runs from 0x150F5C98 to 0x150F6138 exclusive (ROM 0x123148 to 0x1235E8). IDO emits all 296 words directly. The 328-byte frame and 38 relocations match with the eight floats bound at `D_800A1B50`. The entire patch CSV is unchanged, including 109 existing rows for other routines in this file.

The other 23 slots kept their prior bytes. This brings the file to 22 of 24 exact. The two remaining stubs are `func_150F56B0` and `func_150F64DC`.

## Record and dispatch

The exact 36-word creator `func_150F5C08` copies a 12-byte `Func150F5C08Payload` to record offset 0x28. Its fields hold an owner pointer, a copy of the owner's byte at 0x3B and a float accumulator initialized to zero. `func_15149264` calls this handler at 0x151492B0 through `D_8008A4E8[81]`. The entry at 0x8008A62C equals ROM offset 0x22F0EC. All 98 table entries, the 45-word dispatcher and the functions reached at all 12 direct call sites agree with retail.

A readable owner is required. An inactive owner or a changed identity sets the record lifetime to -1. A null attachment at owner offset 0x1D4 returns before the first random draw. With an attachment present, the handler advances the accumulator by a randomized rate times `D_800BE9A4`. Exactly 1.0 waits for a later update.

For a burst, `func_15145EA4` transforms the two points (0, 0, 14) and (0, 0, 78) once using the attachment at offset 0x140. The scaled difference determines the vector at descriptor offset 0x48. A random time along that vector offsets the starting point. The vector at 0x3C comes from the zero vector `D_800A5480`.

Each particle consumes two integer draws, four float draws and two more integer draws. Lifetime ranges from 20 through 40. The integer opacity step divides 255 by that lifetime. The last two draws control bits 7 and 6 of the render flags. The kind-1 factory receives a 112-byte descriptor and a four-byte extension size. A successful allocation copies the extension to offset 0xA8. A failed allocation still consumes one unit.

## Verification

- Both padders agreed. Fifteen GNU links across five placements reproduced the retail references. Two synthetic stale patches failed as expected. IDO diagnostics matched the prior owner after normalizing the file path and line numbers.
- Per stream, 1,972 guest cases covered 289 of 296 words. Word 30 is bypassed. Words 165, 171, 175–177 and 186 belong to unreachable division error paths for these divisors. The dispatcher passed 384 cases per stream. Injecting 599 paired access faults preserved the observed prefixes.
- Another 1,728 cases per stream executed the original integer and float RNGs, kind-1 factory path and copy routine. The transform and allocator used controlled substitutes. The 117-word transform, input points and zero vector were separately checked against the linked image. These checks establish code and data behavior within the tested contracts. Runtime visuals remain unverified.
- The native SDK32 harness passed 258 cases each at `-O0`, `-O2` and `-O3`. It rejected ten source mutations. The guest checks rejected 21 instruction mutations. The isolated tools overlay and installed checkout each passed 414 tests. The separate dirty tools checkout remained untouched.
- Ordinary production Make compiled one owner. The resulting ELF matched the independent prediction and the link using retail assembly, with no exclusions. The other 1,454 objects and 5,947 other named functions stayed fixed. Of 969 changed bytes, 932 were code and 37 were symbol and string metadata. All 189,088 protected bytes across 720 owners stayed exact. A second dry run requested zero compiles.
- The sampled `64CBFDOGL` drawroot output contains a stub. Active host build provenance remains unverified. No host files, Release artifacts or saves changed.

## Checkpoint

The production recount gives **5,138 / 5,527 (92.96%)** overall and **4,465 / 4,854 (91.99%)** in Game. Init remains 492/492 and Debugger 181/181. All 389 differences are in Game. Address drift is zero. Another 113 matches reach 5,251.

- Production ELF SHA-256 `07c599bb4ccf87d2a7882ca6c3cd52f33517f173ea797911dd284a43e47fb764`
- Private evidence SHA-256 `5606524d83f7a56f36fbb73b1b878133cb1b65bbc6f17b4abe1eb3637e47ba9d`
- Regression coverage in `tools/tests/test_game_attachment_emitter.py` and `tools/tests/game_attachment_emitter.py`

Slot 23, `func_150CD7F8`, differs in 210 of 221 words. All five provider sites resolve to exact functions. Check the accumulator, angle calculation and effect submission before assigning credit.
