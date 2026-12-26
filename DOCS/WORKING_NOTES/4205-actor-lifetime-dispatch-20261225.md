# Update actor lifetime

`updateActorLifetime` (`func_151321D0`) emits all 119 words and 12 relocations directly with the 40-byte retail frame. This removes the 44 guards from [Note 2826](2826-game-actor-lifetime-dispatch-match-20261202.md).

The actor pointer stays live across callback dispatch. The local expiry snapshot controls the position check. The fade product uses signed 16-bit operands and a signed 32-bit comparison against the byte cap. A private unsigned version missed one instruction and would have rejected negative products. The installed version retains the signed comparison and stores the low byte when the product is smaller.

## Verification

- `scripts/verify-actor-lifetime-dispatch.py` checks unpadded IDO code and bindings, the two descriptor entries (columns 25 and 72), the indirect call in `func_151670C0` and the linked Game code and data against retail.
- Retail and linked MIPS each passed 19,200 cases. Native SDK32 at -O0, -O2 and -O3 matched timer, cap, callback order, selectors and flags for the same cases. Tests include signed product boundaries, countdown wraparound and callbacks modifying later selectors and the tick word. The callback services and removal are modeled. Gameplay remains untested.
- Private padded object, all 1,475 production object hashes, ELF, map, extracted image and progress rows were unchanged. The assembly audit preserved 132 slots. The linked recount returned 5,919 exact C functions. The independent 67,108,864-byte US ROM rebuild matched SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,952 of 5,246 direct matches. Across all sections 4,551 of 5,919 (76.89%) match without word guards. The other 1,368 C functions use 93,804 guard rows.
