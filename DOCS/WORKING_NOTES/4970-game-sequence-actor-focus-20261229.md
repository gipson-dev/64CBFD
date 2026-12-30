# Game sequence actor focus

The sequence query at `func_15021DB8` now has the native name
`querySequenceActorFocus`. It scans enabled channels for the first matching
actor and writes either a focus vector or three direct outputs. The six
arguments and the ordered writes from Note 3006 remain unchanged.

## Loop recovery

The count comes from a byte and the existing positive-count test excludes
empty groups. This lets the loop process the first slot immediately and
test the incremented index against the last slot, count minus one. IDO
now emits the retail signed comparison and branch with the pointer advance
in its delay slot. All three sentinel stores retain XYZ order.

The 155-word slot has 78 direct words and 77 guarded words, down from
130 guards. The two literal relocations still require binding even though
the bound sentinel load matches. The eight-byte frame is unchanged.
Run `python3 scripts/verify-sequence-actor-focus.py` under WSL with a US
build to check the raw compiler output, guard table, 24 relocation sites,
literal, loop tail and linked retail bytes.

## Evidence

- The existing focus model checked 188 cases against both raw and retail
  instructions, including public writes, return values and saved registers.
- The SDK32 fixture passed 63 vectors across three call paths at O0, O2
  and O3 for 567 calls. Six negative controls detected wrong results.
- The private padded object matched all original bytes including 56
  neighbors. The independent link matched the 3,208,096-byte ELF.
  Production Make preserved all 1,475 object hashes, map, binary and progress.
- All 5,919 converted functions matched with zero address drift. Of these,
  845 use guards. The 75,459 rows include 72,608 modifying and 2,851
  check-only entries. Game accounts for 68,414 rows.
- The complete 67,108,864-byte US ROM passed verification with SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

This is a compiler scheduling change. No gameplay or hardware test is claimed.
