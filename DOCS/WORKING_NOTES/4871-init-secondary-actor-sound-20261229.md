# Init secondary actor sound

[playSecondaryActorSound](../../conker/src/init_EB00.c#L765) (func_10010344) uses unsigned flags and reads the default priority before packing the mix. This restores the register allocation and the priority load schedule under the existing IDO profile. The same local holds the handle once the request returns.

The compiler now matches 131 of 133 words and all seven relocation sites directly. Both remaining guards change a halfword store at actor offset +0x8C from v0 to its v1 copy. The [verifier](../../scripts/verify-secondary-actor-sound.py) checks those copies and stores, the complete linked slot, and calls at 0x1000ED74 and 0x100105A0.

Each guest version passed 1,008 cases covering inactive actors, direct and positional playback, negative volume, overrides and handle preservation. The native harness exercised all 256 actor IDs across 2,560 cases per optimization level (-O0, -O2 and -O3). The primary sound and positional allocator tests also passed. These tests model the sound services and do not exercise audio playback.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
