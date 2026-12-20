# Mesh ripple callback

Preset 34 in `D_80088C90` points to `func_1511A838` at ROM offset 0x22D8E8. Both dispatch sites (0x15113EE8 and 0x15113FC0) pass the mesh in a0 through the callback at +0x38. The function returns void. Its 296-byte frame and 446-word length come from C in `conker/src/game/generated_142560.c`.

## Setup and motion

The first update allocates 40 bytes of state plus four arrays. The high halfword of +0x3C sets the radial limit and the low byte controls horizontal motion. Preserve both random draws per vertex. The second pass copies each new phase to all vertices at the same XYZ position, so the last duplicate wins.

When both low flag bits are set, `func_1511A7C0` restarts vertical motion. The amplitude decays on wrap or crossing from at most 128 to above 128. At or below 3 the wave stops. Destination flag 0x4000 skips ripple offsets but keeps the transform. The four phase bytes advance independently by 1, 2, 3 and 4.

## Verification

Tools commit `2e2cd69b` adds two probes. From the checkout root in Linux run `python3 -B tools/tests/game_mesh_ripple_1511a838_native.py /tmp/ripple.bin` and then run `python3 -B tools/tests/game_mesh_ripple_1511a838_guest.py /tmp/ripple.bin` with Unicorn available.

The native harness passed at -O0 and -O2 with 32-bit SSE2 arithmetic. It checked allocation, coincident vertices, pinned output, buffer selection, phase wrapping, damping and shutdown. The raw IDO object matches 381 words. The 65 expected-word guards cover state and phase register allocation, the response cursor and loop delay slot, and phase packing order. None overlap relocations. Both dispatch sites ran across 1,024 paired raw-versus-retail cases. A changed allocation size was rejected. The guest uses the retail reset routine and deterministic substitutes for external helpers. In-game rendering remains untested.

Independent prediction, isolated Make and production ELF agree at SHA-256 `a5e21acda5cc100bd3a6d563ba66332ccdae9086aeaf43d440dada6532a4bc0d`. All 83 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
