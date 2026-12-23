# Terrain height queries - 2026-12-23

The two direct calls to func_15044ED0 at 15045358 and 150467BC come from func_1504530C and func_150466F8. Both use the existing position, threshold and HeightResult71820 interface in generated_71820.c.

The context 0 query truncates X and Z, then chooses the lowest candidate at or above Y. Equal heights keep the first triangle. The function writes the indexed vertices and metadata before testing the threshold. A selected triangle above the threshold returns zero with those writes intact. An invalid initial range or no selection clears flag bit 1. The opposite query func_150450CC tolerates a missing metadata table. The two context 3 queries use byte offsets for vertices.

Separate candidate and vertex loop indices let IDO reproduce more of the retail register allocation. The table counts guarded instructions in the production CSV.

| Function | Words | Before | After |
| --- | ---: | ---: | ---: |
| func_15044ED0 | 127 | Assembly | 16 |
| func_150450CC | 144 | 30 | 23 |
| func_15045384 | 114 | 15 | 6 |
| func_1504554C | 114 | 15 | 6 |

The recovered routine uses six guards for vertex pointer scheduling and ten for metadata and flag stores. Its 12 relocations are unchanged. Across all four functions 25 old guards were removed and 16 added, bringing the project to 93,532.

## Verification

- Each routine passed 1,440 guest cases on each of retail, raw compiler and padded code with the query providers controlled. Cases cover ties, empty and negative counts, thresholds, flags and metadata.
- Each routine passed 65,536 native cases at each of -O0 and -O2. Both builds rejected six deliberate mutations.
- The production Make run ignored Makefile and guard CSV timestamps after checking that only this owner changed. It compiled generated_71820.c and preserved all 1,475 code and data object hashes, the ELF, map and 189,088 protected bytes. A second dry run was up to date.
- All 5,763 converted functions matched with zero address drift. All 541 original slots verified. The 288 remaining assembly slots span 241,048 bytes and include 150 Game frames for further review.
- The independent US cartridge build matched all 67,108,864 bytes and SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host-port or gameplay testing was performed.
