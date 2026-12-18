# 3281 - Multiline window text

## Behavior

The retail call from `func_1516B6BC` at ROM 0x199D0C passes a command cursor, a window and four color bytes. `func_1516C934` submits the setup list, skips leading newlines and splits the remaining text at newline or NUL. The local buffer has room for 79 bytes and a terminator. Retail assumes that limit and does not check it.

The first line starts at the top of the window. Later lines add spacing before drawing. Every line advances by the measured height. Flag 0x20000 centers the line using half its integer width. Flag 0x40000 selects white. Otherwise bit 2 selects the supplied RGB values when set and black when clear. The black and white paths add one pixel to X. All three pass the supplied alpha.

The command limit is checked before each character. Exceeding the limit returns the original cursor and leaves earlier stores in memory. The caller and both providers (`func_150428D4` and `func_150417AC`) still differ from retail. The tests model measurement and drawing at their call boundaries. This does not establish visual acceptance.

## Verification

Both builds use a 288-byte frame. Of 201 words, 113 match directly. The 88 guarded changes cover register allocation, scheduling and the initial text cursor. Retail retains the text base in v1 and adds the still-zero index to initialize the scan pointer. The generated code copies the base and loads the pointer without the addition. Six guards affect relocated instructions. All 12 relocation sites and targets are preserved across five link layouts.

The ROM, raw C object, padded object and private Make ELF agree on 144 cases covering all 201 instructions. Native 32-bit GCC passed at -O0, -O2 and -O3 and rejected five intentional mutations. The owner retains its separate compiler profile for `func_1516A7B0`. All 11 neighboring routines stayed unchanged.

Private and production Make matched the independent image prediction. The production verifier initially assumed one invocation. Both actual compiler commands matched the two planned profiles on recheck. All 5,947 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. ELF SHA-256 `9f616319ca11096eaeb932edc82330e12b3d8736b681a9789535320f2825aad0`.
