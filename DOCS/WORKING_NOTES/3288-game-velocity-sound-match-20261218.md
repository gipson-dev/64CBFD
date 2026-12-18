# 3288 - Velocity and sound

`func_150BE210` calls this routine at ROM 0xEB6EC. The two calls in `func_150C7870` are at 0xF4D68 and 0xF4D78. The arguments are the actor address, flags, sound ID and floating-point pitch range.

The high half of the velocity word receives an optional signed impulse. Flag bit zero suppresses negative impulses. Motion decays toward zero unless the timer is positive. During the timed phase zero follows the negative branch. Expiry stores -1. The low 16 bits survive the update. After integration, absolute speed sets the volume and pitch, but only positive speed above 0.01 starts or sustains sound.

## Match evidence

The 56-byte frame and 223-word slot match. IDO emits 191 words directly. The 32 guards change only floating-point registers and preserve five relocation operands. All 23 relocation sites matched at five link layouts. The complete assembly-processed object preserved 83 other functions, including ten assembly inclusions.

Retail, raw, padded and privately linked versions each passed 400 replay cases covering 204 words. The redundant timer delay load and out-of-range unsigned conversion fallback were unvisited. Native checks at -O0, -O2 and -O3 caught four mutations at -O2. The native harness seeds the union member directly on little-endian hosts. Guest replay checks big-endian storage. Provider calls are simulated.

Production and private Make reproduced the independent ELF prediction. All 5,947 other named functions retained addresses and bytes. All 1,454 other objects and 189,088 protected bytes stayed unchanged. ELF SHA-256 `c940869b5a4620469abf47d05cdfda985ce91369e2acca0654deab8ac1ef9f0c`.
