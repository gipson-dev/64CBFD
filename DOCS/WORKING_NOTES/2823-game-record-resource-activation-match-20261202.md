# 2823 - Record resource activation guarded C match

Accepted 2026-12-02. `func_15113C88` in `generated_13D350.c` replaces its
zero-return placeholder with the complete semantic resource-activation loop.
All **115 words / 460 bytes** match retail, retaining the **72-byte frame**.
Raw C emits116 words; **97 align directly**. Nineteen expected-word guards
replace18 words and omit one unreachable Boolean clear. No instructions are
inserted. The original unreachable duplicate resource load is retained.

Production: **4,798/5,525 (86.84%) total**, Game **4,125/4,852 (85.02%)**.
Init remains492/492, Debugger181/181; zero drift,727 still different.
**175 more matches are needed for4,973/5,525 and90%.** Conversion rows and
converted-byte coverage are unchanged. The wider90% goal remains active.

## Interface and recovered behavior

VA `15113C88..15113E54`, prepared `141138..141304`; original SHA-256
`59d6fa83cb6bd3daf6c27230b2167e509c0041ec015bb2845f7a9bbda809e562`.
The interface is `void func_15113C88(void)`. The comment describes the recovered
role while preserving the original function name and SDK `struct102` type.

The outer loop advances through160-byte records using live signed count
`D_800DBEF0`, reloading table pointer `D_800DBEF4` for each record. It captures
that record across helper calls. For each live player below `D_80082FA0`,
`func_150859AC((s16)player,0)` can block activation when the corresponding byte
at record+0x8B+player is zero. Record+0x70 bit3, +0x4C, +0x4F bit4 and the
player result gate activation. When session bytes `D_800C3658==0` and
`D_800C35EA==1`, `func_15022B08(index,0)` must also succeed. Finally,
**record+0x4F bit0 must be set**, reloaded after that callback.

An enabled record with a null+0x94 resource receives the return value of
`func_1510D970(1,record,0,1,0)`, including a null return. A disabled record
with a resource calls `func_1516972C(resource)` and then clears the captured
record's+0x94 field. Changing the global table pointer in a helper must not
redirect that store. Counts and other relevant fields remain live across calls.

The sole prepared-image JAL is467E4 / VA15019334, in the185-word original
`func_15019130`. Its JAL/nop window ignores V0 before the following global
condition. The caller-local `s32 func_15113C88(void)` declaration in
`conker/src/game_45B80.c` is repaired to `void`. All16 functions, bindings and
literal pools in that raw owner are unchanged; the **complete padded caller
object is byte-identical** before/after and to production. Raw debug/type/source
metadata is not claimed identical. This declaration repair adds no C match.
All four called helpers already match their complete original production slots.

## Qualification and limits

- Complete target compilation uses the unchanged five-stage generated-owner
  route: asm_processor pre-pass, IDO, asm_processor post-pass, generated padding
  and GNU assembly. The caller uses its unchanged three-stage normal-C route.
  Both use stockO2/g3/mips2/o32. All33 target neighbors, two GLOBAL_ASM references
  and literal pools survive. No shared header, layout or compiler profile changes.
- A compositional symbolic proof covers prefix, record setup, player iteration
  and resource decision:2/2/5/44 paths at each of four alias-preserving placements.
  Every public read is independently symbolic; helpers may mutate public storage,
  return arbitrary values and clobber volatile registers/argument homes. Ordered
  reads/writes/calls, predicates, loop boundaries, exact fifth-argument stack
  address/value and saved GPR/FPR/SP/entryRA restoration agree. No public
  nonaliasing assumption is used. Six effective corrupted-word controls fail.
- The omitted raw word78 (`move v0,zero`) is unreachable in every partition.
  Original retail word90, the duplicate resource load at15113DF0, remains in the
  output. Earlier private probes reversed the required bit0 predicate; they were
  rejected before qualification. Selected candidate06 has the correct positive bit.
- **2,876 guest cases /11,504 executions** compare original, raw C and both
  padded streams, all public bytes, ordered accesses and calls. Every256-valued
  flag/state/active-byte domain is covered, with signed live counts,16 helper
  mutation modes and three table-alias placements. Each stream visits114 reachable
  words; original/generic/generated have115 total and raw C116.
- **676 guest fault-prefix executions** qualify emitted access order, not
  portable C fault semantics. **32 original caller-window executions** and two
  effective caller controls check the interface; the complete surrounding caller
  is not executed by this window test.
- **2,876 actual typed SDK32 C cases /8,628 executions** pass atO0/O2/O3 with
  UBSan, strict aliasing and no inlining. Static assertions cover record size,
  field offsets, pointer widths and signatures. Real mapped typed records and
  resource objects check every byte of both eight-record arrays and five globals,
  plus call counts/argument hashes. Six defective C variants fail. Scope is valid
  ordinary record storage with up to four player fields; no MMIO, asynchronous
  observers, helper inspection of private stack/RA, or full hardware emulation.
- Both complete padders equal an independent original-ASM substitution. Four
  stale expected/omitted-word controls fail. Historical guards remain an unchanged
  prefix. Eight actualMake stages replay both owners; every fresh compact byte
  is predicted, including82 source-record timestamp fields, with zero exclusions.
- **16 real GNU links** cover four placements,16 relocation sites (12HI/LO plus
  fourJAL), carry boundaries, count/table-pointer+4 alias and session-byte+0x6E
  alias. All115 linked words match in original, normalized raw and both padders.
- Independent full original-ASM and reconstructed-C image links equal production:
  **331 bytes change:329 code bytes and two symbol-size bytes**, with no ELF growth,
  symbol/string permutation or comparison exclusion. The explicitly included
  rebuilt caller object is identical. All other loaded bytes/addresses/definitions
  and720 protected data owners (189,088 bytes) remain unchanged.
- Four fresh pre-install tests pass across primary and isolated tools roots,
  producing10 equal reports, followed by four fresh installed tests. Every
  imported code/data dependency is pinned with no closure extensions. Shared
  tools-check passes. Unchanged historical suites are reused by fingerprint,
  not claimed fresh. The actual dirty sibling tools checkout remains untouched.

Source SHA-256: `aa51e09a2b2330019ae85b0b93259237faa3c31069724af1f2bbb149edf43e24`.
Caller source: `69ce69828c5e3e9e12b77ad74ba68803ca8af3bf4e1f96859f5eb4649b2c1cc9`.
Raw target owner: `28ceb3bed6a819c94c470ad0e335370cee0bf8b60ab6cfd69f7885f6d664259a`.
Padded target owner: `9b4dedb89dae3368a33faa82d6e922dfadde98bd33e6134fc0d914d074616f13`.
Unchanged caller object: `6f93d458b6a4991ee00a8d815534c58451aad5b9864fff79c9ceaf0c9533fafc`.
Production ELF: `4f9b583ea4b4bac6675172b15436d7edda7929854749a87c7438f709f65a3be3`.
Tools commit: `00e0d642e528a6ff1550ba3b565591e45e4bd2f1`.

Evidence: `conker/build/game-record-resource-activation-15113c88-n173-private/`.
The baseline pins5,659 inputs and5,242 copies;65 qualified artifacts and15 public
task files are independently pinned. Both source owners'48 current C definitions
retain graph identity/history through scoped AST reconciliation, including the
caller-local prototype classification; no full-corpus re-extraction is claimed.
Only the target gets one new match. Root README changes are two aggregate rows.
No host edits/builds/launches; Release stays frozen. Claude calls0. Audit the next
unmatched Game function from this committed checkpoint, preserving parked work.
