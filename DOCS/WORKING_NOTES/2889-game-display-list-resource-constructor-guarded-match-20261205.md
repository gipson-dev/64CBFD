# Game display-list resource constructor guarded match

Date: 2026-12-05. Function `func_151ED90C`, in
`conker/src/game/generated_215960.c`, VA `151ED90C..151EDB58`, ROM
`21ADBC..21B008`. The restored constructor matches all **147 retail words**
with its original **64-byte frame**. Raw IDO C is also147 words/frame64;
103 words already agree at the same index. Forty-four expected-word guards
normalize a closed set of temporary register assignments, symmetric branch
operand order and one copied opcode byte. There are no inserted or omitted
words, new compiler options, assembly payloads in C or additional helper credit.

Fresh production recount after installation: **4,863 /5,525 (88.02%)** total,
**4,190 /4,852 (86.36%)** Game, zero address drift,662 different. Init492/492
and Debugger181/181 remain exact. Another110 accepted functions reach4,973,
the90% threshold. The wider goal remains active.

## Recovered interface and behavior

The four o32 argument words are `(s32 kind,s32 selector,s32 mode,f32 scale)`;
the result is `ResourceOwner215960 *`. The scale arrives in A3, is retained in
the caller-owned incoming home at entry SP+12, and is reloaded after calls.
The complete168-byte owner now names its source-list table, four destination
pointers, live count/active bytes at14/15, loader outputs at1C/20/24 and two
4x4 float matrices at28/68. Existing deallocator `func_151EDB58` retains its
body and relocation bindings; its fresh SDK32 field/size assertions pass.

The routine allocates the owner with `(0xA8,1,0,1)`, marks it active, then
calls the seven-argument `func_1503F62C` loader. Allocation failure returns
NULL; nonzero parse status frees the owner and returns NULL. Both embedded
matrices become identities. Their pointers are published to the reloaded
resource at3E0 and3E4, and `func_1503F5B8` receives the original mode and
scale plus zero/zero trailing arguments.

The first pass scans each source through its DF command and allocates the
complete byte length using `(bytes,1,1,1)`. It stores each allocation result
before testing NULL. Failure frees exactly the earlier entries and then the
owner; prior entry pointers remain live across free calls. The second pass
copies each8-byte command, including DF. EF clears bit16 in word0 and sets
word1 to005041C8. FC clears word0. Both passes reload the live count and source
table, and word0 is stored before word1 is read, preserving valid u32 overlap
behavior. The size counter explicitly wraps through unsigned32-bit addition.

## Qualification and measured limits

- A compositional structural proof closes all five loop headers: allocation
  pass, DF scan, partial cleanup, copy pass and command copy. It covers52
  terminal segments, every one of the147 raw/retail words and arbitrary public
  RAM/helper public effects under the o32 private-frame contract. Eight effective
  controls detect size, active flag, matrix slot, terminator, live count, mask,
  render mode and destination stride errors. The two byte extraction values
  are proved equal at the normalized copy. FP scale is transported unchanged;
  no FP arithmetic is reassociated.
- The independent reference checks1,272 finite guest cases/3,816 executions
  across original, raw C and normalized streams. Counts0..4, every allocation
  failure, parse failures, table/count changes, live cleanup pointers, ordinary
  and EF/FC/DF commands and source/destination overlaps are covered. Public
  bytes, ordered call words, complete168-byte owner snapshots and saved
  registers agree. The complete20-word retail `guMtxIdentF` slot is connected:
  all19 executable instructions run; its final alignment NOP is unreachable.
  Allocation/parse/free/update helpers remain explicitly typed opaque services.
- Separate native SDK32 target/provider/caller translation units use actual
  owner/node/pointer-table/u32-array objects. O0/O2/O3/LTO each pass1,272 direct
  and volatile-call cases,5,088 executions total, under strict aliasing and
  trapping UBSan. All4,480 public bytes and call snapshots agree. Scale payloads
  include signed zero, finite extremes, infinities and NaNs without arithmetic.
  Nine effective native controls fail as expected. An initially weak mask
  control exposed missing fixture bits; the vectors were strengthened before
  acceptance, with the failed attempt retained privately.
- The actual18-word incoming window `151EB5A0..151EB5E8` of `func_151EB06C`
  executes both original calls `(A4,17,0,1.0f)` and `(A2,8,0,1.0f)`, publishes
  both results to D_80090058/5C and respects the preexisting resource gate.
  All18 words run in182 cases/546 executions. This is a bounded window, not
  execution of the full561-word parent. Destructive source aliases have their
  separate one-constructor tests; the parent uses independent private buffers.
- Literal original/normalized comparisons pass426 access-cut pairs,230 sparse
  pairs and21 alignment/private/owner-alias pairs. Fifteen injected alias cases
  reach identical literal faults. These establish emitted instruction prefixes,
  not portable C behavior for invalid objects, private-stack exposure, hardware
  exception timing or gameplay acceptance.
- All five external function symbols and nine R_MIPS_26 bindings pass16 actual
  GNU links through four independent layouts. The target has no HI/LO data
  relocations. Both full padders equal independent original-assembly substitution.
  Four stale word/binding controls fail closed. All26 raw/padded neighbors and
  allocatable pools/ABI metadata remain fixed. Twenty-five C definitions and
  the one GLOBAL_ASM reference are unchanged; fingerprinted earlier receipts
  are reused explicitly rather than reported as fresh old-neighbor tests.
- Actual before/selected recipes execute all ten stages, including GLOBAL_ASM
  preprocessing/postprocessing. Independent baseline linking reproduces the
  accepted ELF, while selected C and original-ASM reference links agree. All712
  production objects are audited. The strict independent image prediction
  changes449 bytes:447 target code bytes and two target-size metadata bytes.
  Only `func_151ED90C` grows from12 to588 bytes;5,948 other named functions,
  all189,088 protected bytes in720 owners, addresses and conversion rows stay
  fixed. There are zero exclusions and no symbol/string-table permutations.
  Predicted/actual ELF SHA256 is
  `0a9c0b5dd258cf77f77c11edda25c178935ab23d5b7974cb39f5a3e1a061061a`.

## Replay, adoption and continuation

The focused public packet is
`tools.experiments.game_display_list_resource_151ed90c_match` and
`tools.tests.test_game_display_list_resource_151ed90c`. Its manifest seals the
original body, selected source, owner, guard ledger, baseline inputs and tools.
It requires the licensed local retail input and frozen baseline; output must
be a new owned child. Source/context and all task files use canonical LF.

Pre-install, installed and committed five-group suites run in both the embedded
tools namespace and an independent overlay of identical real-sibling files plus
frozen dependency fallbacks. The actual dirty `64CBFD Tools` checkout remains
untouched. `make tools-check` passes. The pre-install audit preserves7,411 live
inputs/7,339 frozen copies and1,561 predecessor artifacts. Existing guard bytes
are an unchanged prefix, with44 new rows. Tools are committed before the consumer.
The root README changes only its two aggregate matching rows; function detail
stays here.

Graphify reconciles the owner and task ASTs after observed commit-hook producers
terminate, retains every prior node ID and all25 unchanged C annotations, and
records exactly one accepted match. It is a scoped AST reconciliation rather
than a full-corpus extraction. No host source/build/launch or remote push is
part of this work. Frozen host Release, parked candidates and all predecessor
evidence banks remain protected. Continue with the next independently qualified
unmatched Game function after sealing this checkpoint.
