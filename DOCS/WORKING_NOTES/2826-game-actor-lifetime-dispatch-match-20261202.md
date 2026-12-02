# 2826 - Actor lifetime dispatcher C match

Accepted 2026-12-02. `func_151321D0` in `generated_15F680.c` replaces its
zero-return placeholder with the complete callback, lifetime and removal
dispatcher. The **119-word /476-byte body and slot**, **40-byte frame**, saved
registers and private expiry-byte home atSP+0x23 match retail. **75 words emit
directly from C**;44 expected-word/binding guards normalize a proved expiry
register lifetime and independent copy schedule. No insertions, omissions,
alignment tail, header changes or compiler-profile changes.

Production: **4,801/5,525 (86.90%) total**, Game **4,128/4,852 (85.08%)**.
Init remains492/492, Debugger181/181; zero drift,724 still different.
**172 more matches to4,973/5,525 for90%.** Conversion rows and converted-byte
coverage are unchanged. The wider90% goal remains active.

## Interface and behavior

VA `151321D0..151323AC`, prepared `15F680..15F85C`; original body SHA-256
`bcb952fc5fd88b06ca3b3d6bb1da84eff6e5b4c0f1ab2610dd3243721ce735ba`.
The interface is `void func_151321D0(u8 *actor)`. The original function name is
preserved, with named expiry/product locals and a role comment. The first three
callback tables return a word tested for zero; the removal table has a separate
void-returning function-pointer type. Unidentified actor fields retain the
existing byte-pointer convention.

Clear flag0x200000 at+0x60. Flag0x10 together with byte+0x148 mask0x18 selects
the callback indexed by+0x77 in D_80089988. Otherwise nonzero byte+0x71 selects
D_800898B0. A zero result marks expiry. If still active, nonzero byte+0x72
selects D_80089914, again expiring on zero.

Flag0x80 subtracts the live tick word D_800BE9E4 from the signed halfword at+0x64
and expires on a negative truncated result. Unsigned32 subtraction preserves
defined modulo arithmetic for every tick bit pattern before the SDK32 signed16
conversion. Flag0x2000 permits a scaled-byte limit: when the signed timer is
below halfword+0x82, multiply it by signed halfword+0x84, and replace byte+0x70
if that signed product is smaller. The signed16 product fits signed32.

Unless flag0x80000 bypasses it, a still-active actor must pass the existing
position predicate func_1514672C(actor+0x38). Expired actors run the optional
D_8008997C callback selected by byte+0x76, then func_1516972C. Provider mutations
can change fields, ticks and callback slots between calls; original reloads and
their order remain. No caller, helper, shared declaration or data-owner edits.

## Actual indirect caller and provider boundaries

The complete prepared-image census finds no direct JAL and two aligned pointer
entries: ROM23047C/230E08, RAM8008B9BC/8008C348. Both are field0 of52-byte
descriptors at D_8008B4A8, columns **25 and72**. The original74-word
func_151670C0 walks101 columns in both rows and reaches both entries.
Its actual window15167164..15167188 loads the callback, passes savedS0 inA0,
stores the previous node-next pointer in the JALR delay slot, ignoresV0 and
reloads the continuation slot. The complete caller already matches production.
The second column was initially miscalculated as74; the exact address/stride
assertion rejected that value before the successful ABI audit.

The position predicate's complete30 words and the removal helper's28 words
also already match production. Their original ROM windows, current bodies and
ABI roles are pinned. The descriptor data owner is compared completely with
the ROM. Callback-table extents are25/26/3/1 entries at898B0/89914/8997C/89988;
actual null entries are not declared universally callable. Native fixtures use
finite typed arrays containing valid callable providers. Guest-only enlarged
callable backing checks every byte selector without asserting that arbitrary
indices are valid in the real game's finite tables.

## Source, proof and execution qualification

- The owner reproduces production through **five actual stages**: asm-processor
  preprocessing, stockO2/g3/mips2/o32 IDO, asm-processor postprocessing, generated
  padding and GNUAS. All31 raw functions,30 neighbors, literal pools and four
  GLOBAL_ASM references remain. Existing unrelated pointer/integer warnings
  are unchanged; no adjacent source repairs were made.
- The first successful source has119 words/frame40 but69 direct words and an
  expiry-byte home atSP+0x27. Declaring the product scalar before the expiry byte
  recoversSP+0x23 and75 direct words. Logical-not, compound subtraction, nested
  gate, register hint and predicate-prototype probes do not recover the remaining
  lifetime. A signed-subtraction diagnostic is not selected. The selected source
  retains defined unsigned subtraction and the proper void removal callback type.
