# 2839 - Actor-link flag pass direct C match

Accepted 2026-12-02. `func_150619A8` in `conker/src/game_83300.c`
replaces its zero-return placeholder with the complete two-pass actor update.
All **105 words /420 bytes** emit directly from the existing O2/g3/mips2/o32
profile, with frame0x80, identical relocation bindings and no guards, insertions
or omissions. VA150619A8..15061B4C; prepared8EE58..8EFFC; no alignment tail.

Production: **4,814 /5,525 (87.13%) total**, **4,141 /4,852 (85.35%) Game**,
zero drift,711 different. Init492/492 and Debugger181/181 remain exact.
The90% goal needs4,973 total: **159 more accepted functions** remain.

## Recovered behavior and ABI

Visit the first25 of the26 actor records, stride0x32C. For each initially
active actor, decrement byte2FD when nonzero, call617BC then623F4, and set or
clear bit0 of byte2FA from the full-word result of623F4. Do not recheck activity
after the first helper. Queue the actor's index only after a false result and
when any of the four bytes20B..20E is nonzero. In ascending queue order, resolve
each nonzero link byte with83E90 and set the parent's bit when a returned actor
has that bit; stop at the first successful link. This is one ordered propagation
pass, not a fixed-point calculation.

The recovered signature is `void (void)`. The sole original direct JAL is
prepared462C0 /VA15018E10, in `func_15018DFC`; its next call to1501C870 discards
V0. No aligned literal target pointers occur in the prepared image. A local
typed declaration is added to `game_45B80.c`; all16 raw caller functions, pools
and the complete padded caller object remain unchanged. Shared headers remain
unchanged. Helper617BC already has `void (struct127 *)`;83E90 already returns
`struct127 *` from one s32 argument. The unrecovered623F4 deliberately retains
its existing `s32 ()` declaration/placeholder. Actual target code transports
one actor pointer inA0 and tests the fullV0 word. This work does not recover
that provider or qualify full gameplay behavior.

The private25-byte queue cannot escape and contains only indices0..24. At most
25 appends occur, outer counters remain0..25, and the four link accesses stay
inside each actor object. `u8` byte views preserve legal character aliasing and
the existing named SDK fields retain their widths. Timer/flag updates cannot
overflow signed arithmetic. Helpers may mutate accessible public actor state,
return null or aliased actor pointers, and clobber volatile registers and their
four outgoing argument homes; they do not obtain the private queue address.

## Source-shape evidence

The first screen had103 words with two extra saved registers: the compiler
hoisted a table base and stride for a multiply in the second loop. An explicit
signed local receiving the queued byte restores the original105-word shift
sequence and all saved-register lifetimes. Declaring the queue after the two
real actor pointers restores SP+0x5C. No dummy locals or padding fields are used.
The no-constant-register profile and other index forms are retained as rejected
private screens. The existing compiler profile and Makefile are unchanged.

## Qualification

- All105 raw words and their relocation bindings equal independently assembled
  original code. Both complete padding APIs equal independent original-function
  substitution byte for byte. All88 raw and padded neighbors and pools remain
  unchanged. The two original/proposed owner pairs use16 actual Make stages.
- Sixteen real GNU links independently place the table and all three providers
  across four address/carry groups. All105 linked words remain equal.
- 1,258 guest cases /5,032 executions cover original, raw and both padded
  streams; every queue length0..25; all256 link values in every slot; active
  full-word sign bits; timer0/1/255; full-word helper returns; null/self/cross/
  external aliases; public mutations; and volatile GPR/FPR/outgoing-home clobbers.
  Complete machine state agrees across all four streams. The corpus executes
  102 of105 words; all105, including the three unvisited words, are independently
  identical. The actual caller window adds16 executions; access cuts add336.
- 3,774 native SDK32 executions pass O0/O2/O3, separate translation units,
  strict aliasing and trapping UBSan. Real enclosing C subobjects preserve guard
  bytes; state words explicitly map guest numeric values to native endian order.
  Every public byte and ordered provider-call hash is checked. Eight bad sources
  are rejected: last-actor omission, timer underflow, truncated result, fourth-link
  omission, wrong flag, activity recheck, wrong index and reversed queue.
- Independent original/C whole-image links equal the every-byte prediction.
  Exactly339 bytes change:337 target code bytes and two target-size metadata
  bytes (12->420). No symbol permutation or comparison exclusion is needed.
  All720 protected owners /189,088 bytes retain SHA256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Fresh pre-install and installed replays pass in both isolated tools roots with
equal reports and closed imports/data. The packet freezes5,939 inputs and5,525
copies,33 independent qualified artifacts,3,802 twin dependencies and six task
files. Shared tools-check passes. Completed duplicate replay images may be
removed only after exact retained-canonical equality, with cleanup receipts.
Original, initial, qualified and committed evidence banks remain protected.

Source SHA256 `561db03fdf4fce402a5778789dd7aa7c73c6941d1f26bd53a16a3b7b27a02c1d`.
Padded owner SHA256 `28375d5702774460c7ba64c8540c77f6caeb26a62c8cc3d27396331917e00666`.
ELF SHA256 `02a3a808f26f9606e199dc5b421957e35f277b0865732e98c1f564cd12461ddb`.

Keep parked N138/N147, handwritten exclusions, real dirty sibling tools, saves
and host Release unchanged. Claude calls0; no host work or push. Continue the
ordinary Game inventory from the committed checkpoint; the90% goal stays active.
