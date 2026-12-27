# Game extended owner packet

[attachExtendedOwnerPacket](../../conker/src/game/generated_179F30.c#L1418) (`func_1514EECC`) now matches 79 of 145 words directly, up from 75. The source change puts each initialization on its own line. The sequence of C tokens and the 17 raw relocation sites are unchanged. See [Note 2932](2932-game-extended-owner-effect-packet-match-20261207.md) for the record boundaries and original tests.

## Remaining differences

- The compiler recovered the order of 26 instructions. Words 52, 53, 65 and 66 now match outright. The other 22 recovered instructions still need frame or floating-point register adjustments. Their expected words were updated and all retail replacements are unchanged.
- 66 guards remain. IDO emits a 296-byte frame and retail uses 288 bytes. After applying the known frame and COP1 register mapping, only words 40 through 44 differ in order. The verifier checks each adjacent swap for independent register and memory effects, including the relocation targets.
- The next experiment should target the load of D_800A5E48 at the start of packet initialization. Keep the 128-byte copy spanning the source and the first 36 descriptor bytes intact.

## Verification

Run `python3 -B scripts/verify-extended-owner-packet.py` with the Note 2932 frozen baseline and a current build. The private and installed checks exercised 658 cases per stream, covering all 145 instructions. They use the actual allocator, factory, forwarder and copy code with modeled external calls. The private native harness passed 32,768 cases at each of -O0, -O2 and -O3, and rejected eight mutations at -O2. No gameplay or hardware test was run.

The 78-function object matched in full. Focused Make retained all 1,475 object hashes, ELF, map, binary and progress CSV. Existing duplicate recipe and pointer conversion warnings remain. All 5,919 linked C functions match with zero drift. The assembly audit retained 132 entries. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

87,464 guard rows remain across 1,010 Game, 57 Init and one Debugger function.
