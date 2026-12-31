# Actor bound burst profile - 2026-12-31

[emitActorBoundBurst](../../conker/src/game/generated_E4070.c#L720)
is the native name for func_150B7B40. The existing C body emits all
484 words with the primary options plus -Wo,-rege,7. Make selects this
function alone from the branch object. The separate paired compilation
for func_150B6E3C, the literal unit and the table relocation order stay
intact. The primary stream is 483 words. The selected and retail frames
are both 616 bytes with the same private object layout.

The first 53 words now match directly. The old insertion at 0x54 is gone.
327 replacement rows remain, down from 330. The regression checks all
42 relocation sites by count and compares unbound changes to the ledger.
No additional function receives matching credit.

## Verification

- The selected and retail streams agreed across 257 symbolic paths using
  the same 13 private object locations. Each reached 483 words. The only
  unvisited instruction in each stream loads the upper half of 1.0f.
- Each passed 129 guest cases with 4,160 provider calls. The original
  252-word caller at 0x1507D754 passed 128 cases per stream with the
  saved registers, caller memory and return value checked.
- The native harness used the archived declarations and a body verified
  against current C. It passed 129 cases per profile at -O0, -O2 and -O3
  and rejected eight mutations. Providers are modeled. This does not
  establish hardware, exception or interrupt behavior.
- Tools 3399e54d adds the regression. The 11 scheduling tests passed
  against the stable production ELF. An earlier overlapping run had
  symbol lookup errors during the rebuild.
- Private and production owner objects matched. All 1,475 object hashes,
  ELF, map, binary and progress CSV were preserved. The recount returned
  5,919 exact functions and zero drift. Native name, Debugger float,
  assembly retention and guard audits passed. The 67,108,864-byte US ROM
  matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Other screening

For loadMainResource, -Wo,-noprecolor moved six cleanup differences to
five new differences at 0x388 through 0x3A0 including two address loads.
Keep its current profile while looking for a C form that preserves the
first cleanup sequence and fixes the remaining argument transfers.
