# Recursive edge subdivision - 2026-12-22

The constructor in [Note 3747](3747-game-subdivided-edge-constructor-20261222.md) calls func_151070F8 at 0x151070D8. The helper returns immediately when the interval contains fewer than two segments. Otherwise it takes the lower midpoint index and uses one draw from func_150ADA68 to interpolate all three coordinates. The left interval is filled first. That order determines which random draw reaches each point.

Keeping a pointer to the first point across the random call and returning early for the base case recovered the 96-byte frame and the compiler's tail recursion optimization. The left call remains at 0x15107254, with the Z store in its delay slot. IDO lowers the right call to a loop. All 113 words and both call relocations match directly without CSV entries.

The 1,024 constructor cases covered both original caller sites, including allocation failure. Another 1,184 MIPS cases exercised the helper directly with signed interval lengths from -2 through 34 and varied starting indices. The tests used controlled random draws and checked the entire test buffer against independently rounded coordinates. Native 32-bit tests compared the C helper with an iterative interval stack across 65,536 cases each at -O0 and -O2. Eight mutations failed at both settings.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,690 converted functions matched with zero address drift. Of these, 3,985 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
