# Game route progress - 2026-12-28

[advanceRouteProgress](../../conker/src/game/generated_B3020.c#L1449)
(func_15088A08) advances or reverses the four-node route window by one
step. The routine takes a record pointer and float delta in A0 and A1.
It returns the signed step and updates lap counters and timing records.
See Note 1543 for the original guarded version.

Moving the bytes in place preserves the old neighbors by shifting from
the destination end. The selector reads the new middle pair in travel
order. A pointer to 16-byte rows places the route base first in each
address addition. Reading the final byte again after each event store
preserves the observed behavior when the event aliases route storage.

IDO emits all 212 words and 26 bindings with a 24-byte frame. All 88
guard rows are removed. The compiler profile and assembly are unchanged.

## Verification

- Run python3 -B scripts/verify-route-progress.py under WSL after building.
  The script compares fresh IDO output to the fitted object and the US
  image, and exercises the connected selector. It covers 7,556 guest cases,
  36 caller windows at three call sites, 144 rebased cases, 1,355 fault
  prefixes and six zero-divisor rejections. Caller windows cover argument
  and return handling only. Gameplay was not tested.
- Native SDK32 passed 72,867 cases per profile at -O0 and -O2 under UBSan
  including all tick halfwords. Ten negative controls were rejected.
  Native naming verified 821 symbols.
- Only this function changed among 70 symbols in both compiler profiles.
  The independent object and ELF matched their predecessors byte for byte.
  Production preserved all 1,475 object hashes, 20,292 symbols, map, binary and progress CSV.
- All 5,919 linked functions match without drift. The assembly inventory
  retained 132 entries. The complete 67,108,864-byte US ROM verified
  against SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
