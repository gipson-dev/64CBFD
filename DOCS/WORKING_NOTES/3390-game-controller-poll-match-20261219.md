# Note 3390 - Controller polling and recorded input

## Recovery

Replaced the placeholder in `conker/src/game/generated_48FD0.c`. Both `func_150186D0` and `func_1501905C` store the returned 32-bit address of D_800BE730 in D_800BE728. The routine saves the prior buttons, receives controller data and services the EEPROM request. It clears failed reads, updates the connected mask and maps physical ports into player slots. Mode 29 permits four slots. A pending button mask is consumed only once even for duplicated ports.

Physical input and gameplay input maintain separate histories. Both axes lose seven units of magnitude outside the dead zone. During playback, `func_151DD8C0` replaces slot zero while preserving Start. The second filtering pass is then skipped for every slot.

## Verification

The recovered C emits 278 instructions and a 96-byte frame. Of those instructions, 215 match directly and 63 require expected-word guards for register allocation. The register permutations preserve opcodes, branch targets, immediate values and relocation bindings. The complete 1,112 bytes at ROM [0x49068, 0x494C0) match. Other owner text and relocations were unchanged.

Tools commit `1a0c2e2b` checks both linked and pre-normalization register assignments across 256 cases each. The guest uses retail playback with modeled queue, pad and EEPROM calls. Independent 32-bit native builds passed all 256 fixtures at -O0 and -O2 using modeled playback. No hardware, live controller or gameplay testing was performed.

Isolated and production builds reproduced predicted ELF `c1ef4c4959b7355401e2bde3bf78bd9613c99ebffc86dd5a38df595d8e67c3dd`. Nine symbol entries changed order. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes were preserved.

Total 5,343 / 5,514 (96.90%). Game 4,670 / 4,841 (96.47%). All 171 remaining differences are in Game.
