# X-axis point interpolation

[func_151B48DC](../../conker/src/game/generated_1E0560.c#L596) initializes
ten positions. It snapshots both X coordinates before writing point zero,
then reads the scale. Computing the step as `-(start - end) * D_800AA3C4`
preserves signed zero. Each addition rounds separately. The function
clears flag bit 1 and leaves every velocity untouched.

## Compiler output

The initial assignment to zero is separated from the endpoint loads by
a jump that IDO folds away. Seeding points zero and one leaves eight
iterations. IDO emits a 44-word leaf with the retail scale relocations
at +0x0C and +0x20. The previous 46-word body required two omissions.
The 24 remaining substitutions cover register allocation and scheduling
of independent stores and loop arithmetic. This routine still uses guards.

## Verification

Run `PYTHONPATH=. python3 -B scripts/verify-x-axis-point-line.py` after
building the US target. The verifier uses the actual owner header and
the SDK32 layout. It checks all 24 substitutions individually by changing
a source word and requiring the padder to reject it.

- Both 44-word streams passed 7,758 paired cases, including scale aliases.
- The caller dispatched or skipped the routine correctly in 12 cases.
- Each of -O0, -O2 and -O3 passed 8,676 native cases and rejected three
  negative controls. The tests classify arithmetic NaNs without asserting
  hardware payload or FCSR behavior.
- The isolated Make build kept all 1,475 object hashes, the linked ELF,
  binary, map and progress file unchanged. The recount found 5,919
  exact matches and zero address drift. The complete 67,108,864-byte
  image matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

## Production verification - 2026-12-31

The production Make rebuild reproduced all 1,475 object hashes, the ELF,
map, binary and progress file. The linked recount and full US ROM check
confirmed the isolated results above. Game now uses 63,129 guard rows.
The total fell from 70,035 to 70,013, with 802 functions still guarded.
