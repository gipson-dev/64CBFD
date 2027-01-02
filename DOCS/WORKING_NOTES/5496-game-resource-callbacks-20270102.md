# Actor resource callbacks match directly

The two resource callbacks in [generated_12DAB0.c](../../conker/src/game/generated_12DAB0.c#L372)
now match with no ledger rows. Both retain a 32-byte frame. In each,
words 4, 5 and 8 now use t7 for the load and branch and copy t7 to a0
in the first call delay slot. These were the only changes in both IDO
profiles. All 21 neighboring functions retained their words and bindings.

The guard-free reference was func_151C1570. It forms a pointer to the
actor's private state before the first field test. Applying that pattern
here removed the volatile actor parameter and separate first-value local.
The retirement state starts at actor + 0x110 and contains the resource
slots and unsigned handle at actor + 0x1A0. Its nested layout preserves
the shared resource type used by the drift routine. Each callback can
change later slots, so the code reads the next slot after the call.

| Native alias | Retail symbol | Words | Calls | Guest cases | Native per profile |
| --- | --- | ---: | ---: | ---: | ---: |
| retireActorAndOwnedResources | func_15101090 | 46 | 7 | 5,120 | 1,280 |
| releaseActorOwnedResourcesAndDestroy | func_15101148 | 40 | 6 | 1,024 | 256 |

## Verification

Run `python3 -B scripts/verify-resource-callbacks.py` under WSL.
The [verifier](../../scripts/verify-resource-callbacks.py) binds raw and
fitted words against the linked symbols and checks both callback table
pairs at 0x80089EF8 and 0x80089F2C. The MIPS fixtures exercise aliases,
null slots, callback mutation, unsigned handles and caller-saved register
clobbers. Fault checks compared 4,488 and 1,928 memory access prefixes.
The real dispatcher instructions ran with modeled inputs in 256 and
128 cases respectively. Native SDK32 ran with trapping UBSan at -O0,
-O2 and -O3. Provider faults and gameplay were outside this check.

The private fitted object, ELF, code and normalized map matched baseline.
Production Make preserved all 1,454 mapped object hashes plus the 48
extra paths from the older incremental comparison. The ELF, map, code
and progress CSV were unchanged. All 5,919 C slots and the full US ROM
match. SHA-1 is 4cbadd3c4e0729dec46af64ad018050eada4f47a.

## Independent reproduction

A [fresh build of 12fd5ea73](5497-clean-us-reproduction-20270102.json)
from Git archives regenerated all five streams and matched the entire
67,108,864-byte US ROM. The clean ELF, code image, progress CSV and ROM
hashes agree with the pre-change receipt in Note 5494. This used locally
available Git objects and the private US reference.
