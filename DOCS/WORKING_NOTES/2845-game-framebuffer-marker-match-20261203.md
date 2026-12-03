# 2845 - Framebuffer marker natural C match

Accepted 2026-12-03.

`func_15040D9C` in `conker/src/game_6E240.c` replaces its zero-return placeholder
with the complete carried-pointer8x8 pixel marker. VA `15040D9C..15040FCC`,
prepared `6E24C..6E47C`: **140 words /560 bytes**, frame8. All140 raw words
and named relocations equal retail directly from the existing O2/g3/mips2/o32
profile. **Zero guards, insertions or omissions.** This is one source change;
the Makefile, all shared headers, guard CSV and layout stay unchanged.

Production: **4,820 /5,525 (87.24%) total**, **4,147 /4,852 (85.47%) Game**;
Init492/492, Debugger181/181, zero drift,705 different. The full90% goal is
active: required4,973, **153 more**.

The cursor begins at framebuffer[!selector]. Every pixel storesF800 through
the carried cursor, reloads framebuffer[selector], storesF800, reloads the
scratch pointer and stores zero. The final scratch cursor carries into the
next pixel and row. Each store independently reloads width. Coordinates are
200+column+x and225+y, with8 rows and8 columns. Replacing this with independent
fixed buffer bases or caching the reload-sensitive globals changes retail.

The canonical globals remain: u8 selector `D_800BE9C0`, s32 width
`D_800BE620`, s32 scratch address `D_800BE9C4`, s32 framebuffer addresses
`D_8002AAE8[2]`. Explicit u32 width/address arithmetic and u16 pointer casts
recover the32-bit operations without changing declarations. The local source
interface is `void(u32 column)`. There are no prepared direct JAL/J entries or
aligned literal pointers to any target word. An audit of518,220 original Game
words finds no external branch to the entry or interior. The preceding function
returns before this entry. No original caller window is invented.

The register CFG proves every140 operation uses defined inputs, S0 is saved
before its overwrite and restored on return, and SP returns to its original
value. There are no outgoing calls or other saved-register writes. The original
machine leaves V0 at the final inner count8; the C emits identical instructions
and retains that register result. No explicit portable C return-value contract
is inferred for the void interface. An explicit integer-return source experiment
emits142 words and is retained privately, rather than used to alter matching.
Unknown runtime-computed callers are not asserted absent by a static scan.

This owner contains four functions. Both actual old/new three-stage recipes
(IDO,padder,assembler) reproduce their complete objects. All three neighbors
and pools are unchanged. Both complete padding APIs produce the identical
selected object and equal independent original-target substitution. The
generated inventory is explicitly ROM/layout-derived, not described as lost
original assembly. No preprocessing stage is invented for this plain C owner.

Guest qualification runs352 cases /1,408 executions across original, raw C and
both padded streams. Every140 word is visited. All192 stores, retained bytes,
access traces, registers and V0 agree. All54 combinations of three buffer
choices and the two legal selectors are covered, including coincident buffers,
overlapping rows, width0/1 and wrapped unsigned columns that still form valid
pixel indices. Sixteen guest-only cases allow stores to change the selector,
width, scratch pointer or framebuffer table. Those cases qualify MIPS reload
order, not portable C type-punning. There are240 access-cut prefix executions.

SDK32 tests run336 legal cases /1,008 executions at O0/O2/O3 with strict
aliasing and trapping UBSan. The independent fixture runs at O2 in its own
translation unit. Every one of480,000 pixel halfwords per case is checked,
along with guards and unchanged globals. Expected sparse changes come from
the independent guest reference; all untouched pixels retain their initial
pattern. All54 legal buffer/selector aliases pass. All ten semantic wrong
sources exit20; four guest word controls and four ABI controls also reject.

Four independent global-parent placements with lows7FFC,8000,FFFC,10000
exercise20 actual GNU links, including the real raw compiler object. All140
words match literally, and48 actual linked executions cover legal buffer
sharing and guest-only global overlaps. Both isolated tools roots replay the
sealed source, complete owners, ABI, guest/native and whole-image checks.

Independent substitution and selected C predict the same entire ELF:
`76ef5c9d8b4b25f5f0f071393c7dd5734db8b723f62f8088bf389bc34ed39484`.
All415 differing bytes are explained:413 target code bytes and two symbol-size
bytes (12->560). There is no symbol reordering or comparison exclusion.
All720 protected data owners /189,088 bytes retain SHA256
`0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.
The production build uses its one actual compiler command, and the actual ELF
must equal this prediction. Unchanged broad header/debugger evidence is reused
with identical input fingerprints; no broad header rebuild is claimed.

The frozen baseline has6,139 inputs /5,837 copies, plus its graph archive;
37 independent qualified artifacts retain replay evidence. Tools are committed
before the consumer, then the committed bank is replayed in both tools roots
with six effective drift controls. The graph retains old IDs and reconciles
the changed source/task ASTs through a scoped refresh. Dirty real sibling tools,
held candidates, saves and frozen host Release are preserved. No push or host
edit/build/launch is part of this change.

Next inspect `func_15040FCC` (game_6E240,180 words,frame0x10), after current
graph and complete original/input/boundary qualification. No credit yet.
