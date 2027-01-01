# Init audio record cleanup

[cleanAndDispatchAudioRecords](../../conker/src/init_B1B0.c#L1514)
now uses the same source layout for all three passes over the twelve
records. Placing each base assignment on the loop header line makes
IDO finish materializing the end address before the record base.

The only raw changes in the 50-function unit are the words and bindings
at +0x9C, +0xA0, +0x100 and +0x104. All four instructions now match
retail before relocation. The aliases for passes two and three still
need binding to the original base and end symbols. Removing both sets
of aliases shortened the routine from 376 to 356 bytes in a private
trial. Keep the independent address lifetimes.

Of the 18 ledger rows, ten change instructions and eight now change
only relocations. The README counts relocation changes as edits, so
the guard totals are unchanged. The regression checks both address
sequences and the exact split. It ran 120 guest cases per stream,
covering all 94 words, and 16 native flag combinations plus three
negative controls per optimization profile. No audio playback was tested.

The private object, ELF and code image matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines match. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

Private evidence is in conker/build/asm-5390-private.
