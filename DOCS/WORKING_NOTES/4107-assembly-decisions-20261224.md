# Remaining assembly decisions - 2026-12-24

[Per-slot evidence](4107-assembly-decisions-20261224.tsv) reconciles the immutable Note 3626 inventory with the US build at 62a8daca. Of 541 original slots, 409 have moved to C. The other 132 slots occupy 69,572 bytes. The original class is historical. Each row gives the current reason for keeping that slot in assembly.

| Section | Slots | Current disposition |
| --- | ---: | --- |
| Init | 47 | 30 boot, SDK and machine entries, 10 coupled decoder slots, five shared diagnostic entries, one ordered device writer and one bitmap fill |
| Game | 84 | Eight frame decisions, 22 private register contracts, six caller or stack dependencies, 21 shared control paths, 21 signed arithmetic reviews, three 64-bit generator entries, two mixed code and data slots and one syscall |
| Debugger | 1 | CP0 TLB reader with a live consumer |

### Review boundaries

The eight frame decisions include func_15018500, originally classified for exit review. The six private dependencies include the five original leaf reviews and func_150A6538. Every entry in the register table was checked against the current direct calls. The shared-control evidence includes aligned inbound references and exits traced from slot entries. An aligned reference need not execute during play.

All 21 handwritten-marker slots contain at least one ADD, ADDI or SUB encoding with signed overflow exceptions. There are 167 such encodings. Replacing them with wrapping arithmetic would change the instruction contract. This static check does not establish authorship or prove an overflow occurs. Keep the two mixed ranges D_150A9C40 and func_150AA814 intact until their data and executable entry points are separated.

### Init bitmap trial

func_10005BE0 fills through the inclusive endpoint, increments v0 in the branch delay slot and then reads the halfword count. The 12 additional overlap probes run from all four caller sites. Destinations cover the start pointer, count or endpoint itself. Overwriting a count of eight with 0xFFFF produces a final byte of 0x7F. Overwriting the endpoint still leaves v0 one byte past the original last byte. These synthetic probes establish access order only.

Two private IDO batches tested 960 volatile-global combinations and 2,240 ordinary-global combinations, including explicit exit increments, separate old pointers and one-past returns. None produced the retail SB, BNE and ADDIU sequence or a 19-word function in these batches. The earlier 19-word trial in Note 985 used a different grouped layout and still missed the loop. Keep the original implementation. The trials do not rule out a future compiler match.

### Recheck

```sh
python3 -B scripts/verify-assembly-inventory.py --decisions --boundaries --registers --interiors
python3 -B scripts/verify-init-debugger-accesses.py
```

The inventory checked all 541 addresses, extents and linked bytes. The decisions report covers all 132 live slots. The register audit counted 307 calls from 134 Game slots. The access suite passed 160 ordinary and 12 overlapping bitmap cases, three MMIO stores and 130 Debugger cases. No production input, guard or conversion count changed after Note 4106.
