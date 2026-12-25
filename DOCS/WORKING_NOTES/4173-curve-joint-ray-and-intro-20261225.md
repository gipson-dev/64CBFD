# Curve progress, joint transforms, attachment rays and intro initialization

The unguarded count advanced to 4,494 of 5,919 (75.92%). The remaining 94,763 guard rows cover 1,425 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_151AE2BC | 59 | 0 | 23 | sampleCurveHeightProgress |
| func_151D5714 | 57 | 2 | 8 | submitJointPointPair |
| func_151D5174 | 112 | 2 | 5 | intersectAttachmentRay |
| func_15010880 | 84 | 12 | 11 | initializeIntroRecords |

The curve fraction now lives on the interpolation path. The joint transform scopes the lists of input and output pointers to their final use. The ray calculation only needs the scalar distance after the two cross products. The intro initializer groups the record and base pointer after the scene callback assignment. The extracted image has a direct curve call at 0x1DB5FC, joint calls at 0x9E9DC and 0x9ED7C, ray calls at 0x12C908, 0x1F3B04 and 0x202D40, and the initializer pointer at 0x2278A0.

scripts/verify-curve-joint-ray-and-intro.py covers 1,808 curve cases, 2,816 joint cases, 96 ray cases and 256 intro cases per image. scripts/verify-native-curve-joint-ray-and-intro.py checks 9,030 cases per profile at O0/O2/O3. The intro fixture provides payload storage at offset 0x28 beyond the struct260 header. The copy helper stays out of line, and the native checks exclude unspecified struct177 padding at offsets 2 and 3. These are modeled service calls with no gameplay or audio acceptance.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
