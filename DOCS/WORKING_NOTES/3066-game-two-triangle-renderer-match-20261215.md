# 3066 - Two-triangle renderer `func_150368C4`

## Result

Both functions in `conker/src/game/generated_63A20.c` now match the US
image. The renderer replaces the last three-word placeholder in this file.
Its 232 instructions occupy `0x150368C4` through `0x15036C63`. Three
alignment words complete the 235-word slot at ROM `0x63D74` through
`0x6411F`. Previously 228 words in this slot differed.

The renderer returns a `Gfx *` and takes the display-list cursor, actor
slot and view. The direct caller in `generated_58F80.c` already had the
correct prototype. Its call at `0x1502BCAC` passes slot zero.

## Behavior

- Check the model byte at offset `0x75` for 2 or 19. Look up key 8 with
  ordinal zero. Return the incoming cursor if the lookup fails or the slot
  is positive.
- Copy the current page's RGB values to all five vertices, preserving
  alpha. A missing actor matrix block returns immediately **after** the
  color writes.
- Pass the matrices at offsets `0x240` and `0x100` to the
  [vertex history update](3065-game-animation-vertex-match-20261215.md).
  Submit the display list at `D_80084350` and replay the light records.
  The light-data pointer uses the view argument. The trailing record and
  the source colors use the current page byte `D_800BE9C0`.
- Actor flags `0xC` force lighting off. Otherwise a masked value of 8 or
  node bit zero permits lighting when `D_800DCD7C` is set.
- Apply the texture selection, load vertex zero using `D_80089470`, then
  load vertices 1 through 4 using the second matrix. The two triangles
  use indices (0, 1, 2) and (0, 3, 4).

The local alternate source provided a control-flow lead. Retail register
use, the existing helper signatures and the SDK command encodings established
the arguments and data widths. In particular, `func_1503195C` takes three
arguments. The slot in `a3` is live across that call and saved in the
caller's frame.

## Direct compilation

The first semantic form emitted 232 instructions with a 144-byte frame
and 19 differences. Reusing the actor expression and indexing the vertex
pointer table directly removed extra stack slots. Keeping the loop index
before the node pointer in local declaration order moved the last spill
and reload to `sp+0x78`. IDO 5.3 now emits the complete function with its
128-byte frame, all four calls and 20 relocations.

The normal Make profile and all 56,612 patch rows are unchanged. The
assembly and layout padders agreed with the independently assembled
retail object, including all three alignment zeros. The neighboring
function and data pools are unchanged. Twenty links covered five address
layouts. All 20 relocation controls detected their intended changes.

## Tests

The five tests in `tools/tests/test_game_vertex_triangles.py` passed in
the embedded tools and isolated overlay before and after installation.
Each suite covered 132 guest cases and 132 native 32-bit cases at both
`-O0` and `-O2` with undefined-behavior checks. All 232 instructions ran.
Six mutations changed the observed results.

The caller window checks the branch that bypasses the draw for a nonzero
slot and the cursor returned in `s2`. Direct and caller execution agreed
on the full memory image after accounting for the saved slot in `s1` and
the call's return PC `0x1502BCB4`. The initial standalone fixture had
different values for these two saved registers.

An additional run connected the retail caller to the linked renderer,
node lookup, vertex update, matrix transform, light replay and texture
wrapper. The two inner texture operations used controlled returns.
All 132 windows passed, including 128 complete draws. Eight packed light
counts covered fixed and dynamic records. The run reached all 209 light
replay instructions. All six linked replay call sites agreed with retail.
The vertex history and light replay suites passed ten additional tests.

Both shared tool checks passed. Fresh fingerprints covered 11,338
unchanged Python and JSON inputs. The broader unchanged suites used
earlier receipts. The standalone tools checkout was left intact.

## Image and progress

Production rebuilt one owner with the ordinary Make command. The
production ELF, private build, independent substitution link and predicted
image agree without exclusions. The other 1,454 objects, 5,947 named
functions, conversion rows and 189,088 protected bytes across 720 owners
are unchanged. Seven image mutations were detected.

The ELF stayed the same length. Of 739 changed bytes, 721 belong to
the code and 18 to metadata. The function symbol grew from 12 to 928
bytes. `D_800903BC` and `D_800D1930` exchanged symbol order with both
values preserved. A subsequent dry run scheduled zero compiles.

| Section | Exact | Address drift | Different |
| --- | --- | --- | --- |
| Total | 5,028 / 5,527 (90.97%) | 0 | 499 |
| Game | 4,355 / 4,854 (89.72%) | 0 | 499 |
| Init | 492 / 492 (100.00%) | 0 | 0 |
| Debugger | 181 / 181 (100.00%) | 0 | 0 |

Another 223 matches reach 5,251, the first whole-function count at 95%.

- Production ELF SHA-256 `a09b16b8081d9fb7e8ad7e34a85b1490cc6de38c4b2a5ac38ffa045235d111ad`
- Private qualification archive SHA-256 `c0e225686273a742cfd307e1f6a0e2b6d5413c83a350419564d2bad204bf62cc`

The sampled PC-port draw-root output still has an empty definition.
Its relationship to the active host build remains unverified. No host
files, Release artifacts or saves changed. Runtime rendering and hardware
acceptance remain open.

## Next investigation

Revisit `func_15036310` with the preserved signed-zero tests. The earlier
149-word candidate failed 88 of 256 cases. The arithmetic-preserving
candidate passed those cases and emitted 153 words with a 128-byte frame.
Retail uses 149 instructions, three alignment zeros and a 120-byte frame.
Both calls from `func_150345E4` and the provider `func_150440A0` match.
Keep this work uncredited until it passes the full checks.
