# 2815 - Timed packet renderer guarded match

Date: 2026-12-01. Target `func_1515BBF0`, owner `generated_188F90`.

Replaced the zero-return placeholder with the complete semantic packet renderer.
All **152 retail slot words / 608 bytes** now match, including the unreachable
second return pair. The executed retail body has 150 words. Raw C emits 151
words in the retail 120-byte frame. This is a guarded match, not a direct C
match: 24 expected-word rows normalize register/scheduling differences, omit
one redundant argument move and retain one unreachable retail JR RA; ordinary
slot padding supplies its zero delay word. The stock O2/g3/mips2/o32 profile
and five-stage owner recipe are unchanged.

Production: **4,790/5,525 (86.70%) total**, Game **4,117/4,852 (84.85%)**.
Init492/492 and Debugger181/181 remain exact. Zero drift,735different,
**183 more matches to4,973/5,525 for90%**. Conversion rows/bytes and the
denominator are unchanged. The wider goal remains active.

## Contract and recovered behavior

The renderer is registered at D_8008B4A8[97].draw, prepared pointer0x231324,
with no direct JAL callers. The original two dispatcher windows were run in
16 cases. The recovered interface is Gfx *(Gfx *,PacketRenderRecord1515BBF0 *,s16).
The third argument is unused in the body but its incoming word home remains
exact. No shared declaration, table, layout or assembly changes were needed.

Two14-argument color helpers run before geometry state setup. The first reads
record20..27, scale28 and unsigned mode29; the second reloads20..28 and uses
unsigned mode2A. Four signed halfword outputs each occupy entry-SP offsets
-8/-10/-12/-14 and -16/-18/-20/-22. A sync byte is initialized at entry-SP-5.
A measured four-byte local gap is retained with no invented purpose.

The geometry helper reads record30/34 after both color providers. Color and
texture helpers share the sync pointer and can retain or rewrite all previously
escaped outputs. The texture helper receives D_80090B60+12*record10, packed
record18, the same cached texture index, zero dimensions/options, sync and3.
Combiner selection uses record2C. Render mode combines flags11 bit2,80000,
live D_800D2C9C and2CA0 with the two words at D_800A4AC8[record2B] (stride8,
word0 read before word1). Provider mutations and all later reloads are preserved.

The actual SDK macros emit01004008 with the four vertices at record50, then
05000204/0 and05000406/0 for triangles0,1,2 and0,2,3. The cursor advances24bytes
after all helper commands. The local view names describe measured fields;
unidentified bytes retain offset names.

## Explicit tail and compiler accounting

VA1515BBF0..1515BE50, prepared1890A0..189300; original slot SHA-256:
0aa044c396adc9b0997069e03994498f6cbadb2bee638a0357e2e658f629f526.
An entry-based CFG reaches all150 executed words, returns at1515BE40/BE44,
and cannot reach the JR RA/NOP at1515BE48/BE4C. A whole prepared-image aligned
literal/direct-J/JAL/relative-branch census finds no references to that tail.
This does not prove absence of every arbitrary computed entry. Both tail words
stay exact at their original addresses; no new function boundary is asserted.

This follows the established [Note1281](1281-game-record-motion-guarded-tail-match-20261011.md)
protocol. Raw word128 is the redundant argument move01202825. The guarded
stream first assigns the final argument value directly and omits that move.
The row at the last real return-delay NOP appends03E00008. The resulting symbol
extent is604bytes (151words), with the last zero word in the608-byte slot gap.
The independent original-assembly reference keeps all original words and uses
that same explicit604-byte symbol extent. No tail bytes are discarded or
credited as newly invented C behavior. Original source ownership/direct tail
recovery remains unknown.

128 aligned executed words match directly. An all-path symbolic proof covers
both flag branches with a fresh value for every ordered public read. All
helpers may observe/rewrite every escaped local and clobber volatile o32 state.
Ordered public reads/writes, calls/arguments, escaped physical addresses,
return cursor and preserved GPR/FPR/RA lifetimes agree. Six effective controls
cover sync, color, texture address, vertex base, triangle and table read order.
The proof concerns ordinary valid objects; no MMIO/asynchronous/fault claim.

## Qualification

- 512 cases /2,048 guest executions across original,raw and both padded streams.
  Full public memory, ordered accesses, mutable color outputs, argument homes
  and aliases are checked. Five deliberate ISA errors fail. Additional tests
  connect the two original color helpers (206words,64cases), and both original
  dispatchers (19words,16cases). Other helpers are bounded o32 providers.
- 438 ISA-checked SDK32 C cases at O0/O2/O3:1,314 executions, UBSan, strict
  aliasing and no inlining. All record/output/table/global-flag bytes and
  initialized escaped observations agree. Six compiled C controls fail.
- Both complete padders equal independent original-ASM substitution byte for
  byte across the entire owner. All10 raw/padded neighbors and pools remain
  unchanged. Both stale expected-word controls fail. Removing the retained
  tail is rejected by whole-owner equality in both routes.
- Actual five-stage Make passes. All compact bytes are predicted, including
  all39 source-record timestamp fields, with zero exclusions. Sixteen real
  GNU links move14 relocation sites across four placement groups, including
  six HI/LO sites and carry boundaries. All151 explicit symbol words agree.
- Independent original-ASM and actual-C full images are identical. Exactly468
  baseline bytes change:466 target-code bytes and two symbol-size bytes
  (12to604). No growth, symbol/string permutation, address drift or exclusions.
  Every other loaded byte remains exact. Protected Game data:189,088bytes,
  720owners, SHA-2560bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670.
- Fresh primary/isolated preinstall suites:four tests,seven equal reports.
  Fresh installed suites:four tests,five equal reports. Shared tools-check
  passes. Every observed import/data input is frozen or task-pinned. The real
  dirty sibling tools checkout remains unchanged. Earlier receipts are kept
  as historical evidence and are not presented as fresh neighbor-suite runs.

Selected source SHA-256: 712c289d415f687965dab5ce52f359db7c8bc821574287fa4a38c791dd408a75.
Raw owner: 6242e488460d1ba47ec1e65c253a6aec0963991a3e9569c0352cc151b4b47401.
Padded owner: 43f44e119b15adb8c6b08e3f5360a2b8584fc80fc54efeabaddc2529039d111d.
Strict predicted ELF: f131d544faf0fa528b5333f66f0e93792604c18cd03b2230f445c802ab95e724.
Tools commit: c3e845b8f1ba077bff58fdc57014b1b0fdf61681.

Evidence: conker/build/game-timed-packet-renderer-1515bbf0-n165-private/.
Baseline,qualified-snapshot and qualified-inputs remain immutable. Tools commit
precedes consumer. Graph reconciliation retains old IDs and audits current
definitions; it is scoped AST work, not full corpus extraction. README gets
aggregate rows only. No host edits/builds/launches; Release remains frozen.
Claude calls0. Retail matching does not establish host gameplay parity.

Next: qualify func_1515AF90 in generated_188440, preserving parked candidates
and all frozen banks. Keep the90% goal active.
