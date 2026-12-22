# Binding state events - 2026-12-22

## Game slice F15D0

func_15149434 dispatches to func_150C4B60 via D_8008A8D8 index 64 at 0x8008A9D8. Command 0x55 clears bit 1 of the binding state byte at effect offset 0x3E. Command 0x56 sets it. All other events go through func_15149514 with the payload, identity and effect addresses. The payload now uses an unsigned state byte. Two neighboring calls explicitly cast the effect address to the existing pointer parameter.

IDO emits all 34 instructions with one relocation and no guard. The two zero words after the original end label remain in place. The predicted symbol size change from 144 to 136 bytes accounts for the only difference in the object and ELF. The other 1,474 object hashes, map, guard CSV and 189,088 protected bytes stayed unchanged.

Guest tests ran 8,192 cases through the linked dispatcher and forwarding helpers. They compared 96 bytes of effect state and intercepted the release call to check the owner. Native tests exercised every event and state byte combination at two optimization levels for 131,072 calls and rejected 12 mutations.

All 5,635 converted functions matched with zero address drift. Of these, 3,929 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
