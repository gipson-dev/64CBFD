# Game linked matrix offset

[transformLinkedMatrixOffset](../../conker/src/game/generated_1E37D0.c#L666) (`func_151B76CC`) now emits all 74 words and both relocation sites directly from C. This retires all 38 guards from [Note 2280](2280-game-linked-scaled-matrix-match-20261111.md).

The owner, auxiliary link and matrix source are read through the existing types. Giving the auxiliary pointer, link and source separate local names before declaring the matrix restores the 120-byte frame. IDO places the matrix at sp+0x2C and saves the source at sp+0x6C. The X scale applies to rows zero and two, the Y scale to row one. The transform still uses the local offset (0, 0, -250).

## Verification

- Run `python3 -B scripts/verify-linked-matrix-offset.py` after building. It checks that no guards remain and compares the raw object slot, relocation sites, linked bytes and US reference bytes at ROM offset 0x1E4B7C.
- Both private and installed checks passed 600 finite guest cases per stream, covering all 74 words and the owner/output alias. The argument windows from func_151B7328 and func_151B77F4 each passed 300 cases. The historical harness uses temporary objects and modeled helpers. These checks do not exercise either complete parent or gameplay.
- A private copy of the native harness adapted to the current pointer types and output expression passed 600 cases and rejected nine mutations at each of -O0, -O2 and -O3 with UBSan.
- The complete 17-function object was identical. Focused Make retained all 1,475 object hashes, ELF, map, binary and progress CSV. Existing recipe and pointer conversion warnings remain.
- All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,426 guard rows remain across 1,009 Game, 57 Init and one Debugger function.
