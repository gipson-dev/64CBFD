# 3208 - Camera view update

The caller `func_15122AE0` passes the camera in the delay slot at 0x15122BD8. The routine snapshots position and target vectors, selects the view tables and either resets or blends the projection offsets. The actor field at 0x78 is one unsigned byte. The previous draft read two bytes.

`func_1510B128` takes the view index, two offsets, the scale at 0x84 of a 0x180-byte record and a near fallback of 16 or 0. The unsigned slot local preserves the delay-slot move. Reset runs the mode dispatcher twice more and repeats the radius update sequence.

## Verification

- All 261 words match directly from IDO, through assembly processing and after padding. All 53 relocations agree with retail assembly at five link layouts. No guards were added. The other 44 functions and data pools stayed unchanged.
- The MIPS interpreter entered through the retail call at 0x15122BD4 for 2,048 cases. The original, compiler output, padded object and private ELF agreed on calls, writes and register preservation. Only word 120 was skipped by the branch sequence.
- Native 32-bit C replay passed at -O0, -O2 and -O3. Six negative controls failed as expected. Downstream calls were simulated, including actor assignment and camera flag changes. Gameplay remains untested.
- Private and production Make matched the predicted ELF. All 1,454 other objects, 5,947 other named functions and 189,088 protected bytes stayed unchanged.
- Production ELF SHA-256 is `d82edf1f4b4ea9df8b618beaa157268029ecfd14d6280bb99e1b475031ec5394`. Private archive `view-qualified.zip` has SHA-256 `a5c181450663cdbd86d34d51a036435f8c44a19968770f31a8915060bd37f6eb`.

## Handoff

The recount gives 5,172 / 5,527 overall (93.58%) and 4,499 / 4,854 Game (92.69%). Init and Debugger remain exact with zero address drift. Another 79 matches reach 5,251.

Three callees still differ. Start with `func_151287E0` (308 words), called with the camera and two zeros when the halfword at 0x7F4 is zero. Then investigate `func_15128CB0` (772 words) and `func_1512E8E0` (1,352 words).
