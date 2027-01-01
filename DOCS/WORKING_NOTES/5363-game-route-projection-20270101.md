# Route projection register allocation

[func_150891E8](../../conker/src/game/generated_B3020.c#L1643) now reads
the mode directly instead of reusing the outer index. Index-first pointer
addition restores more of the retail register assignments. Loading the
initial distance before the previous node index places the D_8009DA08 low
relocation at raw +0x2A0. Its former +0x2A4 slot now loads the previous index.

| Raw input disposition | Before | After |
| --- | ---: | ---: |
| Check only | 143 | 180 |
| Replace word | 178 | 141 |
| Omit word | 14 | 14 |
| All rows | 335 | 335 |

Of the 335 input checks, 45 stopped modifying words and eight began
modifying them. The net reduction is 37. All output words, output
relocations and omission flags stayed fixed. Game now has 57,868 modifying
rows. The US total is 64,183 modifying and 2,741 check-only rows.
Guard-free C remains 5,161 of 5,919 (87.19%).

## Remaining work

The five-neighbor scan accounts for the entire 14-word excess. The first
two iterations each copy the candidate index. Each of the final three
has a delay-slot nop and repeats a table load, shift and addition.
A byte-offset variant reached 124 differing words after alignment but
changed three branch-likely instructions and their delay slots. It stayed
private. The adopted version retains all branch targets and instruction
mnemonics after accounting for the two independent loads at +0x2A0/4.
The next experiment should target reuse of the candidate node address
across both mode branches while retaining the live table lookup.

## Validation

The private replay under conker/build/asm-5368-private used both Make
profiles with assembly processing. The normal profile retained 335 words
and the no-unroll profile retained 246. All other parsed function bodies
and relative bindings matched in both. The fitted object matched its
baseline hash. The actual padder rejected all 335 single-word corruptions
and all 18 individual binding removals.

The raw normal-profile body and retail agreed on public memory and calls
in 575 guest cases with linked helpers. The native route harness passed
8,225 cases per build at -O0, -O2 and -O2 with UBSan. It rejected all six
negative controls. This replay used the current candidate and declarations
in place of the historical frozen inputs from [Note 1558](1558-route-projection-native-qualification-and-installed-byte-match-20261018.md).

The private link reproduced the ELF and code binary. Targeted production
Make preserved 1,475 object hashes, ELF, map, code binary and progress CSV.
All 5,919 converted functions matched. The 67,108,864-byte US ROM matched
SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a.
