# Swimming and actor input - 2026-12-31

Make selects two functions from one additional compilation of
[game_77AD0.c](../../conker/src/game_77AD0.c) with
`-Wo,-noprecolor,-nordstore`. The actor dispatcher keeps its existing
optimization limit. No C body or handwritten assembly changed.

| Native name | Function | Primary to selected words | Frame bytes | Relocation sites | Guards before and after |
| --- | --- | --- | --- | --- | --- |
| updateSwimmingMotion | func_1504B0FC | 591 to 591 | 120 | 41 | 76 to 40 |
| updateActorInputPhase | func_1504BE2C | 146 to 147 | 40 | 14 | 101 to 55 |

The actor input profile fills the slot without the previous inserted
argument save. Both functions still rely on register and scheduling
replacements. Tools commit 0012f3c2 checks each unbound difference and
binding, the primary swimming schedule, fitted objects, linked slots,
retail calls and execution traces. All four tests passed.

## Execution checks

- Swimming passed 1,024 guest cases with each of two incoming pitch
  setups. Both native profiles (-O0 and -O2) matched the seeded traces.
  Three mutations changed the results. The native pitch policy in
  [Note 3566](3566-game-swimming-match-20261220.md) is unchanged.
- The selected and retail actor handlers passed 909 guest cases each.
  Eight relocation probes passed. The 30-word retail caller window
  matched the ELF. Across the selected and retail streams, 768 window
  runs entered the handler 512 times. The native harness passed 845
  cases per profile at -O0, -O2 and -O3 with 14 mutation controls.
- The caller keeps its input, magnitude and output at separate stack
  offsets 444, 436 and 407. An artificial pointer into the incoming
  argument home at sp+4 exposes a raw save-timing difference. The
  fitted routine matches retail on that case. Neither hardware nor
  gameplay was tested.

## Production checks

The private object and all 1,475 production object hashes matched.
ELF, map, binary and progress CSV were unchanged. The recount found
5,919 linked matches with zero drift. Of 69,555 rows, 66,851 modify
output and 2,704 only check it. Native names, Debugger floating point,
assembly retention and guard counts passed. The complete 67,108,864-byte
US ROM matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

The sampled Init profiles yielded no smaller guard set for the equal-size
outputs checked. The channel and sequence experiments remain private.
