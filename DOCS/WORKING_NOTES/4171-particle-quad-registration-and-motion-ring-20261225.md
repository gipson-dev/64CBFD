# Triple particles, view quads, player registration and motion samples

The unguarded count advanced to 4,487 of 5,919 (75.81%). The remaining 94,829 guard rows cover 1,432 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15166B50 | 134 | 7 | 15 | emitTripleTransformParticles |
| func_15140410 | 167 | 3 | 2 | buildViewBasisQuad |
| func_151D8868 | 111 | 18 | 2 | registerPlayerEffect |
| func_150D8E4C | 88 | 5 | 20 | advanceMotionSampleRing |

Tighter local scopes give IDO the retail allocation for the particle packet, fresh-buffer flag, validation loop and ring cursor. The emitter and motion callback have aligned pointers at extracted image offsets 0x23020C and 0x22ECF8. The view and player helpers have four and 27 aligned direct call encodings respectively. These checks cover the helper bodies and modeled services, without claiming full caller or visual acceptance.

scripts/verify-particle-quad-registration-and-motion-ring.py checks 5,600 cases per image, including all countdown values, two stack fills for the nine unspecified packet bytes, signed view indices, overlapping vertex buffers, player mask changes and signed timer wrap. scripts/verify-native-particle-quad-registration-and-motion-ring.py compiles the four installed bodies at O0/O2/O3 and checks 5,136 cases per profile. The native harness only reads initialized packet fields. The 78 source diagnostics all point to unchanged lines outside these four functions.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
