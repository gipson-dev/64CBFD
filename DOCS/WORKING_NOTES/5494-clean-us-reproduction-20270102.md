# Clean US reproduction at 014344033

The [build receipt](5494-clean-us-reproduction-20270102.json) records
the committed tree, pinned tools and three nested dependencies. The
[clean verifier](../../scripts/verify-clean-us.py) staged Git archives
in a fresh WSL temporary directory. It checked the private US ROM and
rejected preexisting objects before compilation. Run
`python3 -B scripts/verify-clean-us.py -j 6` with the required Git objects
available locally. This check does not test availability from a fresh
remote clone.

- All 1,454 object paths in the fresh build matched the linker map.
- The 2,467,288-byte code image matched the extracted reference.
- The verifier set aside the five original streams, regenerated them
  from the ELF and compared each stream, including the Game RZIP.
- The assembled US ROM matched the original across all 67,108,864 bytes.
  SHA-1 was 4cbadd3c4e0729dec46af64ad018050eada4f47a.
- Linked matches were 492 Init, 5,246 Game and 181 Debugger, totaling
  5,919 of 5,919. Guard-free C remains at 5,201. Recheck after source,
  compiler or guard changes.

## Comparing the incremental build

The local production ELF, code image and progress CSV matched the clean
SHA-256 values. The previous 1,475-file incremental hash list overlaps
the production map at 1,427 objects (729 assembly and 698 source paths).
It includes 47 unlinked assembly paths and init_B1B0.test.o. It excludes
27 linked asset objects. No files were removed. Use the map's LOAD
entries when counting linked objects. The earlier file list alone cannot
establish coverage of all linked inputs.
