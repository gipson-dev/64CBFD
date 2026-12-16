# 3140. Script action 41 submits four resources

16 December 2026 · Game · `generated_1188E0.c` · `func_150EB8C4`

The previous placeholder returned zero. The recovered routine starts the shared effects, prepares a 124-byte descriptor and submits four resources in table order. It returns the fourth result, even when an earlier submission failed. All **239 words** match retail directly from C. All five slots in this file now match the original 2,704 bytes.

## Call path and behavior

- The dispatcher `func_1509D780` calls this routine at `0x1509D7B0`. The recovered interface is `s32 func_150EB8C4(void)`. The interpreter publishes the result through `D_800D3848` and the destination referenced by `D_800D384C`.
- Positions come from `D_800A14A8` and the resource IDs from `D_800A14D8`. Each iteration draws fresh direction, speed, acceleration, rate and lifetime values. There are 31 random draws overall. The non-IDO branch sequences calls explicitly because C permits different argument evaluation orders.
- The descriptor retains eight incoming bytes at offsets 89–91, 105, 107, 113 and 118–119. Clearing the whole structure would change the copy. The MIPS tests compare these bytes. The native tests compare the initialized fields only.
- The caller and eight of nine distinct helpers are byte-exact. The factory `func_1513264C` still differs at 184 of 256 words. The guest tests use its original instructions. This change earns one match.

## Verification

1. The raw object has a 272-byte frame and 39 relocation sites. Ten links across five placements passed. The Makefile binds this file's literal pool at `D_800A14EC`. No instruction guards, insertions or omissions were added.
2. A first scratch link named four separate literals. It differed at 35 metadata bytes. Representing the references as offsets 0, 4, 8 and 12 from the same base resolved the ordering difference. The independent substitution link, predicted ELF, private Make and production Make now agree across the entire image.
3. Relative to the previous build, 837 bytes changed. The routine accounts for 749 and the symbol and string tables account for 88 (33 and 55 respectively). Thirteen symbols changed order. Only this function changed size. The ELF did not grow. All 1,454 other objects, 5,947 other named functions and 189,088 protected data bytes stayed fixed. The production build preserved the Makefile timestamp to limit recompilation to the changed source. One IDO compile ran and the subsequent dry run scheduled none.
4. The guest runs exercised the interpreter, dispatcher and loaded-resource path with controlled allocation, copy and vector helpers. All 16 success and failure combinations passed at two stack alignments. The traces reached 233 words. The unsigned radius is always 200–255, excluding the negative conversion path. Both division checks use nonzero divisors. All 70 instruction mutations were rejected.
5. The 32-bit native checks passed all 16 combinations at both `-O0` and `-O2`. The private and installed suites each passed 302 tests. The distance spring test now uses a boundary independent of the replaced stub. Both tools layouts passed their shared checks and 11,405 unchanged helper and fixture files were fingerprinted.
6. The scoped Graphify update checks the caller, 17 outgoing call sites and three previous bindings. It retains all 111,124 previous node IDs. The separate host-port inspection found a stub in `recomp_scene/drawroot_out/.c`. Its active use is unconfirmed. No host build or gameplay test was performed.

## Production recount

Total **5,104 / 5,527 (92.35%)**. Game **4,431 / 4,854 (91.29%)**. Init **492 / 492** and Debugger **181 / 181**. Zero address drift. All 423 remaining differences are in Game. Reaching 5,251 requires 147 more matches.

- Production ELF SHA-256 `d2034111a0e3257ed1575935ced1381268ead52bb3d53bdbf02e2f715abb4ff2`
- Private evidence ZIP SHA-256 `faf0e4aee2c949a2ed9089eedb08d3e22640f00b189b1659b43c4e2085c3bf2a`

Next inspect `func_150F2A60` in `generated_11FF10.c`. The original frame-layer callback table points to this slot at `D_8008CD04[22]`.
