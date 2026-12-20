# Note 3453 - Player animation selection

## Selection and calling convention

The former zero-return placeholder now updates the current player's sequence state. It checks pause and cooldown flags, clears movement fields, applies status overrides in order and falls back to the animation sequence when needed. Each sequence entry is eight bytes. The playback call scales the speed and blend bytes by 0.01 and 0.1.

The retail scan found 11 direct calls across generated_49D30, game_77AD0 and game_981E0. The C caller at 0x15023748 ignores the result. Correcting its declaration to void lets IDO emit the four signed-byte operations directly in func_150235DC. Removing the four obsolete register guards left the entire caller object byte-identical.

## Matching and validation

The selector occupies 379 words at 0x1507F640 with a 72-byte frame. IDO produces 338 matching words before normalization. The remaining 41 expected-word guards cover a single branch-likely and delay-slot scheduling region at words 154 through 195. The comparison covered 256 predicate combinations, including the memory reads and the arguments live on each exit. All 64 compact jump-table destinations matched the linked table at 0x8009BBFC, including 23 explicit cases.

The unguarded candidate matched retail in 1,327 MIPS comparisons with controlled callbacks. Freestanding 32-bit tests checked 32,768 cases each at -O0 and -O2. Tools commit f569781d checks the linked code, jump table, status priority, sequence delay and playback arguments. All 67 selected tests passed. Gameplay was not tested.

Independent prediction, isolated Make and production agree on ELF SHA-256 `edaef62d26a706d159fb17eeebae38c505ae5a55364c43c4afa7140818937346`. Five symbol records reordered. All 5,925 other functions, 1,454 other linked objects and 189,088 protected bytes stayed identical.

Total 5,405 / 5,513 (98.04%). Game 4,732 / 4,840 (97.77%). The remaining 108 differences are in Game. The private shadow renderer candidate for func_15186794 remains uncredited.
