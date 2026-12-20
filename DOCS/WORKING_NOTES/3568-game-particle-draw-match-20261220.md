# Projected particle drawing

The US image contains three callback entries at 0x8008BD6C, 0x8008C31C and 0x8008C558. Each pairs the drawing routine with updater `func_151303EC`. No direct J or JAL to the drawing routine was found.

`func_15130A9C` takes the display list cursor, particle and view index. It filters particles by view, projects the position and clips the textured rectangle. The test exercises both color paths, texture flips, lighting, synchronization and primitive depth. It compares the returned cursor and command stream with retail.

## Verification

IDO emits 568 words with a 256-byte frame. 377 words match in place. The other 191 use guarded changes for register allocation, scheduling and control flow including the cursor reload on exit. The test independently applies the schedule and checks all 2,272 bytes against the US image.

Run `python3 -B -m unittest tools.tests.test_game_particle_draw_15130a9c` with the US image, production ELF, IDO, Unicorn and 32-bit GCC. The retail and raw MIPS code and native builds at -O0 and -O2 agreed on 105,764 trace bytes across 768 cases (322 draws and 446 rejections). The test uses the real color helpers and controlled projection, filtering, lighting and display list state helpers. Live rendering remains untested. The PC port wrapper remains empty.

The predicted, isolated Make and production ELF agree at SHA-256 `3a4a1716d8d1e966472445c2f564df809abd6fbdfd26b25697f6222c16a9af0e`. All 30 neighboring functions, 5,922 other linked bodies, 1,454 other objects and 189,088 protected bytes stayed unchanged. The audit accounted for six symbol metadata moves.
