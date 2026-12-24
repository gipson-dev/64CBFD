# Paired point emitters match directly in C - 2026-12-24

Both routines pass `(s32)(u8)mode` at the selector and effect calls. Making the integer promotion explicit allows IDO to reuse the saved low byte without reserving another local. Both frames now measure 88 bytes. This removes 21 guards from `func_15146BF8` and two from `func_15146D60`. A byte cast alone failed to reproduce this layout.

## Verification

- Run `python3 -B scripts/verify-point-emitters-15146bf8.py` from the repository root after linking. The unpatched IDO owner matches all 90 and 73 retail words after binding relocations. The private padded object matched the production object before installation.
- The flagged routine passed 32,768 cases per stream and 256 connected wrapper cases. The two retail wrappers supply flag values zero and one. The second routine passed 3,328 mode and conversion cases, 144 alias cases, 48 connected interval helper cases and 192 dispatcher window cases per stream.
- The native 32-bit harness runs 15,360 combined cases per profile at -O0, -O2 and -O3. It checks slot selection, provider mutations, scaling and the 114/115 boundary. Helper calls are modeled. The tests cover bounded floating-point behavior and do not establish hardware exception flags or gameplay.
- Make rebuilt one owner. All 1,475 object hashes, the linked ELF, map, extracted binary, progress files and 189,088 protected Game data bytes remained unchanged. A follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,621 word guards across 1,776 functions and 4,139 guard-free functions.
