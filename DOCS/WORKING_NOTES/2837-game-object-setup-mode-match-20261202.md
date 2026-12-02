# 2837 - Object setup-mode dispatcher C match

Accepted 2026-12-02. `func_15083384` in
`conker/src/game/generated_AEB40.c` now applies setup flags, initializes the
linked object's byte, and selects animations 118, 120 or 119. Its interface is
`void (struct127 *object, s32 setupId)`. The recovered caller declaration in
`generated_20AE20.c` agrees with that full-word argument; its existing unsigned
byte conversion is explicit at the call. All 60 raw caller functions, its pools
and its complete padded object remain unchanged.

Production is **4,812 / 5,525 (87.10%) total**, **4,139 / 4,852 (85.31%) Game**,
zero drift and 713 different. Init remains 492/492 and Debugger 181/181 exact.
**161 more accepted functions reach 4,973/5,525 and the 90% goal.**

## Source, ABI and the scheduling boundary

Retail VA `15083384..15083568`, prepared ROM `B0834..B0A18`: 121 words,
484 bytes, frame0x20, no alignment tail. The source emits 120 words with the
same frame and 110 aligned exact words. Ten expected-word replacements and one
inserted load restore a proved edge-specific delay-slot clone. This is a guarded
semantic C match. No register-allocation guards, omissions, profile changes,
layout edits or comparison exclusions are used.

On the second 29..32 branch, raw words54/55 branch to the common animation
reload while storing flags in the delay slot. Retail stores flags first,
branches past the common reload and clones that reload into its delay slot.
Both routes perform the same flag store before reading the private animation
home. Eight crossing branch distances change by one word. Every other word,
including the four unreachable defensive-switch instructions, is preserved.

The unsigned range gate `(setupId-9) mod2^32 <30` selects exactly9..38.
All other 32-bit modes take the default path without evaluating bounded-group
arithmetic. Modes9/15 OR flag2; modes13/14/15 select animations118/120/119;
modes17..28 reset and mask the grouped flags; modes29..32 reset the pair flags;
modes37/38 set linked byte0x1B2 when the pointer is nonnull.

`unk94` is the actual SDK signed32 member at0x94; `unk31C` is the pointer at
0x31C. Its dynamic layout is unresolved and the code intentionally uses an
opaque unsigned-byte view. Linked storage must be valid through0x1B2. The
existing SDK struct126 size alone is insufficient; no fictitious member is added.
The known recovered caller allocates0x1C0 bytes for the relevant object classes.

The local animation helper declaration matches its actual definition:
`u8 *(u8 *,s32,f32,s32)`. Its four physical words are object, animation,
zero float bits and zero mode. Its returned pointer is ignored. The existing
shared-header logical variant remains untouched. Two original JAL sites exist:
`15083064` transports the full32-bit result of property selector1; `151E81B0`
loads setup mode as an unsigned byte. Neither caller observes the void result.
There are no aligned literal function pointers to this target.

## Table and complete owner preservation

The existing whole-pool binding remains `jtbl_8009CC40_game`, VA8009CC40.
The active target table is at8009CD54 / prepared241814, offset0x114. The raw
pool grows288->400 bytes. Its first276 bytes and all69 prior relocations are
unchanged. Twelve old trailing zero bytes become part of the new120-byte table;
the new pool ends with four zero padding bytes. All30 new case targets agree
with retail under the proved code-index mapping. Blanket pool equality is not
claimed. The runtime data owner retains all124 original table/padding bytes.

All30 other target-owner function payloads and relocations are preserved.
Both complete padders emit identical text and relocations and each equals an
independent original-assembly substitution within its own API. Their object files
are not identical: the generic layout API omits20 interior jump labels retained
by the production generated padder. Removing exactly those declarations and the
one documented comment difference accounts for all emitted assembly differences.
The production owner and independent original owner are byte-identical.

## Fresh qualification

- 380 symbolic executions cover arbitrary ordinary public-byte expressions,
  null and four linked-storage alias classes, every accepted dispatch mode,
  the algebraic full-word default partition, initialized private homes,
  saved-register/SP preservation and an opaque mutating helper. Seven bad
  instruction controls are effective. Raw/retail coverage is116/117 words;
  their four unreachable words remain literal after alignment. Code-pointer
  carriers are related by the independently checked table label mapping.
- 3,800 guest cases /15,200 executions compare retail, raw and both padded
  streams. Public bytes, four helper words and saved registers agree. Retail
  and normalized complete machine states agree. Two actual caller windows
  contribute1,176 executions; original/normalized access cuts contribute162.
  Void return values are not compared. Guest fault-state checks do not claim
  portable C fault behavior.
- 2,000 actual SDK32 layout cases /6,000 native executions pass O0/O2/O3,
  strict aliasing and trapping UBSan. The entire object/guard/attached storage
  is checked. Ten bad sources fail, including narrowing the mode to u8, wrong
  animation/masks/offset/shift/pair boundary and wrong helper float/mode.
  Each kernel entry aligns the stack and calls C through a real ABI call.
- Ten effective bad-guard controls exercise both padders. Sixteen real GNU
  links independently place the table and helper across low-half carry
  boundaries and compare all121 code words plus all30 table relocations.
- The actual five-stage target and three-stage caller recipes reproduce the
  qualified owners. All91 raw functions agree; every compact byte is predicted
  including the checked timestamp fields. Independent original/C full images
  equal production byte for byte. Exactly376 bytes change:374 target code bytes
  and two size bytes,12->484. No address, section, extent, unrelated symbol or
  protected data changes. All720 owners /189,088 protected bytes retain SHA256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both isolated tools roots pass fresh pre-install and installed suites with equal
reports and closed imports/data. The packet freezes5,906 inputs,5,492 snapshots,
54 independent qualified artifacts,3,778 twin dependencies and12 task files.
An initial installed replay exposed a fixture-only phase error: its old stub
reference recipe read live newly installed guards. The reference now explicitly
uses the frozen CSV. The41-file failure bank retains the old task version,
receipts and five installed outputs; only those five task-owned outputs were
temporarily restored before repeating the complete pre/installed qualification.
The original qualified bank was not rewritten and production source did not
need a semantic fix.
The real dirty sibling is preserved. Shared tools-check passes. Claude calls:0.
These are static, compiler and machine-model checks; no host/gameplay acceptance
is claimed. Host Release, parked N138/N147, handwritten exclusions and saves stay
protected. There is no push.

Next: continue the remaining ordinary Game inventory from this accepted bank.
The wider90% goal stays active; unqualified private work receives no credit.
