# Game record maximum loop

[updateSequenceRecordMaximum](../../conker/src/game/generated_49D30.c#L286) (func_1501CE54) initializes the primary byte offset before loading the enabled records. The fallback scan still starts only when no preferred record raised the maximum. This improves direct output from 57 to 66 of 105 words. The 39 remaining guard rows account for loop setup, register selection and bindings. Six relocation sites move among the 18 raw bindings.

Only this routine changed among 56 symbols in each of the normal, catchup and unrolled profiles. The separate sequence-reset literal object retained identical sections through .rel.text. A temporary rebuild with a different output path changed .mdebug size and the section table offset.

The [regression](../../scripts/verify-record-maximum.py) checks 436 guest cases across all instructions, six alias cases and 156 fault prefixes for the fitted and retail code. The raw compiler output is checked for public behavior. The test also compares all 473 words of the caller and exercises 216 cases through the two calls that pass the slot in their delay slots. The following helper is modeled. Native 32-bit tests passed 218 cases per profile at -O0, -O2 and -O3 and rejected all eight controls.

The private object and linked ELF matched the baseline. Production Make preserved all 1,475 object hashes, the ELF, map, linked binary and progress CSV. The US ROM matched all 67,108,864 bytes with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. Assembly retention, alias and Debugger float checks passed. The host port uses the same retail entry and needs no ABI change. Gameplay was not tested.
