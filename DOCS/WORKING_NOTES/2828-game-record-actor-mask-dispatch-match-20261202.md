# 2828 - Record and actor pending-mask dispatcher C match

Accepted 2026-12-02. `func_15114188` in `game/generated_13D350.c` replaces its
zero-return placeholder with the complete record/actor pending-mask dispatcher.
The **112-word /448-byte body and slot** and **64-byte frame** match retail.
**33 words emit directly from C;79 expected-word guards** normalize a closed
register-allocation and scheduling transformation. This is guarded exactness,
not an unguarded compiler match. No insertion, omission, alignment tail,
compiler profile, shared header, layout or converted-function row change.

Production: **4,803/5,525 (86.93%) total**, Game **4,130/4,852 (85.12%)**.
Init remains492/492, Debugger181/181; zero drift,722 still different.
**170 more matches to4,973/5,525 for90%.** The wider90% goal remains active.

## Interface and recovered behavior

VA15114188..15114348, prepared141638..1417F8. Original body SHA-256
`153645150fe8b12e2d53485ecb2da592e4df6f872ba6fcc8f1b49102ca38270f`.
Interface: `void func_15114188(void)`. The original name remains with a role
comment and named record/actor indices. The callback is typed as
`void (*)(u8 *record,u8 *actor,u8 *liveRecordBase)`. The actual original A3
value, the callback address, is also checked in the guest/loop relation.
The earlier two-argument screened form is superseded and remains uncredited.

Read signed live record count D_800DBEF0. For each0xA0-byte record through
D_800DBEF4, consume a32-bit pending word through D_800DBF94. An initially
zero word skips the final record flag clear. Otherwise scan up to **25 actor
bits** at0x32C-byte stride through D_800CC2D0. Constant4 is a record flag,
not an actor loop bound. Clear a selected pending bit with XOR before calls.

Load the optional callback at record+0x78. Dispatch it when record byte+0x92
is nonzero or actor byte+0x127 differs from0xFF. Supply the selected record,
actor and current record base. Reload the record base after the callback;
when flag4 at byte+0x4F is set and flag8 clear, call
`func_1511473C(actor,recordIndex)`. Reload live masks/base/count as in retail,
including after opaque providers mutate them. At processed record exit,
reload its base and clear byte+0x4F bits0x8C. Callback providers remain opaque;
this recovery does not establish their bodies or full gameplay acceptance.

## Caller, owner and guard relation

The prepared-image census finds one JAL atROM46660 /VA150191B0, in
func_15019130, and no aligned address literals. Its complete185-word caller
equals retail. The target result is ignored before the next unconditional
call. A local prototype in game_45B80.c changes from s32(void) to void(void);
its actual three-stage recipe preserves every byte of the complete padded
caller object and all16 functions.

The target's five-stage Make route remains asm-processor pre, stock IDO
O2/g3/mips2/o32, asm-processor post, pad_generated_object and GNU assembly.
Both generic and generated padders equal an independent original-ASM owner
substitution. All33 neighboring functions, two GLOBAL_ASM references, literal
pools and bindings are unchanged. Stale expected-word controls reject changes.

The raw compiler already emits the complete112-word loop with its exact frame.
Guard proof compares entry, outer and inner loop cutpoints:2/5/65 finite paths,
**72 paths per placement across four placements**, covering all112 words.
An explicit logical register relation and saved caller homes close at each
transition, giving loop induction rather than a finite iteration claim.
Every public read is a fresh symbolic value, overapproximating provider and
alias mutation. Direct-helper two-word and indirect all-four-register argument
observations, private frame, saved GPR/FPR/GP/SP/RA and exit state are preserved.
Nine effective controls include the third callback word and saved-register home.

The semantic relation covers ordinary game memory and the void ABI. It excludes
MMIO, asynchronous observation, private-frame/code introspection, enabled fault
handlers and raw volatile-register/fault-PC identity. Original and padded literal
machine streams and fired fault prefixes are checked separately.

## Fresh validation and whole-image audit

- **2,096 guest cases /8,384 executions** compare original, raw C, generic and
  generated streams. Every112 words is covered in each. Whole public memory,
  access order, call arguments and private saved state agree. Cases include
  up to three records,25 active actors plus a sentinel row, all flag bytes,
  all32 mask bits, callback/provider mutations, two stack phases, lazy unmapped
  gates and guest-only overlapping record/actor/mask backing.
- **72 original caller-window executions** connect the target to its caller;
  **408 fired original/padded fault-prefix executions** agree. Raw C is
  appropriately excluded from the literal fault-prefix equivalence claim.
- **1,216 native32 cases /3,648 executions** pass O0/O2/O3 with strict aliasing
  and trapping UBSan. Every one of22,124 public bytes and every call argument
  and ordering observation is compared directly. Seven C mutations fail checked
  comparisons. Native uses separate valid typed record/callback objects;
  guest overlap does not imply portable native effective-type equivalence.
- **16 real GNU links across four placements** preserve all112 words and11
  relocation sites: ten HI/LO and one JAL, including signed-low carries.
- Actual Make predicts every compact-owner byte, including39 compiler timestamp
  records, without exclusions. Both padded outputs are identical.
- Independent original-ASM and C whole links equal production. Exactly360 bytes
  change:358 target code and two symbol-size bytes. No ELF growth, symbol-order
  change or excluded bytes. All720 protected data owners /189,088 bytes preserve
  SHA-256 `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both tools roots pass four fresh pre-install and four fresh installed tests,
with equal canonical reports. The replay closes5770 frozen inputs,48 independent
qualified artifacts,3661 pinned twin dependencies and13 independently copied
task files. Shared tools-check passes. The actual dirty sibling's356 dependency
paths and two additional states remain preserved. Historical suites are not
reported as freshly executed.

Source: `2ec65c9f7c67d07a34d366366ca9078356116ad783b5cda0499702203139231e`.
Raw owner: `74f576f61deb03f2d06f655967312a4b640433ebd07152c1d5b19d5c1504dfe9`.
Padded owner: `eb0138a35c114961c05926d406036f3b64bddad17938d649804383c0d3b843a4`.
Production ELF: `8d8f5f070c4e36e7b1a33ce7c47b797f994657639ce0332475119497a0423940`.
Tools commit: `293defec5b140f0786630189cf7b7a09cf20bd5e`.

Evidence: `conker/build/game-record-actor-mask-dispatch-15114188-n178-private/`.
Graphify uses scoped AST reconciliation of both changed source owners and task
tools with complete old-ID retention; this is not a full-corpus extraction.
Root README changes only two aggregate rows. Retail-only applicability: no
host edits, builds or launches; frozen Release and parked candidates preserved.
Claude calls0; compiler, independent execution and image evidence suffice.
