# Game menu resource initializer guarded match

Date: 2026-12-05. `func_151EDF4C`,
`conker/src/game/generated_215960.c`, VA `151EDF4C..151EE184`, ROM
`21B3FC..21B634`. The complete initializer matches all **142 retail words**
with the original **112-byte frame**. Raw IDO C is142 words/frame112, with74
same-index bound words. Seventy-two checked guard rows normalize the affine
array cursor, constant/register lifetimes, private resource-ID home, symmetric
comparisons and fixed KSEG0 symbol bindings. No instruction is inserted or
omitted, no assembly array is placed in C and no compiler profile is changed.

Fresh production recount: Total **4,864 /5,525 (88.04%)**, Game **4,191 /4,852
(86.38%)**, zero drift,661 different. Init492/492 and Debugger181/181 remain
exact. Another109 accepted matches reach4,973, the90% threshold. No additional
conversion rows or helper matches are credited; the wider goal remains active.

## Recovered source and interface

The routine is `void func_151EDF4C(void)`. It reads no formal argument and its
known caller does not consume a result. Replace the false zero-return body
with the complete menu-resource initializer and a named12-byte record:
commands at0, allocation at4, texture-list output at8. The424-byte allocation
contains two32-byte headers followed by30 records.

Clear `D_80090138`, allocate `(0x1A8,1,0,0)`, then publish the result through
`D_800E0C7C` even on failure. NULL returns immediately. Success publishes the
record table at allocation+0x40. Load resource IDs1C5..1E2 with the exact six
physical words `(NULL,1,NULL,2,9,resourceId)` through the existing variadic
`func_1502B6BC` interface. Publish each allocation and its first-word command
pointer through freshly loaded table pointers. Submit the five texture-loader
words `(commands,0,1,0x3E,&record.textures)` to `func_1510CE60`, ignore its
status and reload the command pointer from the live table after the call.

For every DF-terminated command list, opcode01 relocates word1 by the resource
allocation address, reads that stored word back, applies KSEG0, and writes two
vertices' RGBA bytes to `(0,0,0,255)`. The local command-word pointer is volatile
so the retail readback and memory order survive compilation. FC becomes
`FC127E05/FFFFF3F8`; EF sets word1 to0F0A4000 and ORs bit20 into the reloaded
word0. The scan includes DF. After all30 resources, clear status bytes80..83,
the live allocation's header bytes0/20 and status byte84. The allocation pointer
is reloaded for both header writes.

The selected C uses a meaningful resource-ID loop and named render/vertex flag
values. IDO keeps a byte cursor biased by5436 (`12*0x1C5`); each affected address
subtracts the same bias. Guards remove that closed affine representation,
move the ID home from SP+50 to SP+6C, exchange saved/volatile constant roles,
and preserve the retail schedule. The selected source keeps all26 other raw
and padded function payloads and the allocatable pools/ABI metadata unchanged.

## Evidence and limits

- A compositional structural proof covers54 terminal segments and every one
  of the142 original/raw instructions. Both loop headers close inductively
  without an iteration bound, with arbitrary public memory and ABI helper
  public/own-home effects. Logical private slots and all saved registers agree.
  Ten effective controls reject allocation size, path, resource ID, cursor,
  retain argument, DF terminator, vertex alpha, combine/render mode and count
  mutations. Caller-private slot exposure and raw physical fault timing are
  outside the C/ABI correspondence claim.
- The independent reference passes74 guest cases/222 executions across retail,
  raw C and normalized code. It checks every successful thirty-resource loop
  and61-call sequence, allocation failure, alternate live tables, changed
  allocation/header outputs, all opcode routes, normal vertex storage, header
  aliases and guest command-word color aliases. Complete public bytes, ordered
  argument words,861-byte callback snapshots and saved registers agree. The
  allocator, variadic loader and texture converter remain typed opaque services;
  their complete retail bodies and resource decompression are not executed.
