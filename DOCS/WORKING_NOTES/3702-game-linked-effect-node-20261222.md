# Linked effect node - 2026-12-22

## Game slice 18A8F0

func_1515D5F8 calls func_1515D520 to allocate and append a 52-byte node. It returns null on allocation failure. On success it initializes the color, mode, flags, coordinates and kind without overwriting the next pointer. Four callers pass -32768 and the two halves of an owner position address instead of coordinates. The prototype in this unit now returns struct226 * and specifies all ten arguments.

The retail image has eight direct calls across seven functions. They come from func_1514E508, func_1514E5B8, func_1514E668, func_1514E718, func_1515589C (twice), func_1515D5AC and func_151602C0. Older units still use local declarations with different pointer or integer types for the 32-bit return value.

The compiler emits all 41 words directly with one relocation and no guard. Storing the flag byte before clearing offset 10 reproduces the load order. The primary build disables loop unrolling. The second compiler pass supplies func_1515D914 and func_1515E544. All 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes stayed unchanged.

Guest tests covered 4,096 cases through the entry and its forwarding wrapper with the real list logic and controlled allocation and clearing. They checked failure, lists of zero to three nodes, both halfword encodings and all 52 output bytes. Native builds checked 131,072 calls and rejected 16 mutations.

All 5,641 converted functions matched with zero address drift. Of these, 3,935 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
