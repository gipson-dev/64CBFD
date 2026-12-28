# Game path node offset - 2026-12-28

Game opcode 0xA8 dispatches to func_15078544 (writeRotatedPathOffset) via
0x800869D0. See note 2236 for the original guarded recovery. The callback
takes no arguments and writes the next node's X, Y and Z halfwords.

Keep the unsigned command byte in a signed word for mode extraction. Save
the target coordinates before decoding the signed offsets. Compute both
rotated coordinates before writing X, while reloading the live path, actor
and index for each store. This removes both late loads and preserves the
retail behavior even when a store aliases a private temporary.

IDO emits 150 words instead of 152, with the 0x50 frame and 31 relocations.
Only offsets 0xAC, 0xB0 and 0xB4 reorder the mode shift and independent X/Z
loads. The guard count falls from 132 to three. No conversion or direct
match credit changes.

## Verification

- Run python3 -B scripts/verify-path-node-offset.py in the checkout under
  WSL. An optional first argument supplies the previous ELF for comparison.
  The run used the frozen ELF from 4746. Fresh compiler output, fitted code
  and original assembly each passed 348 guest cases and the private alias
  check. The dispatcher ran 138 times with 126 calls. A separate check
  passed 16 rebased cases across the signed low-half boundary.
- SDK32 passed 333 cases and rejected 14 mutations per profile at -O0,
  -O2 and -O3 under UBSan. Native naming verified 820 symbols.
- Only this function changed among 210 raw owner functions. The same 11
  compiler diagnostics remain. Independent fitting and linking reproduced
  the previous object and ELF byte for byte. Production preserved all
  1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
