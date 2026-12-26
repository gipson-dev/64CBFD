# Restore numeric heading constants in three Game functions

Following [Note 4298](4298-game-impact-heading-direct-20261226.md), the word patch table no longer introduces any references to `D_7FFFC000`. The reference assembly and its absolute symbol remain intact. IDO already supplies the 0x8000 upper immediate used by the unsigned conversion fallback and the signed -0x4000 quarter-turn adjustment. They operate on different registers.

| Function | Name | Raw offsets | Fitted offsets | Guard rows before and after |
| --- | --- | --- | --- | --- |
| `func_151D40D4` | `submitPairedImpacts` | A4, DC | A4, DC | 4 to 2 |
| `func_150D942C` | `clipAndFadeMotionTrail` | 504, 52C | 508, 530 | 49 to 47 |
| `func_1502178C` | `applyActorGroupChannels` | 474, 498 | 474, 498 | 264 to 263 |

Offsets are hexadecimal. The motion trail has an earlier inserted instruction. The actor-channel adjustment still needs the register change from 0x2582C000 to 0x244CC000. All three C bodies remain unchanged. No direct match credit was added.

The paired impact routine still swaps the direction reload and conversion constant at +0x44 and +0x4C. A private angle local recovered this order but moved four accesses to the origin pointer and actor index on the stack. That candidate stays private.

## Verification

Run `python3 -B scripts/verify-game-heading-literals.py`. The check recompiles all three owners, inspects the raw and fitted immediate fields and relocation sites, verifies the paired impact swap, and independently binds all 4,240 fitted bytes against the production ELF and retail image.

Before installation, each object changed only two text bytes, lost two relocations and dropped the now unused undefined symbol and its name. All 98 neighboring functions and the 1,499 remaining relocation records retained their bindings and order. The private link reproduced the loadable binary. Only .symtab and .strtab differed in the ELF. Every symbol retained its name, value, size, binding, type, visibility and section. The production ELF matched the private prediction. The map, progress CSV and loadable binary retained their previous hashes. All 1,475 objects matched their predicted hashes, including 1,472 unchanged objects.

Independent production verification matched the full 67,108,864-byte US ROM with SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`. All 5,919 linked C functions match without address drift. The assembly audit retained 132 slots. Existing duplicate Make recipe warnings remain. No new live gameplay or native behavior test was run for this metadata change.
