# Ring trail vertex register allocation

[drawRingTrail](../../conker/src/game_1897A0.c#L176) (`func_1515C6F4`)
packs U and alpha into the first vertex of each new edge. Explicit masks
retain the 16-bit texture coordinate and 8-bit opacity. The second vertex
still uses the original integer values. The 320-byte frame, 554-word size,
nine helper call positions and relocation bindings are unchanged.

The compact IDO output changed at 53 words. Of these, 41 now match retail
directly and 12 require updated expected registers. No new guard offsets
were added. The direct count rose from 324 to 365. Tools revision `e4a2d849`
reverses two rotations of t6 through t9 at words 445?454 and 455?533 and
checks that the reconstructed body hashes to the previous compact body.

Run `python3 -B scripts/verify-ring-trail.py` after building the US target.
The verifier checks each guard against compact and padded code, then checks
the linked slot at US offset 0x189BA4. The retail dispatch at 0x15147CE0
selected the renderer for 1,024 paired cases with simulated helpers. The
texture mutation was detected. Native tests passed 256 cases each at -O0
and -O2. These checks do not establish on-screen appearance.

All seven compact neighbors and the padded object stayed identical.
All 1,475 production object hashes, ELF, map, binary and progress matched
the baseline. The recount found 5,919/5,919 exact with zero drift, and the
67,108,864-byte US ROM retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