- Separate native SDK32 target/provider/variadic-loader/void-caller translation
  units use actual424-byte owners, thirty12-byte records and typed resource
  objects. A private Linux32 mapping puts fixture heap pointers in a range where
  KSEG0 OR is valid. O0/O2/O3/LTO each pass100 direct/volatile-call cases,400
  executions total, with strict aliasing and trapping UBSan. All62,301 public
  bytes and861-byte snapshots agree; eleven deliberate errors are detected.
  Native coverage includes vertex and byte-header aliases. Guest command-word
  color aliases retain their N64 byte-order check; native endian independence
  for those mixed scalar/byte aliases is not claimed.
- The original eleven-word selector gate `151DE8F0..151DE91C` in
  `func_151DE8F0` passes370 cases/1,110 executions. Selectors0/1/4/5/255 cover
  the initializer call and both bypass boundaries. All eleven words run, the
  parent frame/save remains correct, and the initializer receives no formal
  argument or consumed return word. This is a bounded incoming window, not the
  complete parent or its following menu-service calls.
- Literal original/normalized prefixes agree for154 first-access cuts,154
  sparse removals and66 distinct target access-instruction sites, plus six
  alignment/private/bad-list injections after loader effects. Four injections
  fault identically; live table changes rescue two routes. This does not claim
  every repeated access cut over all30 iterations or portable C behavior for
  invalid pointers/private stack aliases/hardware exception timing.
- Sixteen actual GNU links rebase all ten movable symbols through four carry
  seams. The four `D_8000000C..F` labels are fixed KSEG0 address components,
  pinned at8000000C..8000000F. Their five original bindings are normalized from
  equivalent constants and are explicitly not independent movable globals.
  Twenty-five ordinary relocations are transported; original/padded has30.
  Both complete padders equal independent original-ASM substitution. Four stale
  word/binding controls fail closed. All25 other C definitions and the one
  GLOBAL_ASM reference are unchanged. Fingerprinted previous constructor
  receipts are reused explicitly; old neighbor suites are not called fresh.
- Actual before/selected recipes execute ten stages with two compiler calls.
  Independent baseline linking reproduces the accepted ELF. Selected C and
  independent original-ASM reference links agree. All712 production objects are
  audited. The strict image prediction changes465 bytes:435 target-code bytes
  and30 metadata bytes. Only this target grows12→568 bytes. The independent
  original-ASM link supplies the closed symbol/string-table permutations:
  D_800E0C7C↔D_8009942C and D_800E0C80↔D_80095A30. All5,948 other named
  functions, addresses and189,088 protected bytes across720 owners remain fixed.
  There are zero exclusions. Predicted/actual ELF SHA256 is
  `c0ffd4ee79d71da9e76cf776f3a9b3a030090b755a64690cad0f2f1281b72f6e`.

## Adoption and continuation

The public packet is
`tools.experiments.game_menu_resource_init_151edf4c_match` and
`tools.tests.test_game_menu_resource_init_151edf4c`. Its manifest seals the
source, guard ledger, complete owner, original body, predicted ELF and frozen
inputs. It requires the licensed local ROM and baseline and only writes a new
owned task child. All task files use canonical LF and their hashes equal the
committed Git blobs.

Pre-install, installed and committed five-group suites pass in both independent
tools namespaces. The actual dirty sibling tools checkout stays untouched;
the overlay uses identical sibling files and frozen dependency fallbacks.
`make tools-check` passes. The pre-install audit preserves7,423 live inputs,
7,351 frozen copies and1,305 predecessor artifacts. The previous guard bytes
remain an unchanged prefix, followed by72 rows. Tools are committed before
the consumer. Root README changes only its two aggregate matching rows.

After observed commit-hook producers terminate, Graphify reconciles the owner
and task ASTs, preserving every old ID and all25 unchanged C qualifications.
This is a scoped AST refresh rather than full-corpus extraction. Bank the new
committed inputs and independent private evidence before the next candidate.
Keep the90% goal active and preserve parked candidates, old evidence banks and
the frozen host Release. No host changes/builds/launches or remote push occur.
