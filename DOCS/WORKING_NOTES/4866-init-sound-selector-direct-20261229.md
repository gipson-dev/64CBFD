# Init sound selector

[selectSoundVariant](../../conker/src/init_EB00.c#L361) (func_1000F568) now matches all 84 words and three relocations directly. The initial mask test and cyclic search use the same register. Both local values start with the same byte and reset together to 0xFF. IDO folds the zero product in `available + 0 * raw` while retaining the desired register allocation. This removes the guard at +0xB8.

[The selector verifier](../../scripts/verify-init-sound-selector.py) requires zero guards, compares raw code and relocations, and checks the linked and retail bytes. It exercised 7,020 cases per guest image and 7,020 cases plus three negative controls at each native optimization level (-O0, -O2, -O3).

The private object and ELF matched the baseline. Production Make preserved
all 1,475 object hashes, the ELF, map, linked binary and progress CSV.
All 5,919 converted routines match. The independent US ROM check passed
with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
The assembly retention audit and Debugger float regression also passed.
No host-port or gameplay change was tested.
