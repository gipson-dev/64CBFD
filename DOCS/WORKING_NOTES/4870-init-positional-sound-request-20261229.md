# Init positional sound request

[allocatePositionalSoundRequest](../../conker/src/init_EB00.c#L504) (func_1000FA64) reserves a slot with a post-increment when the count is below 32. A failed lookup returns zero after reservation. Processing can discard the request. Only a surviving request gets flag 0x1000 and returns its handle. The parameter names follow the caller at 0x10010320 and the stored fields.

The original compiler profile now emits the 40-byte frame and the first 54 words directly. The number of guarded words dropped from 100 to 43 across 109 words. The remaining guards schedule argument loads, field writes, pitch conversion setup and the final return. The linked routine matches all 436 bytes.

The [request verifier](../../scripts/verify-init-sound-request.py) checks the raw and fitted relocations, caller and US image. Each guest stream passed 128 cases checking the complete table, callbacks, handle and count. Native tests passed 128 cases plus two negative controls each at -O0, -O2 and -O3. The [actor caller](../../scripts/verify-actor-sound.py) passed 504 cases per guest stream and 2,560 native cases per profile. The tests model lookup, pitch conversion and request processing. They do not exercise audio playback.

An explicit player offset in func_10008CE8 still increases the frame from 64 to 72 bytes. Narrowing the polling scope did not restore the frame, so the three guards documented in [Note 4305](4305-init-sequence-spills-20261226.md) remain.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
