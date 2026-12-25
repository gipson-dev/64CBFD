# Actor sound, sequence and record callbacks

The unguarded count advanced to 4,460 of 5,919 (75.35%). The remaining 95,057 guard rows cover 1,459 C functions.

| Function | Raw words | Relocations | Removed | Native name |
| --- | ---: | ---: | ---: | --- |
| func_15033BDC | 137 | 6 | 2 | updateActorSoundPacket |
| func_15161F4C | 58 | 3 | 4 | applyReferenceCommand |
| func_1515CF9C | 37 | 0 | 4 | recordRingSample |
| func_1509E640 | 44 | 8 | 27 | dispatchSequenceEvent |
| func_150C7670 | 51 | 2 | 2 | scaleLinkedOwnerByte |

The actor sound callback is registered from generated_5D2C0 and game_981E0. Its type 0x37 path updates the cached actor animation and can submit a sound on transition to 0x15F. The alternate path replaces sound 0x513 below the state threshold of 120. Keeping return values local to their exit blocks also reproduces the sequence command and byte scale return schedules. The reference and ring handlers keep their branch targets inside the command and append paths.

Run python3 -B scripts/verify-actor-sound-sequence-and-record-callbacks.py for 327 words and 19 relocations. Each image supplies the callbacks from offsets 0x22FC64, 0x22FB44, 0x22CFA8 and 0x22E3EC. The 1,100 calls per image cover 128 sound packets, 48 reference commands, 638 ring samples, 30 sequence requests and all 256 linked byte values. Run python3 -B scripts/verify-native-actor-sound-sequence-and-record-callbacks.py for the corresponding native paths at O0, O2 and O3, including all 256 reference command modes and all four random sound selections. External helpers were modeled. No live gameplay or audio was tested.

Private padded objects, all 1,475 production object hashes, linked ELF, map, extracted image and progress rows were unchanged. The assembly inventory and README counts passed. The linked recount returned 5,919 exact C slots. The independent US rebuild matched all 67,108,864 bytes, SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
