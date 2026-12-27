# Game mesh centroid rotation

[groupAndRotateMeshVertices](../../conker/src/game/generated_142560.c#L1923) (`func_151196D4`) now emits all 153 words and six relocation sites directly in its 64-byte frame. This removes all 52 guards from [Note 2925](2925-game-mesh-centroid-rotation-match-20261207.md).

The group scan reuses X for the squared radius. Summing the squares still uses unsigned arithmetic because two -32768 components can reach 0x80000000. The comparison then treats the result as signed. In contrast, adding at most 65,535 signed halfwords to either coordinate sum has a maximum absolute value of 2,147,450,880 and fits in s32.

The X and Z sums give the centroid direction without division. Converting both sums into the float locals before the angle call restores the last six register choices. The rotation saves X, updates the vertex flag and loads Z before writing the rotated coordinates.

## Verification

Run `python3 -B scripts/verify-mesh-centroid-rotation.py` after building. It rejects guards for the routine, compares the direct compiler and installed objects, and checks the linked slot against all 612 bytes at ROM offset 0x146B84.

- The historical harness prints fixed source_installed and credit fields. The verifier checks the supplied source against the installed object directly. Private and installed tests each covered all 153 words across 972 guest cases and compared 709 root access boundaries. Cases include changing vertex buffers and counts across helper calls.
- The 418-word parent matches the ROM. The five-word caller window ran 288 times across 24 configurations, three streams and four return values. This does not establish whole-parent behavior.
- Native 32-bit runs passed 972 cases at each of -O0, -O2 and -O3. Five deliberate mutations were detected. GCC still warns that vertex_base in the propagation helper may be uninitialized. Valid streams set a vertex base with opcode 1 before triangle processing as documented in [Note 2855](2855-game-mesh-vertex-group-propagation-match-20261203.md).
- Real angle-helper execution covers axis cases. The full square-root and arccosine paths, hardware floating-point status and gameplay remain outside this test.

Focused Make preserved the complete 84-function object, all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The assembly audit retained 132 entries. The reconstructed 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

86,366 guard rows remain across 988 Game, 57 Init and one Debugger function.
