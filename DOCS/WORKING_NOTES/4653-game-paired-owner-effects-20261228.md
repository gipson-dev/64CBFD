# Paired owner effects direct match - 2026-12-28

[attachPairedOwnerEffects](../../conker/src/game/paired_owner_effects.c#L11) (func_1514D64C) now emits all 200 words with 13 relocation sites and the original 296-byte frame. This retires the remaining 14 guards for the [paired callback](2735-game-owner-packet-pair-callback-guarded-byte-match-20261127.md).

## Recovery

Store each size explicitly and pass each allocation result straight to the attach call, including null results. The two expired locals had enlarged the frame by eight bytes. The second packet uses 0.8f and 0.6f. IDO puts these in a separate pool which Make checks and binds to D_800A5DF8 and D_800A5DFC. Native builds read the named variables again after the first packet. The common packet types moved to the shared header.

## Verification

- Run python3 -B scripts/verify-paired-owner-effects.py in WSL. The verifier checks the dispatch entry at 0x8008AAA0, both literal words, fresh IDO output, fitted bindings, the linked function and US bytes at 0x17AAFC.
- The identical instruction stream passed 2,560 cases in each of two helper modes. Coverage included all 200 callback words, the 41-word allocation wrapper and 11 copy words. Native checks passed 229,376 cases per profile at -O0, -O2 and -O3 with eight negative controls. The final providers are simulated. No hardware or gameplay testing was performed.
- The extended owner packet and owner switch checks passed. The other 75 functions kept their code and bindings. Production matched the private object prediction and all 1,474 unrelated object hashes. Four of 20,292 ELF symbols changed order. Symbol contents, remaining ELF data, map, binary and progress CSV stayed identical.
- All 5,919 linked functions match without drift. The inventory retains 132 assembly entries. The entire 67,108,864-byte US ROM reproduced with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

4,963 functions are guard-free. The remaining 82,459 rows cover 956 routines (900 Game, 55 Init and one Debugger).
