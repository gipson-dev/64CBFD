# Quad shading mask

Starting at 49f0f5e75, drawTexturedQuadBatches (func_1517D7B0) emits
418 of its 427 words directly. The earlier expanded command in Note 5411
advanced the pointer too late. This version advances the display list
first and writes the shading mask before the geometry opcode using SDK
constants. The comma expression sequences the stores. Splitting it into
two lines changed the compiler schedule. The pipe sync retains its macro.

The raw changes are confined to words 402, 403, 406, 407 and 408. Words
406 and 407 now load and store G_SHADING_SMOOTH in t6 without guards.
The other three words use t7 for the opcode temporary. Nine guard rows
remain for t7, t8 and t9. The frame remains 80 bytes.

## Verification

Run python3 -B scripts/verify-quad-batches.py under WSL to check the raw
body, 18 relocations, guard mappings and linked retail bytes. Private MIPS
replay compared retail, previous raw, new raw and fitted code across 2,048
cases per stream with modeled helpers and again with original helpers.
It checked display-list size, commands and vertex flags for both passes,
both pages and zero through twelve quads. SDK32 native replay matched the
modeled output at O0, O2 and O3. Six O2 mutations altered the result,
including the shading mask and opcode changes. No live visual test ran.

The private object, ELF and binary matched production. Targeted Make
preserved all 1,475 object hashes, ELF, map, binary and progress CSV.
All 5,919 linked routines matched. The 67,108,864-byte US ROM retained
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
