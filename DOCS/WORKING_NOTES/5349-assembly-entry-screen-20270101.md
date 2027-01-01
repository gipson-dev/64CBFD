# Retained assembly eligibility review

At `a5cb4f6f0`, the [entry scan](../../scripts/audit-assembly-entries.py)
checked all 132 remaining assembly symbols and 69,572 bytes against the
linked US ELF and checksum-verified code. The [per-entry report](5349-assembly-entry-screen-20270101.tsv)
agrees with [the earlier inventory](4107-assembly-decisions-20261224.tsv)
on the complete set of symbols, sections, sizes and original classifications.
No entry is cleared for conversion by this review.

## First signal found per entry

| Section | Machine | Boundary | Control | Trapping | Registers | Inspect | Total |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| Init | 25 | 0 | 4 | 1 | 3 | 14 | 47 |
| Game | 1 | 33 | 9 | 18 | 7 | 16 | 84 |
| Debugger | 1 | 0 | 0 | 0 | 0 | 0 | 1 |
| Total | 27 | 33 | 13 | 19 | 10 | 30 | 132 |

The scanner walks direct paths starting at every C and assembly entry
and follows transfers to interior targets. It found 17 slots with such
incoming targets. It counts transfer sites, including cross-slot delay
dependencies. Reachable bytes include delay slots. It cannot resolve all
indirect targets, infer live caller data or prove that a path runs in play.

The first applicable signal wins. Machine covers CP0, cache, floating-point
control and syscall instructions. Boundary covers shared transfers or
interior entries. Control covers unresolved exits or no observed return.
Trapping flags signed arithmetic encodings, including copies that cannot
overflow. Registers flags possible temporary or floating-point inputs
read before a local definition in a straight-line prefix. This limited
check stops at a transfer or unsupported instruction. For example, two
decoder helpers consume f16 through f18 and the glyph routine at
0x10007D28 reads r9 through r12. None of these signals alone establishes
authorship or a permanent requirement for assembly.

## Review of the 30 entries without a signal

* **Init**. Keep the eight remaining decoder entries in 0x10006240 through
  0x1000709C together with the two register-dependent helpers. The wrapper
  saves ra at sp+0 and the decoder allocates 2,696 bytes. The inner entry
  at 0x1000632C uses sp+2668 before creating any local frame. Preserve the
  SDK thread queue pair at 0x100079D8 and 0x10007A24, bzero and sqrtf.
  The MMIO writer requires three ordered stores. The bitmap at 0x10005BE0
  remains the strongest isolated fitting candidate. Preserve both captured
  endpoints, the final increment in the delay slot and the signed count
  reload after the inclusive fill. The current alias tests confirm that a
  destination can overwrite the count. A replacement must fit 19 words.
* **Game**. Keep the visibility and triangle routines at 0x150183D0 and
  0x150A4B04 with their shared frames. The camera and resource routines at
  0x15044660 and 0x1505C7D8 consume incoming stack bytes. The wrapper at
  0x150A6538 has a specific outgoing stack layout. The two renderers at
  0x150A6860 and 0x150A7DF0 need the original interior entries or save
  conventions. Preserve guMtxF2L rounding and store order, the pre-frame
  saves at 0x150A7A48 and 0x150A8050, the floating-point contracts at
  0x150A9984 and 0x150AA9A0, the three 64-bit random-state routines and
  the caller window at sp+0xA0 in 0x151F8CF0. These decisions rely on
  the existing register and caller studies alongside the new static scan.

## Checks

Run from the repository root after building the US version.

```sh
python3 -B scripts/audit-assembly-entries.py
python3 -B scripts/test_assembly_boundaries.py
python3 -B scripts/verify-assembly-inventory.py --retention --registers --boundaries --interiors --decisions
python3 -B scripts/verify-init-debugger-accesses.py
python3 -B scripts/verify-guard-counts.py
python3 -B scripts/verify-us-rom.py
```

All 12 scanner tests passed. The inventory rechecked 22 register decisions
and 307 Game calls in 134 caller slots. Guest checks covered 12 bitmap
overlaps, 160 bitmap caller comparisons, the three MMIO stores and 130
Debugger comparisons. All 5,919 linked functions still match. The 64 MiB
US ROM retains SHA-1 `4cbadd3c4e0729dec46af64ad018050eada4f47a`.

Separate Init compiler screens tried 8,192 loop and comparison layouts
for func_1000E934 and 2,048 parent-pointer variants for func_1000B3D4.
These counts include equivalent spellings. Neither improved the two and
three remaining differences respectively. No source or guard change was
installed. Recheck eligibility after any future changes to callers, slot
ownership or compiler evidence.
