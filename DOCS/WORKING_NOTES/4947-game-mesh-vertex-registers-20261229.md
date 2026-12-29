# Game mesh vertex registers

[updateMeshVertices](../../conker/src/game/generated_142560.c#L2791) tests the setup flag at record +0x3C before it needs the Z output. Giving those values one temporary preserves the 144-byte frame. A separate local grew the frame to 152 bytes and displaced the inherited pointers, so that version was discarded.

The [original match](3303-game-mesh-vertex-update-match-20261218.md) used 102 guards. IDO now emits 51 of 148 words directly. Ten previously guarded positions match and five other positions need guards, leaving 97. All 72 differences between the old and new raw builds are register choices. The [verifier](../../scripts/verify-mesh-vertex-update.py) reverses the temporary register rotation and the two separate uses of a1, checks the previous raw digest, and checks the relocation ledger, linked bytes, retail slot and callback registration.

## Verification

- Both raw and fitted guest objects passed 192 vertex comparisons with modeled sine and cosine calls, covering all 148 instructions. Both passed eight dispatcher comparisons including four unprimed faults. The skipped setup path still inherits entry SP minus 52, 48 and 4. The dispatcher tests establish guest behavior only. As before, only fitted code reproduces the retail stack read trace.
- The existing native mesh test passed 512 cases each at GCC -O0, -O2 and -O3 with explicit stack and buffer adapters. Sixteen independent GNU links verified ten relocations across eight layouts per object.
- All 80 other raw functions and the complete fitted object with 83 neighbors remained unchanged. The focused Make build preserved 1,475 object hashes, ELF, map, binary and progress. Native naming, assembly retention, staged coordinates and Debugger float checks passed.
- The recount remains 5,919/5,919 with no drift. The rebuilt 67,108,864-byte US ROM passed SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. The ledger now has 75,657 rows overall, including 68,612 in Game. The number of guarded functions remains 846.
