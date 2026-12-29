# Game mesh projection - 2026-12-28

[projectMeshTextureCoordinates](../../conker/src/game/generated_1E73B0.c#L125)
(func_151BA084) now matches 200 of 249 words directly, up from 171 in
[Note 3191](3191-game-mesh-projection-match-20261217.md). Of the 78 former
guard sites, 36 now match directly and seven new offsets require guards.
That leaves 49 guards, a net reduction of 29.

Expressing the second camera lookup at owner + 0x31C with target-sized
address arithmetic changes IDO temporary allocation across the camera
checks and matrix setup. Keeping the scale snapshot on the same line as
the second transform call restores the low relocation for D_800AA7B8 at
word 144. All 25 relocation sites now match directly. The 336-byte frame
and nine direct calls are unchanged.

## Verification

The dispatcher and raw guest routine agreed with retail across 224 cases
on calls, public memory traces, final bytes and return paths. Both skipped
only word 38. The 32-bit native tests passed the same 224 cases at O0,
O2 and O3. Seven guest and five native mutations were detected. Matrix
conversion, copying and removal were modeled. These checks cover finite
inputs and do not establish gameplay or hardware behavior.

The [mesh suite](../../tools/tests/test_game_mesh_projection.py) passed
all three checks. The other 55 raw definitions and all six pre-existing
compiler warning messages were unchanged. Independent fitting and linking
reproduced the previous object and ELF. Production verified 1,475 objects,
20,292 symbols, 841 native names, 132 retained assembly entries and 5,919
linked matches. The complete 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
