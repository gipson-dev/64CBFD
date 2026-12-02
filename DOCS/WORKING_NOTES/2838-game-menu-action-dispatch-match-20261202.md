# 2838 - Menu-action dispatcher C match

Accepted 2026-12-02. `func_151E4BD8` in
`conker/src/game/generated_20AE20.c` now clears menu transition state, checks
four player slots, resolves the selected action, submits its scene request and
sets completion flags after the finalizer. Its recovered ABI is `void (void)`.
All59 neighboring functions, including both callers and Note2837's explicit
setup-byte conversion, retain their raw payloads, bindings, padded addresses
and pools. No shared header, Makefile, layout or conversion row changes.

Production is **4,813 / 5,525 (87.11%) total**, **4,140 / 4,852 (85.33%) Game**,
zero drift and712 different. Init492/492 and Debugger181/181 stay exact.
**160 more accepted functions reach4,973/5,525 and the90% goal.**

## Retail slot and source

VA151E4BD8..151E4DC4, prepared212088..212274: **123 words /492 bytes**,
frame0x20, no alignment tail. Original SHA256
`60e138efe3bf717f4031a538f730f46d527c67ea9f29d6133d63f422743ae70a`.
The stock O2/g3/mips2/o32 source already has123 words and the correct frame.
**81 words emit directly;42 checked register/schedule replacements** recover
the complete original payload and relocations. There are no insertions or
omissions. This is a guarded semantic C match, not a direct compiler match.
Count-first declarations and direct global-menu access were screened without
improvement before choosing the current readable body.

Preserve both signed selector reads around the0xF369 button-mask store. The
first selects action byte7; the second selects gate byte5 in a10-byte record.
For a nonnegative gate, count exactly those four signed player bytes equal1,
retain the original signed-byte narrowing, and test count>=2. Action-2 with
zero defer takes the special exit. Other negative/multiplayer routes request
sequence29; the ordinary route reads a signed halfword with record stride4.
Submit the five physical words `(6,sequence,0,0,1)`, call `func_151E557C`, then
write both completion flags. Provider returns are ignored.

The normal input contract uses the preserved20 menu records, valid observed
selectors0..19, six sequence records and ordinary accessible menu/global
storage disjoint from the immutable tables and the unescaped private frame.
The proof admits every pair of valid observed selector values, so it includes
aliases where the button store changes the second selector. Corrupted selectors
outside the prepared record object are not a portable C input contract.

Menu storage is200 bytes at800AB68C /prepared25014C, SHA256
`c5a6977974b07fafe8e20eaf51940d682fe434bcc230aa0c0898eaf0498b2e8d`.
Sequence storage is24 bytes at800AB7BC /prepared25027C, SHA256
`aabba3f0eb5995cec9b8a9f48bc8d607625f519a102bdfc586b8062bbfc86e27`.
Both agree independently between prepared ROM and the frozen ELF; all224 bytes
remain unchanged in the final image. Existing byte-array aliases are retained.

## Callers and proof

The sole direct JAL is prepared2129EC in `func_151E53E8`. Its callback
registration materializes the address at212904/21291C and stores it in
D_800E0A88. `func_151E4EE8` invokes that cell through the actual JALR at151E501C.
Both continuations restore RA and return without consuming V0. The typed C
callback cast is already void; no companion source change is needed.

The public trace proof compares25,600 symbolic executions across400 selector
read pairs,16 player-equality partitions and zero/nonzero defer. Player reads
retain arbitrary signed-byte expressions; buttons retain arbitrary16-bit bits.
Ordered reads, writes, both calls, all five scene words, RA/SP and private homes
agree. Every raw and retail word is covered. Six bad instruction controls are
effective. Equal public operations establish the ordinary memory relation for
consistent aliases; this does not claim raw volatile-register, PC or fault-state
identity. Forty additional symbolic executions check independent rebases.

## Fresh qualification

- 5,120 guest cases /20,480 executions cover original, raw and both padded
  streams, every word, player-byte classes, defer sign bits, button-induced
  selector aliases, signed sequence boundaries and provider mutations. All
  public bytes, scene words and saved registers agree. Original and normalized
  complete machine states agree. Actual direct/callback windows add48
  executions; original/normalized access cuts add276 executions.
- 2,560 SDK32 cases /7,680 native executions pass O0/O2/O3, separate translation
  units, strict aliasing and trapping UBSan. The actual u16 subobject and its
  enclosing byte view make the native alias defined. The guest's big-endian
  high byte maps explicitly to native+1. The recovered function body is unchanged;
  its button global is projected through the shared native view header. All
  named fields, five request words, menu/guard bytes, pointer identities and
  markers are checked. Ten bad sources fail, including unsigned sequence loads,
  stale selector caching, wrong masks/counts/strides and premature completion.
- The first native linker-only alias fixture passed O0 but failed O2 at row538:
  state3 instead of6. That fixture did not express the enclosing-object alias
  in C. Its11 original files and diagnostic are retained. The defined shared
  C view passes all profiles and controls; no production semantic change was
  needed. Each kernel entry aligns the stack and calls C normally.
- Both complete padders match independent original-assembly substitution within
  each API. Their text and relocations agree. The generic API omits the generated
  padder's interior jump labels; removing exactly those declarations and
  coalescing three split zero-padding runs accounts for all emitted assembly
  differences. All59 neighbors and pools are preserved. Eight bad-guard controls
  are effective. Sixteen actual GNU links qualify48 relocation sites with18
  data symbols placed independently across carry boundaries.
- The complete three-stage actual Make recipe preserves60 raw functions and
  predicts every compact byte, including38 validated timestamp records.
  Independent original/C images equal production byte for byte. Exactly437
  bytes change:387 target code bytes,24 symbol-table bytes and26 string bytes.
  The24 symbol bytes include the target size update12->492. Seven named
  definitions have a closed serialization permutation; every name, value, type,
  size and string multiplicity is independently verified. There are no address
  moves, changes to section boundaries or blanket comparison exclusions. All720 protected
  owners /189,088 bytes retain SHA256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass fresh pre-install and installed qualification with equal
reports and closed imports/data. The packet freezes5,919 inputs,5,505 snapshots,
49 independent qualified artifacts,3,790 isolated twin dependencies and12 task
files. Shared tools-check passes; the real dirty sibling is preserved. Old
reference recipes use the frozen guard CSV in every phase. Claude calls:0.

This is compiler/static/machine-model evidence, not live gameplay acceptance.
Preserve parked N138/N147, handwritten exclusions, saves, all initial/qualified/
frozen banks and host Release. No host work or push. Continue ordinary Game
matching from this committed bank; unqualified private candidates get no credit.
