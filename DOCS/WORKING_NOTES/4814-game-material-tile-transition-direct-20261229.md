# Game material tile transition

[updateMaterialTileTransition](../../conker/src/game/generated_105760.c#L48) (func_150D83D8) now emits all 110 words and eight relocation sites directly. In state three, the unsigned counter update wraps before the signed comparison. The in-place subtraction mirrors the addition in state one. IDO now allocates the retail registers through the tile command store without any of the 16 guards from [Note 2742](2742-game-material-tile-transition-guarded-byte-match-20261128.md).

## Verification

After a US build, run `python3 -B scripts/verify-material-tile-transition.py` in WSL. The [verifier](../../scripts/verify-material-tile-transition.py) checks raw and fitted bindings, the linked and retail body, and the callback pointer at table index 19 (VA 0x8008420C, ROM 0x228CCC).

A private replay of the Note 2742 behavior and caller harnesses used retail, raw, previous fitted and newly fitted code. All 570 guest cases per stream passed, covering all 110 words and 342 fault positions. The original dispatch window passed 488 connected runs. This covers the caller window only.

Native 32-bit tests passed 1,732 cases per profile at -O0, -O2 and -O3 and rejected eight negative controls. The model excludes invalid float conversions. No live gameplay test was performed.

Independent fitting reproduced the entire nine-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
