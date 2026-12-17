# 3171 – Type 91 point particles

2026-12-17 · US Game · `func_151DC97C` in `conker/src/game/generated_209B50.c`

Slot 91 now matches retail after 30 guarded register changes. The compiler emits all 280 body words, with 250 passing through unchanged. A final zero word aligns the slot. The other two functions in the file still match in full.

## Call chain and behavior

`func_151DC8BC` creates type 0x5B and copies a point, a zero accumulator and a flag into the record at offset 0x28. The dispatcher `func_15149264` passes the record to the callback through `D_8008A4E8[91]` at `0x151492B0`. The pointer at `0x8008A654` agrees with ROM offset `0x22F114`. The callback has no return value.

The first float draw varies the emission rate. Each iteration above 1.0 generates two dimensions, two offsets, a particle parameter, two flag bits, secondary alpha, lifetime and a shared extent. The emitter copies the point once before the loop. With a clear flag it uses fixed colors. With a set flag it takes one extra integer draw per particle and uses the same index in both three-color palettes. The tables start at `D_800AB500` and `D_800AB50C`.

`func_15130280` receives a 112-byte descriptor and a request for a 16-byte extension. For kind zero it asks for 184 bytes in total. On success the emitter copies the extension to offset 0xA8. Each attempt consumes one unit from the accumulator, including a failed allocation.

## Match evidence

- The previous placeholder differed in 266 of 281 words. The slot spans `[0x151DC97C, 0x151DCDE0)` and ROM `[0x209E2C, 0x20A290)`. The 304-byte stack frame, 34 relocations and seven consecutive float literals are preserved. The Makefile binds this object's literal pool to `D_800AB528`.
- The guards change temporary register fields only, covering the palette copies, color loads and factory arguments. Word 200 supplies the group byte on the taken branch-likely path. Word 240 supplies it after palette selection. Both reach the store at word 243. The two guarded relocations retain the HI16 and LO16 bindings to `D_800AB50C`. No instructions were omitted or inserted. Both padders agreed. Fifteen GNU links at five placements passed, including a signed low-half boundary. All 30 stale-word and two stale-relocation controls were rejected.
- Raw compiler and retail streams each passed 1,939 behavior cases, 192 dispatcher cases and 1,728 connected cases. The latter used both original random generators, the kind-zero factory and `memcpy` with a simulated allocation leaf. All 751 paired access-fault checks agreed on observable state. Each stream executed 276 body words. Only the four divide-by-zero traps for constant nonzero divisors remained unreachable.
- Native SDK32 checks compared initialized fields in 253 cases at each of three optimization levels. The checks detected ten source mutations and 21 instruction mutations. The isolated and installed suites each passed 405 tests. Both tools namespaces passed focused checks, with 11,435 shared helpers and fixtures fingerprinted again.
- Only this object recompiled. The other 1,454 objects, 5,947 named functions and 189,088 protected data bytes stayed unchanged. The production ELF matched the independent link and complete prediction. The 859 changed bytes comprise 839 code bytes and 20 symbol and string table bytes. The follow-up build check needed no compiler invocation.
- Production ELF SHA-256 `8a3a0a9572c5080747a6fc610054a4d119f46fcfa21f6184289a0236e330b393`. Private archive SHA-256 `057127596f9bc75360a08c84e99bf49ba8a610b26fa03bc12cda8eef510c3f03`.

## Progress

Total **5,135 / 5,527 (92.91%)**, Game **4,462 / 4,854 (91.92%)**. Init remains at 492/492 and Debugger at 181/181. Address drift is zero. Another 116 matches reach 5,251.

The sampled host source still contains an empty callback. This work verifies the US decompilation only. It changes no PC port files, Release artifacts or saves.

The next candidate is `func_150F1170` in slot 76. All 16 direct calls have exact providers. The candidate remains uncredited pending separate qualification.
