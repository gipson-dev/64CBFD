# Selector 2 vertex calculations - 2026-12-20

Tools `2c2d08dd` updates the [study](../../tools/tests/test_game_attachment_strip_15197148_study.py) from [3492](3492-game-attachment-strip-vector-loads-20261220.md). Computing U once per pair, staging the unsigned mark before the signed product in the loop and moving the sample lookup after material setup raised the direct match from 151 to 157 of 556 words. No production or guard changes.

U ranges from 16384 to 32704. The shifted product of a byte mark and signed halfword lifetime ranges from -32640 to 32639. Both fit signed halfwords. The vertex keeps the low byte of the shifted product.

## Checks

Both tools import paths passed the owner build and neighbor comparison. The 312-byte frame, seven call sites and stack checks remain intact. The bound candidate SHA-256 is `089c68bce317deacdcd85c91be9185f54d26243d393553c74ec2344dad5759e1`.

The Unicorn test passed 288 retail and candidate comparisons with simulated helpers. The 32 added cases use count 2, one step, both history sources, lifetimes -32768, -1, 1 and 32767, and marks and phases of 0 and 255. They check both texture coordinates and opacity on all four vertices independently. The native 32-bit check used the original 256 fixtures at -O0, -O2 and -O3 and rejected five mutations. No live rendering was tested.

## Handoff

399 words differ. The second zero branch moved from word 366 to 365, with retail at 363. The first branch remains at 223 versus 222. The loop delay still loads sp+288 instead of sp+292. A trial that recomputed opacity on the second vertex allocated the retail record, white, phase, stride and texture base registers but emitted 562 words with a 320-byte frame. Keep the single product and investigate the record pointer lifetime across the seam call.
