# Column walker register allocation

The [allocation screen](5424-ido-allocation-screen-20270101.md) identified
a smaller guard set for func_15169070. A separate -Wo,-regr,8 compile
supplies only this 124-word function in game_1944C0. The primary compile
still supplies the rest of the object. Both compiler logs have the existing
pointer and integer warning at line 387. The C body is unchanged.

The walker retains its 88-byte frame and the direct descriptor setup
from [Note 5397](5397-game-init-line-scheduling-20270101.md). The ledger
falls from 16 rows to 10. Two rows change the row-end relocation target
from D_800DCE50 to D_800DD190. Eight instruction differences remain at
the end of the row loop and in the column limit calculation. Across 120
private source forms and four profiles, none improved on ten.

## Verification

Run `python3 -B scripts/verify-render-list-setup.py` from the repository
root under WSL. It compiles both profiles and checks the affected slots,
including guard locations, relocation names and linked bytes.

- The guest oracle ran 1,858 cases per stream and 36 independent rebases.
  Only word 75 was unreachable. Tests included all opcode and signed depth
  bytes, recursive callbacks and live continuation changes.
- All 360 caller checks passed across three windows. The wrapper and
  assembly parent remained byte-exact. Only the caller windows were
  exercised in the parent.
- SDK32 UBSan passed 1,206 cases and 12 negative controls per profile
  at -O0, -O2 and -O3. No hardware equivalence claim is made.
- The private fitted object, ELF and binary matched. Targeted Make retained
  all 1,475 production object hashes, ELF, map, binary and progress CSV.
  All 5,919 linked functions matched. The complete US ROM retained SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Scale matrix follow-up

The two stores in func_150A7CB0 still differ after varying final-row
assignment order, volatile accesses, constant lifetimes and block boundaries.
The compiler can recover the return delay slot with volatile accesses but
moves the constant load later. Keep the existing source and both guards.

Private evidence is in conker/build/asm-5438-private.
