# Camera collision, actor bursts and ring decay

The unguarded count advanced to 4,528 of 5,919 (76.50%). The remaining 94,305 guard rows cover 1,391 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_1512BB10 | 342 | 35 | 11 | resolveCameraCollision |
| func_150BE494 | 238 | 43 | 31 | emitActorEffectBursts |
| func_1515C534 | 112 | 4 | 13 | updateRingParameterDecay |

The two calls at 0x15122FEC and 0x15123018 pass the camera to resolveCameraCollision. Its parameter and local macros now use camera consistently. The floor variable is local to the final position update. The actor dispatcher calls emitActorEffectBursts at 0x1507D8A4 with channel 255 and context 1. Its two trail inputs now live only through the three selector submissions. The callback table at ROM 0x22ED1C selects updateRingParameterDecay. The lifetime limit is local to the branch that needs it.

scripts/verify-camera-collision-actor-bursts-ring-decay.py verifies all 692 instructions and 82 relocations. It runs 120 camera, 80 burst and 1,869 ring cases per image. scripts/verify-native-camera-collision-actor-bursts-ring-decay.py verifies the three compiled native names with nm and runs 256 camera, 40 burst and 1,869 ring cases per profile at -O0, -O2 and -O3. The native burst checks reject ten mutations per profile and the ring checks reject four at -O2. The camera schedule test now checks that no guard remains and verifies the floor store and branch sequence. All three camera unit tests pass. External services are modeled. Gameplay and hardware floating-point behavior were not tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
