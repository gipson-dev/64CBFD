# Selector and camera query switches match without guards - 2026-12-24

The command and query tables in each object occupy consecutive retail addresses. Binding the sections to their first tables preserves IDO's offsets without moving any C code.

| Query | Section base | Query offset | Query table | Words |
| --- | --- | --- | --- | ---: |
| `func_1509C7C8` | `jtbl_8009E440` | 0x18 | 0x8009E458 | 77 |
| `func_1509759C` | `jtbl_8009DED0_game` | 0x68 | 0x8009DF38 | 127 |

Each query loses its last guard. The camera query retains compiler relocation order. The preceding command handlers `func_1509C440` and `func_15096D78` lose two redundant bindings each and retain 20 and 31 guards respectively.

## Verification

- Run `python3 -B scripts/verify-query-switches.py` from the repository root in the build environment. It recompiles both units in scratch space, checks every query word and relocation, tests signed carry and compares all 43 table destinations against the linked and extracted US images. The preceding scene handler's existing insertion at +0x2F4 shifts two destinations by one word.
- Private and installed guest checks covered all query instructions across 4,765 selector cases and 3,840 camera cases. Native checks used private copies of the historical harnesses updated for signed selector parameters and the current camera event structure. They passed 4,744 defined selector cases and 893 camera cases per optimization profile. Invalid selectors were tested only in the guest model. Hardware and gameplay were outside these tests.
- Production Make compiled both objects and matched the private predictions. Of 1,475 objects, only the two expected objects changed. Only ELF symbol and string tables differed, with unchanged symbol identities. The map, extracted images, progress files and 189,088 protected data bytes remained intact. The follow-up dry run was current.
- The 541-slot audit still retains 136 assembly functions. All 5,915 linked C functions matched. The complete 67,108,864-byte US ROM matched directly and by SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. There are 97,009 guards across 1,659 functions.
