# Game trigger volume

[testActorTriggerVolume](../../conker/src/game/generated_CDE80.c#L516)
(func_150A1DA0) returns zero for an actor inside the trigger or crossing
its plane in the allowed direction. The rotated cylinder case now loads
sine before cosine. Both reads precede the coordinate transform. The
401-word routine keeps its 96-byte frame and all four relocations. Guards
fell from 333 to 327 with no new guarded offsets.

Run `python3 scripts/verify-trigger-volume.py` with the US build and Unicorn.
The raw and retail routines agreed in 1,024 cases with both retail distance
helpers. Both outcomes occurred for each of the four shapes. The check also
covers disabled records, null actors, expansion, height filtering, both
stack phases and unchanged fixture bytes. A private 32-bit SDK C harness
using equivalent integer distance helpers matched all retail results at
-O0, -O2 and -O3 with undefined behavior traps enabled.

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
