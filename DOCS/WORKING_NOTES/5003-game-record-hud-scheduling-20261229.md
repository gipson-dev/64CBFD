# Game record HUD scheduling

[drawSelectedRecordHud](../../conker/src/game/generated_215960.c#L1461)
is the native alias for `func_151EC3E8`. When the display is disabled,
reset the fade ramp and use the shared return path. IDO emits 152 words
instead of 153, eliminating the need to delete a word during fitting.
The remaining 41 rows handle ramp addressing, branches and temporary
register scheduling. The callback still reloads the selected record after
rendering because a helper can change it.

[The verifier](../../scripts/verify-record-hud.py) checks fresh IDO
output, relocation and guard entries, the fitted object and the linked
retail slot. It uses the N239 local fixture for the existing HUD models.
All 152 words ran in 864 paired MIPS cases. Native SDK32 passed 1,696
cases per profile at -O0, -O2, -O3 and LTO and rejected eight controls.
The separate dispatcher replay passed 1,728 cases through callback slot
three in `func_151E8620`, including null callbacks and capacity checks.
Renderer services were simulated. No gameplay test was run.

The focused Make rebuild preserved all 1,475 object hashes, the map,
binary, ELF and progress. The US ROM matched all 67,108,864 bytes with
SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
