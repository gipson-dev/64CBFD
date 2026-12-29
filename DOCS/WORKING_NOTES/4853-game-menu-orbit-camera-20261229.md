# Game menu orbit camera

[updateMenuOrbitCamera](../../conker/src/game/generated_20AE20.c#L3133) (func_151E6C1C) now computes the camera address with the player index on the left of the typed pointer addition. IDO selects t6 for the 0x9A0 stride calculation and t7 for the base load. The C type supplies the stride.

This removes nine register substitutions from the [previous 111-row schedule](3613-game-menu-camera-match-20261221.md). Of 1,129 words, 1,027 now match directly. Three guards reload the path length before advancing the sample pointers. The remaining 99 defer the first actor key to the call delay slot, moving the intervening code and its bindings. The 424-byte frame and 108 relocation sites are preserved.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-menu-orbit-camera.py` from the repository root with the US build and test dependencies available. The verifier recompiles the compact owner and independently replays both permutations, including the moved relocations. It checks the CSV against the raw and fitted instructions and checks the linked routine at ROM 0x2140CC through 0x215270 exclusive.

- The real caller at 0x1512A360 loads the unsigned player byte from owner offset 0x23D in the call delay slot. The raw and retail routines agreed across 512 paired runs through this wrapper, reaching 173 retail block starts. The guest uses the ROM sine and spline routines with controlled waypoints, actor lookups and sound callbacks.
- Native O0 and O2 each matched 3,015,752 bytes over 512 cases using replayed guest sine results. Live menu rendering, gameplay and hardware were not tested.
- The private 60-function object and linked ELF matched production. Production preserved all 1,475 object hashes, ELF, map, binary and progress. All 5,919 converted functions still match. The 67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
