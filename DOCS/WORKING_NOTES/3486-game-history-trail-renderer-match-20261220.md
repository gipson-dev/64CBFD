# Note 3486 - History trail renderer

## Callback and geometry

The selector 14 entry at 0x8008A2DC routes the indirect call at 0x15147CF8 through func_15147C4C. The callback receives the trail owner, display-list cursor and a signed 16-bit index. Fewer than two records or a failed vertex allocation leaves the cursor unchanged.

The renderer walks the 20-byte records maintained by func_151B7998 backward from head minus one through the tail. It crosses the segment tangent with the view vector and scales the result to half-width 29. A zero cross product collapses the pair. Each pair uses texture coordinates 5 and 8100 and the record opacity. RGB is preserved. Each segment loads four vertices and emits a paired triangle command.

## Guarded match

The compact IDO body has 419 words and a 232-byte frame. The 22 expected-word checks cover eleven setup register choices, two inserted nops for multiply spacing, two copies of the first coordinate addition into nonzero-path delay slots and seven branch displacements. Each copied addition already exists at the join. The nonzero path skips its original copy and the zero path still executes it. All 12 relocations and the 16 neighboring bodies and their relocations were preserved. The linked slot matches all 421 words at ROM [0x1E50E8, 0x1E577C).

## Verification

The retail dispatcher and controlled helpers ran 256 cases against retail, unguarded and guarded bodies. All 421 retail instructions were visited. Eight guest mutations and five native mutations were detected. Native 32-bit GCC at -O0, -O2 and -O3 matched the fixtures. Tools d630eff0 adds a linked Unicorn regression covering wrapped history, short history, allocation failure and collinear geometry. Both linked tests passed. The older dispatcher suite lacked its historical allocation receipt. Its table comparison passed independently against a freshly compiled dispatcher and the current ELF in all 1,344 cases.

The independent prediction, isolated Make and production ELF agree at SHA-256 `e8e2c726e902b207fffcb6699c9ce1520a9007ac17db3c48a83fd64d950378ef`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. IDO still warns about the pre-existing integer argument to func_1516972C in a neighboring function. Live rendering and hardware were not tested.
