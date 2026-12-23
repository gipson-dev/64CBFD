# Effect request for tag 13 - 2026-12-23

func_15136918 builds a kind 0x55 descriptor at sp+0x48 and passes tag 13 to func_1513C73C. A signed lifetime of -1 selects 300 and flags 0x300. Other values add 32 with halfword narrowing and set bit zero. Both scale arguments come from f12. The signed stack value is forwarded in a full word and the existing factory interface consumes its low byte. The return register carries the factory result.

The US Game scan found no direct JAL and the decompressed image had no aligned address literal. The interface follows observed register and stack accesses and the callee definition. Indirect use and the visible effect remain unconfirmed.

## Compiler comparison

IDO emitted all 65 words and one call relocation directly. Eight unused stack bytes preserve the descriptor offset in the 112-byte frame. The private build included the separate func_15138BC0 object and jtbl_800A4350_game binding required by this Make rule. Its padded object matched the complete original owner. No guard changes were needed.

## Checks

Retail, relocated raw and padded MIPS each passed 192 synthetic calls with the factory intercepted. Checks covered the initialized descriptor bytes, stack and register arguments, signed lifetime boundaries, both scale copies, null and non-null returns and stack restoration. Native 32-bit tests exercised every signed halfword lifetime at both -O0 and -O2 with undefined-behavior traps. Both configurations rejected mutations to the default duration, explicit flags, duration bias and options. No gameplay test was run.

Production Make rebuilt the owner. All 1,475 objects, the map, ELF and decompressed image retained their baseline hashes. All 189,088 protected bytes passed. Only the target's language changed in the progress data. There are 93,765 existing word guards. All 5,792 converted functions match with zero address drift. Independent US ROM verification passed for 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.

The inventory verified all 541 original slots. The remaining 259 assembly functions occupy 215,140 bytes, including 121 frames for further caller and ABI review.
