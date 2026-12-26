# Motion effect guard reduction

[Note 2469](2469-game-motion-effect-literal-recovery-and-guarded-match-20261115.md) documented 22 word guards for func_150C2C00. The native alias is emitMotionGatedEffects. Separate X, Z and squared length variables recover the floating-point registers. Writing the packet codes before its float fields and initializing value3C before value40 recovers the constant schedule. The heading coefficients remain binary32 literals.

The 243-word function now emits 234 words directly. The nine remaining guards exchange the live owner and motion pointer registers S2 and S3 at seven instructions and reorder two prologue saves without changing their stack homes. The function retains its 232-byte frame and all 58 relocation sites. No change to compiler-only function counts.

## Verification

The tools change [d703335c](https://github.com/gipson-dev/64CBFD-Tools/commit/d703335ce4266e876af48e0de191c851267792a6) gives Make an explicit --motion-xz fingerprint. Both old and new objects passed their own profile and failed the other. The same 80-byte read-only literal pool and relocation manifest remain mandatory.

Run python3 -B scripts/verify-game-motion-effect-guards.py with the pinned tools. It compares fresh raw, fitted, ELF and US bytes, checks the register exchange, and rejects altered body, pool and relocation inputs. The motion suite passed 864 finite cases per stream, eight alias scenarios, 146 exceptional cases comparing retail and fitted code, 481 access prefixes and 576 dispatcher cases. The guest covered 241 of 243 words. SDK32 passed 864 cases and eight negative controls at each of -O0, -O2 and -O3. Guest exceptional and alias cases do not establish native or hardware behavior. No gameplay run.

The other 17 functions retained their raw code and relative relocations. Independent padding and assembly reproduced the fitted object. Focused Make preserved all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe warnings remain. All 5,919 linked C functions match without drift. The retention audit passed for 132 assembly slots. The complete 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

91,241 guard rows remain across 1,191 functions, including 1,132 Game, 58 Init and one Debugger function.
