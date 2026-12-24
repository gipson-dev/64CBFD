# Actor pool scans match without guards - 2026-12-24

The [owned object lookup](3773-game-owned-object-lookup-20261222.md) and [animation command 100](3923-game-carried-actor-events-20261223.md) already use indexed C access to D_800CC2D0. Removing eight and ten guards respectively keeps the array symbol and compiler offsets through the link. No C edits were needed.

The first element after slot zero is at +0x32C. The end of the scan is at +0x4F4C, the address of slot 25. Both routines skip that slot, though it can identify the owner. The remaining offsets are +4 for the type, +0x65 for the one-based owner and +0x218 and +0x232 for the fields written by command 100.

## Verification

Run `python3 -B scripts/verify-actor-pool.py` with the local US image, ELF, built objects, Unicorn and SDK32 toolchain.

- The raw and padded function bytes and relocations agreed. All 137 lookup words and 74 command words matched the linked and retail bytes after relocation. The two objects changed only in text addends, relocation entries and the associated symbol and string tables. Each former alias resolved to the corresponding array offset.
- Each routine passed 2,048 guest pool comparisons. The harness used direct lookup entry, both throw call sites and the command dispatch JALR with controlled registers and real delay slots. It checked the complete 26-entry array. The full dispatchers, live gameplay and hardware were untested.
- SDK32 tests ran 65,536 paired cases each at O0, O2 and O3 with undefined behavior traps. Each build rejected changes to the scan bound and payload assignment.
- An independent private link reproduced the original ELF. Make rebuilt both objects using three compiler invocations. The two production objects matched their predictions. The other 1,473 objects, ELF, map, extracted binary, progress files and 189,088 protected Game data bytes stayed unchanged. The follow-up dry run was current.
- All 541 original slots were verified with 136 retained assembly slots. The 5,915 linked C functions remain exact. The 67,108,864-byte US ROM passed direct comparison and SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,140 word guards across 1,676 functions and 4,239 guard-free functions (71.67% of 5,915).
