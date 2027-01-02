# Clean US reproduction after Init formatting changes

At commit 7562dfb85, `python3 -B scripts/verify-clean-us.py -j 6`
exported tracked build inputs and pinned tools into an empty temporary
workspace. The only private input was the verified US baserom. Extraction
supplied no objects. The linker map accounted for all 1,454 rebuilt
objects. The linked comparison matched all 5,919 converted functions.

After removing the five extracted streams from the input directory, the
build regenerated each stream and compared it to the original. The full
67,108,864-byte ROM passed byte comparison. The [receipt](5503-clean-us-reproduction-20270102.json)
records both ROM hashes and every source revision.

## ELF comparison

The clean ELF SHA-256 equals the incremental production ELF hash. The
code, progress and ROM digests agree with [the earlier clean build](5497-clean-us-reproduction-20270102.json).
The ELF digest changed. Parsing the big-endian ELF32 symbol table by
name identified two changes in the function sizes.

| Symbol | File offset of st_size | Earlier bytes | Current bytes |
| --- | --- | ---: | ---: |
| func_10001AA8 | 0x2CC200 | 1480 | 1476 |
| func_10002718 | 0x2BE560 | 1688 | 1680 |

Restoring just those two fields in a memory copy reproduced the earlier
ELF SHA-256. The trailing zero words remain in the code image.

## Remaining integer formatter

Additional private IDO trials varied the format argument type, byte
casts, argument normalization, register allocation and assembler
scheduling. None reproduced the full _Litob entry sequence. Keep the
nine guards and the wide interface. This audit adds no conversion credit.
