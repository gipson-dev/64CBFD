# 3204 - Camera arcsine

`func_15048C30` takes a single float and returns radians. Both `func_15122170` and `func_15048FC8` divide into the first floating argument register in the call delay slot. The helper returns tiny inputs unchanged, including signed zero. It evaluates a rational approximation below 0.5 in magnitude, uses a double-angle identity in the middle interval and switches to a half-angle square root near either endpoint. NaNs and out-of-range values return positive zero.

## Verification

- IDO produced all 188 words and 34 relocation sites directly from C. The nine neighboring functions stayed unchanged. No patches or build changes were needed.
- Independent assembly and C links agreed at five symbol placements. The guest simulation exercised 187 of 188 words over 4,096 cases. Retail, compact and padded executions agreed. The largest observed in-domain error against mathematical arcsine was below 0.00000049 radians.
- The 32-bit native harness reproduced all result bits at -O0, -O2 and -O3 and detected six deliberate mutations. Hardware exception behavior and gameplay remain untested.
- Private and production Make builds matched the predicted ELF. All 1,454 other objects, 5,947 other named function bodies and 189,088 protected data bytes stayed unchanged.
- Production ELF SHA-256 is `f2b35d10717d789b3b8596196ae4231c9db5aaf36d365cbd253cb795c50954b3`. The private evidence archive `asin-qualified.zip` has SHA-256 `8344b3d85d584059b3f1d74276da1346120c8b454377a70dd83ea8217530f0c9`.

## Handoff

The recount gives 5,168 / 5,527 overall (93.50%) and 4,495 / 4,854 for Game (92.60%). Init and Debugger remain exact. Address drift is zero. Another 83 matches reach 5,251.

Keep `func_1512E140` open. The N571 private investigation found a stack read that can affect the spring update. Resolve the inherited value before counting that routine. Check the switch input producers for `func_1512DEA4` next.
