# Debugger float registers - 2026-12-28

[drawDebuggerFloat](../../conker/src/debugger/debugger.c#L443)
(func_16000F8C) now emits 44 of 46 words directly with all 13 relocations
and the 88-byte frame intact. This reduces the four guards from
[Note 4694](4694-debugger-float-scheduling-20261228.md) to two.

The repeated unsigned divisions by one are an IDO matching idiom. IDO
folds them away and keeps the raw float bits in v1 and the mask in v0.
The load, mask and exponent shift no longer need guards. The compiler
doubles v1 in place at +0x54 and tests v1 at +0x58. Retail shifts v1
left into v0 and tests v0. The addition and shift both discard the sign
bit modulo 2^32. Neither temporary is an argument to the subsequent
format or draw calls. No divide instruction is emitted.

## Verification

The [verifier](../../scripts/verify-debugger-float.py) checks both words
and all guard metadata. It runs 6,144 guest cases each for raw and retail
code, covering the row boundaries, both signs, every exponent and three
fraction values. Testing only the replacement branch misclassifies the
smallest positive subnormal. Testing only the replacement shift
misclassifies negative zero. Both negative controls were detected.
The native harness passed 2,048 cases each at O0, O2 and O3 and rejected
omission of doubling in each profile. Drawing and formatting are modeled.
The other 22 compiler bodies and bindings were unchanged. Existing IDO
warnings remain. Live debugger display was not tested.

Independent fitting and linking reproduced the previous object and ELF.
Production verified 1,475 objects, 20,292 symbols, 850 native names, 132
retained assembly entries and 5,919 linked matches. The complete
67,108,864-byte US ROM matches SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
