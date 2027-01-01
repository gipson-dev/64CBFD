# Relocation-aware instruction shifts

Tools revision 0604381b adds a separate view of the US guard ledger.
Run from the conker directory in PowerShell.

~~~powershell
python -B ../tools/rank_guards.py --shifts | Set-Content -Encoding ascii build/guard-shifts.csv
~~~

The default report still lists all 769 guarded functions in the same order.
The new report found 160 fixed-size groups with at least three consecutive
changed instructions moving together by one to eight words. Positive shifts
move to higher fitted offsets. The report compares the opcode and operands
as a complete word along with the ordered relocation list. Missing evidence
breaks a run. Insertions and omissions require separate alignment.

Each group contributes its longest run. The shifted_sites column counts
all matching changed sites at that displacement, including disjoint runs.
Ranking favors fewer unexplained edits and then longer runs. Repeated
instructions can coincide by chance. Review register lifetime, dependencies,
delay slots and callers before accepting a candidate.

| Function | Raw start | Fitted start | Run words | Shifted sites / edits |
| --- | ---: | ---: | ---: | ---: |
| func_1502C1A4 | 0x40 | 0x3C | 3 | 3 / 4 |
| func_15166118 | 0x94 | 0x8C | 4 | 4 / 6 |
| func_150641D8 | 0x4C | 0x54 | 9 | 14 / 17 |
| func_1505E0C4 | 0x378 | 0x374 | 4 | 7 / 10 |
| func_10009BE4 | 0x10 | 0x14 | 5 | 7 / 26 |

Private IDO trials on these five routines yielded no direct match. In the
actor display pass the four low-half relocations remain in a different
order. The double-quad initializer still stores through the allocator
result before loading the lifetime and coordinates. For the animation
loader the cleanup call itself moves by one word. The leading Init
candidate also needs the manager address and free-list register lifetimes
recovered. Source and guards remain unchanged.

Six ranking tests passed. An independent enumeration of the ledger checked
membership, direction, offsets, lengths and total hits for every group.
The existing ranking matched line for line. All 1,475 object hashes and
the production ELF, map, binary and progress CSV matched the previous
baseline. Linked recount was 5,919/5,919. The 67,108,864-byte US ROM
matched SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
