# Vertex deformation job setup

The first function in `conker/src/game/generated_1A48C0.c` now initializes the 44-byte job used by [the vertex dispatcher](2448-game-model-vertex-wave-guarded-match-20261114.md). The dispatcher retains its original bytes. The job stores the model ID, flags, reuse indicator, wave parameters, optional colors and three buffer pointers. An earlier job with the same ID makes the dispatcher consume the previous output.

## Argument and data layout

Retail loads the flags, model ID and six color channels as unsigned bytes, the coordinates as signed halfwords, range as an unsigned halfword, and speed and frequency as signed bytes. The angle and amplitude remain floats. The declaration in `conker/include/functions.h` follows those loads. Rebuilding the three callers with this declaration produced byte-identical objects for game_3C230, game_3D780 and game_3DC30. The six JAL instructions and delay slots match retail at 0x1500EDF8, 0x15010458, 0x150104D0, 0x150107F4, 0x15010868 and 0x150108FC.

Radial waves compute distance from the model-relative origin. The angle routine receives the squared horizontal components. Planar waves project the signed displacement along the rotated axis and use its absolute magnitude for attenuation. Keep the integer conversion after subtracting the floating-point range. The allocator check covers failure of the initial job allocation. Retail assumes the subsequent buffer allocations succeed.

## Verification

All 417 words at ROM 0x1A48C0 through 0x1A4F43 match after ordinary relocation. The 160-byte frame, eight calls and five constants at `D_800A71C0` match. No expected-word guards were added.

Tools commit `0f239779` adds the tests. From the repository root on Linux run `python3 -B tools/tests/game_vertex_job_15177410_native.py /tmp/vertex-job.bin` followed by `python3 -B tools/tests/game_vertex_job_15177410_guest.py /tmp/vertex-job.bin` with Unicorn. The 32-bit native checks passed at -O0 and -O2. The guest compared 1,536 paired runs using the original six JAL sites with controlled inputs, retail trigonometry and square root, and test doubles for allocation and model lookup. A deliberately incorrect job size was rejected. Rendering remains unverified.

Independent prediction, isolated Make and production ELF agree at SHA-256 `d7685c0b7bef10308b9b80fe10777f03fca9a6e9c034e8b502a5c6f87c2192d8`. The adjacent dispatcher, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
