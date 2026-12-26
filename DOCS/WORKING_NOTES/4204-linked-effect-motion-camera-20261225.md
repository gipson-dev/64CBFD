# Linked effect, motion sound and camera height

The three Game routines now emit all 503 instructions and 33 relocations directly. Together they remove 129 retail word guards. Native names describe observed behavior and keep the address symbols available to the N64 linker.

| Retail symbol | Native name | Words | Frame | Relocations | Guards removed |
| --- | --- | ---: | ---: | ---: | ---: |
| func_151CD3CC | handleLinkedEffectEvent | 61 | 64 | 2 | 10 |
| func_1511650C | updateMotionAndSpeedSound | 223 | 56 | 23 | 32 |
| func_1512E140 | updateCameraVerticalOffset | 219 | 80 | 8 | 87 |

The linked-effect dispatcher at index 30 of D_8008A8D8 uses a signed local for the byte command and a common exit for creation. The constructor returns a pointer and may replace the source. The byte clear follows the live source pointer. See [Note 2030](2030-game-linked-effect-event-dispatch-guarded-match-20261103.md) for the earlier guarded recovery.

The motion routine repeats the speed magnitude expression at the clamp. Three direct callers pass a motion record, flags, sound ID and pitch range. The camera routine repeats the ceiling expression at the target adjustment. Seven direct calls use the camera pointer. Both changes preserve the original floating-point grouping.

## Verification

Run `python3 -B scripts/verify-linked-effect-motion-camera.py` from the repository root with Unicorn, IDO and native SDK32 support. It checks unpadded IDO output against the installed objects and verifies Game code and data against retail.

- Each MIPS image passed 336 effect cases covering all 61 words, including identity aliasing and changes to the source during construction. The native fixture passed 4,096 cases each at -O0, -O2 and -O3. The test reuses the earlier behavior oracle with the current owner types. The historical guarded-image replay remains tied to its original source and guards.
- The motion fixture checks 400 retail cases, including the three call sites, and the native start, update and stop sequence with mutation controls. The native fixture explicitly seeds its little-endian velocity union.
- Each MIPS image passed 112 camera cases with ceiling boundaries, both initial stack flag states, reset and water clamping. The native 4,096-case trace matched at -O0 and -O2. Retail can reuse the previous stack word when the ceiling check is skipped. Native C still initializes the flag to zero. The smoothing service is modeled and these tests do not establish gameplay or playback acceptance.
- All three private padded objects and all 1,475 production object hashes matched. ELF, map, extracted image and progress rows were unchanged. The audit preserved 132 assembly functions. All 5,919 linked C functions match. The independent 67,108,864-byte US ROM rebuild reproduced SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Game reaches 3,951 of 5,246 direct matches. Across all sections 4,550 of 5,919 (76.87%) match without word guards. The remaining 1,369 C functions use 93,848 guard rows.
