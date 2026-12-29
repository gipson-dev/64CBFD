# Game scaled segment endpoints

[updateScaledSegmentEndpoints](../../conker/src/game/generated_1E6260.c#L247) (func_151B9408) matches all 150 words and four relocations directly from C. Taking the address of the owner's links before building the matrix lets IDO use the original base register. The callback reads the segment pointer after publishing the three short coordinates. It reloads that pointer for each endpoint axis, using the same segment to read the start coordinate and write the corresponding end coordinate. The 168-byte frame and callback signature are unchanged.

## Verification

After a US build, run `python3 -B scripts/verify-scaled-segment.py` in WSL. The [verifier](../../scripts/verify-scaled-segment.py) checks that the raw object needs no guards, compares bindings and linked bytes with retail, and checks slot 7 of D_8008B0F0, the dispatcher and the point transform.

The private replay used the [Note 2986](2986-game-scaled-point-endpoints-callback-guarded-match-20261211.md) models with current object and ROM inputs. It regenerated the native vectors and extracted declarations from the current owner. The 592 guest cases reached all 150 instructions and passed 190 access cuts. The 216 dispatcher cases reached all 41 words and the 128 connected transform cases reached all 40 words. Rotation was modeled. Each native build at -O0, -O2 and -O3 passed 592 cases. Eight callback mutations and two dispatch mutations were rejected. Hardware gameplay was not tested.

Independent fitting reproduced the entire five-function object and ELF. Production Make preserved all 1,475 object hashes, 20,292 ELF symbols, map, binary and progress. The inventory retained 132 assembly entries. All 5,919 converted functions match with zero drift. The 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
