# Actor scripts and box hit coordinates - 2026-12-24

## Retain func_1505C7D8

Resource 96 gives the stack dependency from Note 3906 a concrete input. After relocation by func_1503D45C, the guest dispatcher func_1507BC14 runs script ID 1 from byte offset 240. Command 0x48 at offset 260 selects record 1 through func_1507B578. The actor's index at +0xD0 becomes 1 and the value at +0x114 becomes 200.0. The script waits at cursor offset 270 with timer 20000.

The US bank contains 191 records in 49 nonempty hit tables. Six records set bit 0x80 at +0x24. Resource 21 has boxes 1 through 3 and resources 43, 96 and 102 each have box 1. The linear scan found one direct same-resource box selection, in resource 96.

For each record we prepared registers at each of six call sites after selection. Only resource 96 ran the selection script. The other probes set the index explicitly. We varied incoming X/Z independently across (33, 44), (-7, 44) and (33, -18), both cold and after a round scan with an inactive target. At func_1505C1E4 the coordinates in D_800CC2C0 followed the incoming values. The box path read the stack slots at +0x15C and +0x154 without writing them. Initializing both in C would change observable output. The actor, target and caller setup are synthetic. Which sites execute during play remains unverified.

## Keep func_15079B30 under review

The loader func_1503D660 selects assets0F through func_1503D5F0. From the local US ROM the census reads 187 directory rows and 152 packed resources. Two of 121 script directories are empty (36 and 48). Guest relocation and func_1507BB28 lookup verified 1,076 IDs across 119 populated directories, with 1,054 distinct resource and start offset pairs.

Walking to the next start or directory with one byte for opcodes 0xF7 and above and five otherwise found 375 commands with opcode 0xC0. All use fields 1 through 11 and operations 0 through 4. Guest dispatch confirmed the nine apparent invalid fields from an unaligned scan fall inside operands of 0x1E (eight) or 0xD0 (one). This rules them out on linear paths only. Check numeric skips and label walks in func_15075400 and other cursor writes before ruling out the fallback from Note 3960.

## Verification

```sh
python3 -B scripts/actor_resource_census.py
python3 -B scripts/verify-1505c7d8-hit-coordinates.py
python3 -B scripts/verify-15079b30-script.py
python3 -B scripts/verify-assembly-inventory.py --boundaries --registers --interiors
```

Both guest code images passed the census with the same private US assets, 144 synthetic and 216 retail-record hit probes each, and 240 script cases each covering 17 switch destinations. The audit verified all 541 original slots. Of 134 assembly slots, two Game frame decisions remain open (func_15001460 and func_15079B30). The ELF hash agrees with Note 4099. No production changes, guards or conversion credit.
