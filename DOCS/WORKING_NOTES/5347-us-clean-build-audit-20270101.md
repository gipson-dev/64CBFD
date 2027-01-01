# US clean-build reproduction audit

Commit `2849f170a74bf389bfb8b0f2b2cc2bbc0cf2f22a` with tools
`0604381bd75d4d0269cf1e81549c6feb5fda6dd8` reproduced all 67,108,864
bytes of the US cartridge image. The original ROM supplied the reference
and assets. The code build started without a build directory, local
assembly fragments or copied production objects.

## Extraction repair

The original split replaced three maintained files, including the boundary
between func_150AE280 and func_150AE2A0 in DAFA0.s. It also left 39
ignored collision fragments missing. [The US extractor](../../scripts/extract-us-code.py)
stages splat output, preserves the three maintained files and derives
collision fragments from D86A0.s using the C owner's entry list. The eight
interior targets within func_150AC9C0 stay in one frame. The last three
zero words are alignment. Other ROM versions retain their original rule.

A second extraction installed zero missing files. Separate file-preservation
tests exercised an edited D3040.s and a conflicting collision fragment.
The latter stopped extraction before installing anything. Five existing
local splits differ from fresh output (D3040.s and four rodata files
23D870 through 23D8A0). Existing files outside the collision set are
preserved with a warning when they differ.

## Reproduction

Under WSL, export the commit and each pinned submodule with git archive
into a new path without spaces. Supply only baserom.us.z64 at the root
and the normal toolchain and Python dependencies. From the export run

```sh
export PYTHONPATH="$PWD${PYTHONPATH:+:$PYTHONPATH}"
make check
make extract
make -C conker extract
make -C conker -j6 all progress.csv
python3 -B scripts/verify-us-rom.py
make -C conker match-progress
python3 -B scripts/verify-guard-counts.py
python3 -B scripts/verify-assembly-inventory.py --retention --decisions
```

Use the all target so Make creates the output directories. The audit
compared the exported project files with a second archive after building.
No tracked project file changed. The clean extraction installed 1,158
missing assembly files. The ROM verifier regenerated the five code streams,
compared all 63 streams in order and compared the separately linked outer
image byte for byte with the input.

| Output | Digest |
| --- | --- |
| Linked ELF SHA-256 | `94c2bdf28372babd3be6f52c8f86ddfecc651d8036fffd971085aa241182219e` |
| Extracted 2,467,288-byte code SHA-1 | `842e3d348e3c8ae0039e2ab367ad492f9b5266d8` |
| Ordered streams SHA-256 | `32e6a8b970ec12ac5f782344945aa0c98a193832eefb687529d03bab6948714b` |
| US ROM SHA-1 | `4cbadd3c4e0729dec46af64ad018050eada4f47a` |

The ELF, extracted code and progress.csv match the production files exactly.
The clean tree contained 1,454 objects. Compared with the 1,475-file
production inventory, 27 paths were unique to the clean tree and 48 to the
inventory. Nine shared objects differed in .mdebug, seven of those also
in .symtab, .strtab and .rel.text. Section comparisons found identical
code and data. Readelf reported identical relocation offsets, types,
symbol values and names after excluding the symbol index. Only the nine
.mdebug sizes differed in the linker map.

Linked matching remains 5,919 of 5,919. Guard-free C remains 5,152 of
5,919 with 67,148 guard rows. The retention checks verified the existing
132 assembly entries. A new function-by-function eligibility review and
a repeat clean audit at the 90% milestone remain open. The rebound
emitter screen tested 2,048 variants of func_151389A8 without resolving
the mask and floating-zero schedule. No C changes were installed.
