# Attached point effect setup

[spawnAttachedPointEffect](../../conker/src/game/generated_1C0B10.c#L32)
(func_15193660) initializes field70 and the first color on the same
source line. In the paired compiler profile this places the immediate
33 at +0xAC directly. The immediate 255 now occupies +0xA8, so its
expected value changes in the ledger. The two remaining scheduling
guards exchange that immediate and the high half of D_800A81E0.
Six more guards exchange f0 and f14. No C tokens changed.

The [verifier](../../scripts/verify-attached-point-effect.py) checks
the direct word, all eight guard sites, 20 relocation bindings, the
101-word retail slot and 63 ordered observations.

## Verification

- All 336 native cases and nine negative controls passed per profile
  at -O0, -O2 and -O3. The model covers 118 initialized payload bytes.
- Three callers passed 648 cases. The guest tests covered 3,561 cases
  and 125 access prefixes. The connected replay passed 112 cases and
  executed 258 non-trap helper words. No live gameplay test was run.
- The private fitted object, ELF and code image matched production.
- Targeted Make preserved all 1,475 object hashes, ELF, map, binary and
  progress CSV. All 5,919 linked routines match. The complete US ROM
  retained SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5404-private. The additional
register, assignment and line placement screens did not reduce this
routine below eight differing words and bindings.
