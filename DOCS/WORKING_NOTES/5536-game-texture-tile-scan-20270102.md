# Texture tile scan

[findTextureTileRun](../../conker/src/game/generated_1C2C60.c#L113)
(`func_15195868`) emits all 71 retail words directly. Capturing the
signed stop opcode inside the scan restores both end-list comparisons,
as in [Note 5534](5534-game-activity-tile-origins-20270102.md). Keeping
a separate image key and reusing the command temporary as the tile
cursor preserve register allocation. The wildcard check still follows
the image and table reads. The final pair still reads both command bytes.

Only words 17 and 25 changed under the selected `-Wo,-nordstore`
profile. Both resource table bindings are intact. The default profile
manifest updates the scanner and whole-text digests only. In the
alternate preset profile the unused scanner shrank from 304 to 296
bytes. All 68 other functions kept identical bytes and relative bindings
in each profile. The fitted object and private ELF and binary match
baseline. Production retained all 1,502 tracked object hashes.

The [verifier](../../scripts/verify-texture-tile-scan.py) rejects ledger
rows and requires identical compiler, fitted and retail streams.
All 78 instruction contexts closed. Guest checks covered 636 cases
per body, 145 fault prefixes, 144 cases per body across two caller
windows and 108 cases per body across three rebase layouts. Native
tests exercised 12,288 finite streams per profile at O0, O2 and O3
with UBSan and eight effective controls. No full parent execution,
hardware or gameplay acceptance is claimed.

Game reaches 4,588 direct matches. Overall 5,223 functions now match
directly, leaving 696 guarded functions and 64,841 guard rows.