- A complete symbolic comparison enumerates **448 paths at each of four
  alias-preserving relocation placements**, reaching all119 instructions in both
  streams. Every ordered public read is independently symbolic, overapproximating
  aliases and arbitrary provider mutations. Callback results are arbitrary words;
  all volatile registers and four outgoing homes may be clobbered. Ordered public
  reads/writes, calls/arguments, branch predicates, all private stack bytes and
  callee-saved GPRs/FPRs/SP/entryRA agree. Caller-clobbered register identities,
  private-stack introspection, MMIO and asynchronous observers are outside this
  ordinary-ABI proof. Eight deliberately wrong mask/index/branch/home/copy/store/
  helper/read-order variants are rejected.
- 44 rows derive from the independently assembled original words and relocation
  bindings. No word is inserted or omitted. Both complete padders equal an
  independent original-ASM function substitution byte for byte; all30 raw/padded
  neighbors and pools are unchanged. Both padders reject a stale expected word.
- **4,586 guest cases /18,344 executions** compare original, rawC and both padded
  streams with an independent state model. All119 instructions are reached in
  every stream. Coverage includes every byte selector, all gate bytes, flag bits,
  signed-halfword/product boundaries, complete tick bit patterns, zero/nonzero
  callback results, eight provider mutation modes and two stack phases.
- **80 connected cases /320 executions** execute the original position predicate
  for bounded coordinates, boundary values and quiet exceptional coordinates.
  **32 original caller-window executions** cover both descriptors, continuation
  depths1/5 and effectful callbacks. **212 fault-prefix executions** check emitted
  accesses. Other providers remain opaque; this does not establish whole-game,
  hardware FCSR, portableC fault or complete caller-loop runtime acceptance.
- **2,458 actual typed SDK32 C cases /7,374 executions** pass atO0/O2/O3 with
  UBSan, strict aliasing and no inlining. Static assertions bind actor offsets,
  widths, signature and finite table extents; real mapped C callback functions
  supply valid function pointers. All512 actor bytes,55 function pointers, ticks,
  markers, call arguments/counts and hashes are checked. Seven defective C variants
  fail through ordinary checked differences, without relying on a UB trap.
- The first caller-window fixture counted the target entry as a provider call;
  separating the provider count fixes its synthetic mutation numbering. The seed
  is carried in a checked marker word for native effects. These fixture changes
  precede frozen qualification; candidate C is unchanged.
- Five fresh actualMake stages predict every compact byte, including38 source
  timestamps. **16 actual GNU links** at four placements cross HI/LO carries while
  preserving the callback-table family deltas; all119 words and12 relocation sites
  (10HI/LO,2JAL) agree.
- Independent original-ASM and actualC complete links equal production:
  **346 changed bytes =344 code +2 symbol-size bytes**, no symbol-order changes,
  ELF growth or comparison exclusions. Every other loaded byte, definition and
  address, and720 protected data owners /189,088 bytes, remain unchanged.

Both tools roots pass four fresh pre-install tests with eight equal reports,
then four fresh installed tests against live C/object/ELF. Imported code and
data are closed by frozen fingerprints; shared tools-check passes. The second
root is an isolated pinned tools twin; the actual dirty sibling is preserved.
The manifest's Windows CRLF serialization was normalized to the LF bytes already
in its Git blob, with parsed JSON equality recorded. Pre-install receipts remain
evidence for identical parsed data; installed replays bind the canonical bytes.
Unchanged historical suites are fingerprinted reuse, not fresh tests.

Source: `8b4ad1576398469a3e95ff0fd021930793181372e33130888e8dcd06e4c8fca1`.
Raw owner: `cd71e82f3edaaeafd88e908ed0fafd7da8dc2c41626295c88c1c854a3cf64bcd`.
Padded owner: `0ea0311d4342e8ea436e25b532558277f6b31a92c8079bda4dc1751702c07651`.
Production ELF: `e3f4e582d14474c63b15caef3f445eefa23fe1fa1f6d38f6dde9647d9ac2252a`.
Tools commit: `bf8b04c49c8525488d2487a5fa91e7c64b2b41b9`.

Evidence: `conker/build/game-actor-lifetime-dispatch-151321d0-n176-private/`.
Baseline5,717 inputs /5,302 copies;49 independent qualified artifacts and14 public
task files. Graphify retains existing IDs with scoped AST reconciliation for27
C definitions and explicit classification of four unchanged GLOBAL_ASM references;
those assembly references receive no C matching credit. No full-corpus extraction
claim. Root README changes only its two aggregate rows.

No host edits/builds/launches; archived host applicability is recorded and Release
remains frozen. Claude calls0: local compiler evidence, symbolic proof and
independent execution checks resolved this routine without advisory review.
Continue the remaining unmatched Game inventory; preserve all parked candidates,
frozen evidence and both N175 banks. The90% goal stays active.
