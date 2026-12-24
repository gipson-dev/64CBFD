# Arc launch callback - 2026-12-23

The US image contains one pointer to func_151AC078 at D_8008AA00[11] and no direct Game JAL. In generated_1D92F0.c, func_151ABE40 checks the first selector for the -1 sentinel before calling func_1514C678. Its angular dispatcher supplies a 15-argument callback with the sampled position, yaw, kind, context and channel. The adjacent signed byte in the five-byte row selects a 48-byte launch preset.

The callback sets up the render, motion and request records for func_15147DA0. It samples the optional flags before drawing the byte value, pitch, speed, style, lifetime, scale and delta. The quarter-turn lookups wrap to eight bits. The callback returns one even if the submission returns null.

IDO initially filled the random call's delay slot with the flags store. A label marks that scheduling boundary. All 213 words and 21 relocation bindings now match directly. The owner retains its existing paired profile for func_151AECA0. No patch table change was needed.

With fixed helper responses and synthetic preset ranges, 1,024 cases compared retail MIPS, raw and padded objects and native 32-bit C at -O0 and -O2. The 87,040-byte traces captured angle arguments, optional parameters and initialized fields of all three records. Mutations of the probability boundary, yaw offset and vertical sign failed at both native settings. These checks exercise the callback in isolation. Gameplay was not tested.

Production Make preserved all 1,475 object hashes, the ELF, map, binary and 189,088 protected Game bytes. All 5,887 converted functions match, with 96,016 guard rows across the project. The 164 remaining assembly slots cover 124,320 bytes. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
