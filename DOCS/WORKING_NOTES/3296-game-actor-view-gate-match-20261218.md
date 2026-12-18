# 3296 - Actor visibility

The aligned ROM census finds one direct call at 0x8EEB8 in `func_150619A8` and no literal pointers. The caller sets or clears bit zero at actor offset 0x2FA. The caller, `func_150229E4` and the recently restored `func_150A6360` all match retail in the production image.

The actor qualifies immediately if its radius is zero, its channel differs from 255, or the enabled override accepts it. Otherwise a zero sum of per-view bytes rejects it. A nonzero sum guarantees at least one view. The low nibble at 0x74 must be 15 to reach the distance tests. An enabled spawn point accepts actors strictly inside its horizontal radius. Otherwise the first view accepting the scaled position ends the scan.

The radius is an unsigned halfword at offset 0x2A from the pointer at 0x144. The current struct129 definition ends at 0x28. The recovery reads the retail offset directly and the native test supplies extended storage. The common header still needs independent evidence before changing its layout.

## Verification

All 190 words at ROM 0x8F8A4 match with a 104-byte frame. IDO emits 189 directly. Word 148 binds 20000.0f to D_80099694 at ROM 0x23E154 instead of the compact pool offset 8. The two earlier 0.05f constants are unchanged. All 22 relocation sites passed five layouts. The 88 other functions in the object were preserved.

Retail, compiler output, padded object and private Make each passed 528 guest cases and visited 180 words. The unreachable unsigned conversion correction and redundant loads account for the unvisited instructions. Native tests passed at -O0, -O2 and -O3 and rejected four mutations. Calls were simulated to verify arguments, ordering and early termination. These checks do not establish rendering behavior in play.

Production and private Make matched the independent ELF prediction. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes were preserved. ELF SHA-256 `78303e7bd913939c1ff724622ec53c4f8c6f9480cea71e3443c75d4f9938ef24`.
