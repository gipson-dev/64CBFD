# Note 3353 - Camera-facing strip vertices

The retail table entry at `0x80089E98` points to `func_150D2D6C`. No direct Game JAL was found. The routine requests a four-vertex buffer for a view and returns null when the request fails. It initializes both buffers from the template on first use. The cross product of the endpoint delta and the vector from the camera to the midpoint gives the width axis. A zero-length axis collapses the strip. The function updates vertex positions, flags and S coordinates and returns the original buffer pointer.

## Match

All 260 words compile directly from C with a 152-byte frame. Keeping the camera pointer before the vector locals fixed two pairs of stack accesses around memcpy. Separate square root and division steps and three integer zero assignments preserve the IDO floating-point schedule. All five call relocations passed seven placements. The other five functions retained their code and bindings. No new word guards or build rules were needed.

## Verification

Retail and candidate MIPS agreed on 2,048 cases across four views and both buffers, including 158 failed allocations. The harness controlled allocation and camera data and ran retail memcpy, camera lookup and cross product. Native 32-bit GCC at O0 and O2 reproduced both buffers after endian conversion of written halfwords. Four deliberate mutations changed the results. No live rendering test was performed.

The first production dry run proposed 416 compiles after a comment-only Makefile edit in the prior task. Verified the rules against the previously built copy and restored the saved Makefile timestamp. The subsequent build compiled only the target source.

The independent prediction changes only the target slot and its symbol size. It agrees with the isolated and production Make builds on ELF SHA-256 `78c89a6c66362672b2fa4fb33b243f7cc61712fe186d3a5f4dcd8c89d485cdf3`. All 5,947 unrelated functions and 189,088 protected bytes stayed fixed.

Total 5,315 / 5,526 (96.18%). Game 4,642 / 4,853 (95.65%).
