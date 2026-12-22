# Particle fade and secondary effect - 2026-12-22

## Game slice 1CC440

func_151303EC passes the particle and its previous position through D_80089760. Entry 17 at 0x800897A4 selects func_151A2960. The signed remaining lifetime at 0x1A controls the byte at 0x2C when below the fade threshold. The halfwords at 0xB0 and 0xB2 supply the threshold and multiplier.

When D_800BE616 is clear, the trigger and callback must both differ from -1 and the lifetime must have reached or passed the trigger. D_8008F8E0 selects func_151A2F0C or func_151A3150. The trigger is cleared after the callback. The routine always forwards the previous position to func_1513170C and returns its result.

## Verification

All 45 words matched with five relocations and no guards. The MIPS harness compared all 192 particle bytes over 3,360 ticks with controlled secondary and base callbacks. It checked repeated updates, signed boundaries, both base results and trigger mutation during a callback. Two native builds passed 262,144 calls and rejected 16 mutations.

A further 16 MIPS ticks ran the real particle dispatcher, recovered update and base update with controlled secondary callbacks. The checks covered both callback indices, disabled and enabled paths, the previous position, velocity decay, movement and the byte fade.

Make preserved all 1,475 production object hashes, the map, ELF, guard CSV and 189,088 protected bytes. The linked recount reached 5,616/5,616 exact with no drift. The rebuilt 67,108,864-byte US ROM matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port claim.
