# Record position query matches without guards - 2026-12-24

[Note 2140](2140-game-record-position-query-match-20261106.md) recovered the 812-byte query and its 888-byte frame. Casting the record base to u32 for both address sums now gives IDO the retail ADDU operand order at +0xB4 and +0xD8. All 72 words of `func_150A3194` match directly. The offset still advances by 52 bytes. Success reloads the base after the provider call, so a changed table affects the returned pointer.

## Verification

Run `python3 -B scripts/verify-record-position.py` with the local ROM, ELF and 32-bit toolchain. The relocated compiler output matched the linked and retail slots.

- Each stream passed 1,690 guest cases, 192 alias and stack cases, 128 cases across four caller windows and 56 cases with the original provider in geometry modes 2 and 3. The tests also checked 187 interrupted memory accesses and five bindings across three link layouts.
- Native tests passed 5,070 executions across three profiles and detected eight faulty variants. Native address sums stayed within signed 32-bit range. Guest results do not establish portability for arbitrary addresses or unbounded tables.
- Make compiled generated_CDE80.c with both the normal and paired profiles. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,217 word guards across 1,694 functions and 4,221 guard-free functions (71.36% of 5,915).
