# Note 3333 - Flamethrower collision

The first tick callback in D_8008F880 is `func_15198570`. Its parent `func_15196748` passes the ring owner. The callback walks samples backward from the write cursor, wraps at capacity and compares each point with actor zero. The vertical difference includes the signed offset and a scale derived from width and height. A strict overlap submits event 0x60006 and effect 11, advances the read cursor to the hit and decrements the count for each older entry retired. The hit stays in the ring. The callback returns one.

## Compiler recovery

The earlier draft addressed seven fields as unrelated globals. Reading them through `D_800CC2D0[0]` lets IDO retain the actor stride in s6 and emit both division checks. The order of the payload and record declarations and loads restores the two stack locations. The original and recovered frames both occupy 160 bytes. The effect declaration follows the provider's signed 16-bit selector and value and unsigned byte flags.

The compiler emits 145 words. Before scheduling, 39 match at their final offsets. The ledger adds 51 expected-word checks with six insertions. Seven field accesses expand to separate high and low address references. Moving the first argument setup into the loop branch delay slot consumes one otherwise empty instruction. The remaining changes schedule the point copy, floating-point temporaries and event arguments and adjust branch distances. The final 151 words at 0x15198570 through 0x151987CB match the US image at 0x1C5A20. The 20 relocation sites include both calls. Seven link placements passed, including high-half carry boundaries. Both stale instruction and stale relocation tests rejected the altered input.

The consumer now supplies `conker/game_flamethrower_15198570_owner.json` to the existing literal checker. All 69 compact bodies were pinned. The other 68 functions retained their raw bytes and relative relocations. The six float literals occupy 24 bytes followed by eight alignment bytes. The tools pin is unchanged.

## Verification

The retail instructions and unpatched IDO body agreed on 2,048 guest fixtures, including 559 hits. Checks covered callback return, ring mutations, sample preservation, event order and arguments. GCC 32-bit builds at -O0 and -O2 agreed on the same inputs. Controls detected changes to the strict comparison, vertical scale, event command and count decrement. Calls were mocked. Valid ring indices, positive dimensions and stable actor data were assumed. These tests do not establish live gameplay behavior.

Independent prediction, isolated Make and production Make produced ELF SHA-256 `79c5f7f389b06b55f7c6724a333cd239b592e282c20dcc9aba26b7e0e7a04aa6`. The two Make maps agreed. All 1,454 other objects, 5,947 unrelated function bodies, 189,088 protected bytes across 720 owners and four progress CSVs stayed fixed. The repeat dry run scheduled no compiles.

Total 5,296 / 5,526 (95.84%). Game 4,623 / 4,853 (95.26%). Init and Debugger remain complete. No address drift. The 230 outstanding functions are all in Game.
