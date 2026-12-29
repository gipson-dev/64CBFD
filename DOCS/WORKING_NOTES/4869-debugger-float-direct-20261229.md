# Debugger float display matches directly

[drawDebuggerFloat](../../conker/src/debugger/debugger.c#L443) (func_16000F8C) now matches all 46 words, 13 relocations and the 88-byte frame under the existing compiler profile. This resolves the two instructions in [Note 4787](4787-debugger-float-registers-20261228.md). Repeating the unsigned shift in a zero product lets IDO reuse the shifted value in v0. IDO emits one shift and one branch at +0x54 and +0x58 and removes the zero product. Discarding the sign lets both zeros reach the normal formatter.

The [verifier](../../scripts/verify-debugger-float.py) requires zero guards and identical raw and fitted code. It checks the entire linked Debugger section against the US image and runs 6,144 cases each for the compiler and retail versions. Deliberately mismatched shift and branch instructions fail for the smallest positive subnormal and negative zero. The native fixture tests 2,048 inputs at each of -O0, -O2 and -O3 and detects removing sign handling at each level.

All 181 converted Debugger functions are guard-free. The assembly inventory retains func_16003650 for its CP0 TLB operations. No conversion credit changed.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
