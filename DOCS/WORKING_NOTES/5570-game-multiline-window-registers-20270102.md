# Multiline window register allocation

In drawMultilineWindowText (func_1516C934), the initial newline scan and
the drawing loop now share a single local window pointer. The display-list
start, 80-byte buffer, text reload after drawing and overflow path are
unchanged. The pointer still refers to the caller's window throughout.
See [Note 5419](5419-game-multiline-window-20270101.md) for the IDO profile.

The standalone build matches 155 of 201 words directly, up from 143.
Twelve positions became direct without introducing any new guarded sites.
The remaining 46 guards preserve register allocation and scheduling.
All 12 relocation bindings, the 288-byte frame and the other ten primary
object functions are unchanged. The fitted object, private ELF and binary
matched the previous checkpoint.

Run python3 -B -m unittest tools.tests.test_game_multiline_window under
WSL. The compiler test pins the twelve recovered positions and compares
each remaining guard to the fresh raw object and fitted code. Guest traces
covered all 201 words across 144 combinations of text, style and command
limits. SDK32 replay passed at -O0, -O2 and -O3. Five mutated bodies failed
as expected. Drawing and measurement are modeled, so these tests do not
establish visual output.

Production retained 1,502 object hashes, ELF, map, binary and progress
CSV. All 5,919 converted functions and the complete US ROM matched.
Game now uses 59,495 guard rows and the full ledger uses 64,755.
The function remains guarded.
