# Game attached emission - 2026-12-28

[emitAttachedPointEffects](../../conker/src/game/generated_1D0840.c#L772)
(func_151A4A38) now emits all 170 words and six relocation sites directly.
Moving the field2C assignment immediately after the position copy lets IDO
load the floating constant before reloading the angle at offsets 0x1D0
and 0x1D4. This removes both guards from
[Note 2504](2504-game-attached-point-emission-callback-full-recovery-and-guarded-byte-match-20261116.md).
The 168-byte frame and all 22 neighboring functions are unchanged.

## Verification

The [installed verifier](../../scripts/verify-attached-emission.py) compares
fresh IDO output, fitted code, linked ELF and US image. Each stream passed
1,248 cases covering all 169 reachable words with matching floating-point
operation order. The connected emitter chain passed 480 cases per stream.
All 45 dispatcher words were exercised across 384 cases per stream.

The native fixture now maps the guest matrix address to a 256-entry array
for the pointer interface from [Note 4050](4050-game-actor-matrix-query-20261224.md).
Both the original integer interface and current pointer interface passed
1,216 cases at O0 and O2 and rejected eight mutations each. The 32 endian
alias cases remain guest-only. The matrix query verifier also passed.
External services were modeled. No live gameplay was evaluated.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 844 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
