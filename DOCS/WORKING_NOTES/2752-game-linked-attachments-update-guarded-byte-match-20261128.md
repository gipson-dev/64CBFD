# Linked attachments update guarded byte match - 2026-11-28

`func_150F6178` in `conker/src/game/generated_1228D0.c` replaces a zero-return
placeholder with its recovered semantic callback. VA `0x150F6178..0x150F631C`,
ROM `0x123628..0x1237CC`: **105 words /420 bytes**, frame **104 /0x68**, with
no retail alignment words. The source emits **102 words /408 bytes** using
the unchanged retail profile. **61 mapped, bound words** agree directly;
**42 expected-word guard rows**, including **three insertions and no omissions**,
recover the retail layout. All five relocation positions remain unchanged.
No frame word is guarded. This is a guarded match, not raw byte-exact C.

Actual production recount: **4,731 /5,528 (85.58%) total**, **4,058 /4,855
(83.58%) Game**, Init **492/492**, Debugger **181/181**, zero address drift,
**797 different**. One new match; conversion rows and denominators are unchanged.
**245 more** reach 90% at **4,976 /5,528**. Tools `79ad7ff18f9e32adda3e6c30699f96c172e81f48` was committed before
source installation. Previous consumer: `a3dee971586b58ffed33105225fd98863df30c30`.

## Recovered behavior and interface

The callback occupies index **84** in the 98-entry `D_8008A4E8` table. Its
pointer is at VA `0x8008A638`, ROM `0x22F0F8`. A full aligned ROM-word census
finds this entry and no direct J/JAL; that does not prove absence of other
indirect callers. The retained original **45-word** `func_15149264` supplies
one `struct260 *`. The SDK table and current callback therefore use
`void (struct260 *)`; historical source spelling is unproven. The parent ignores
the return: after JALR at `0x151492B0`, it reloads A0 at `0x151492B8`, then
overwrites V0 with the signed lifetime load at `0x151492BC`.

The enclosing `LinkedRecord1228D0` view is 56 bytes: the existing 36-byte
SDK header, four retained bytes and a 16-byte attachment payload at +0x28.
Native fixtures allocate a real enclosing object and pass its first member.
The actual allocating producer is not qualified here; this view does not
establish the original complete allocation size. The payload holds an owner
pointer, owner epoch byte and two linked pointers at +0x28/+0x2C/+0x30/+0x34.

An inactive owner or epoch mismatch sets the record's signed lifetime to -1.
When the owner's matrix pointer exists and its gate bit is clear, the callback
passes two vector lists, that matrix and count 2 to `func_15145EA4`. The first
linked child receives its flag and two vector copies; the second child's
renderer is shown and receives three truncated signed-halfword coordinates.
The disabled path clears the first flag and hides the second renderer. A final
live reload of the first pointer controls stores of 4.0f/8.0f at +0x158/+0x15C.
Their gameplay meaning remains unknown: source fields use offset labels.
Reload and store order is retained because public aliases can observe it.

The actual `func_15145EA4` is existing C, **117 words /160-byte frame** in
`game_16EE20.c`. Its complete object remains byte-identical. Qualification
models its interface and arbitrary bounded outputs; it does not execute that
provider's actual native or guest implementation and grants it no new credit.

## Compiler and normalization evidence

Useful copy-pointer views declared before the vectors recover the frame without
unused padding locals, volatile, fixed-register bindings or compiler flag changes.
The owned, fingerprint-locked compiler observer measures frontend M76 to optimizer
M80: locals 80 + saved registers 8 + outgoing area 16 = frame 104. Normal and
traced objects, bindings and pools agree; both effective trace controls fire and
all owned compiler processes exit successfully. A final field-name refinement
changes no raw function, pool or binding; native and actual Make checks were rerun.

One unexposed four-byte pointer spill is at raw SP+0x18 versus retail SP+0x1C.
The closed relation swaps these two private words, including their complete
memory/access observations. The 104-byte frame and original unreachable repeated
matrix load at word index 14 (`0x150F61B0`) are retained. Raw literal scratch-GPR,
fault-EPC and FP-trap-state equality is not claimed. Normalized code is literally
retail, including its unreachable instruction. No commutative FP rewrite is used.

## Fresh qualification and production acceptance

- Native SDK32: **392 cases at each O0/O2/O3**, separately compiled translation
  units, LTO type checks, strict aliasing and trapping UBSan. Every case compares
  all **6,656 canonical public bytes**, without hashing. Fresh original-guest
  vectors contain 30,065 sparse edits. All four provider argument words and both
  two-entry vector lists are checked. Ten effective behavior controls fail;
  two additional controls fail specifically through LTO type mismatch for a
  floating callback argument or floating provider count. Valid whole-child aliases
  are native-tested; nonfinite conversion, partial aliases and incoming-home
  mutations are guest-only. Native float-to-integer inputs stay in range.
- Guest: **448 cases across three streams /1,344 executions** compare original
  105 words, normalized 105 words and raw 102 words. All 104 reachable original
  and 101 reachable raw words execute. **189 access-fault triples** preserve
  normalized literal complete states and raw canonical memory/access/FP/ABI
  observations. Nine sparse executions check short-circuit and gate behavior.
- Closed decoded-opcode proof: **52 structural paths across two stack phases**,
  arbitrary symbolic public reads, equal ordered loads/stores/calls and identical
  ordered FP operators/operands, including TRUNC.W.S. Complete terminal FPRs,
  FCSR, HI/LO and preserved ABI GPRs agree. Equal histories support public aliases;
  private frame and provider-output extents retain their ABI scope. Four effective
  controls reject wrong visibility, constant, spill load and missing private-word
  mapping. Proof SHA256
  `5d8302e4f2b2f245a65d88308341d26c17e4beea4f587833f3045fd31751b713`.
- Complete caller: original/current parent and 98-entry table are pinned and
  literally equal. **384 fixtures /3,456 connected executions** visit all 45
  parent words across three streams and three return-value poisons. Signed
  lifetime wrapping, live reloads, destructor/free routes and ignored return
  pass; a missing-JALR control fails. Normalized full parent states agree; raw
  public, FP and preserved ABI states agree. Cleanup providers remain opaque.
- Both complete owner padders, the actual three-command Make recipe and an
  independent original-target assembly whole-owner reference agree. All **23
  neighboring raw/padded functions and pools** stay fixed. **16 actual GNU links**
  vary four independent binding groups and signed HI16/LO16 seams. Four controls
  reject stale expected words or unexpected guard relocations. Old CSV bytes are
  unchanged; exactly 42 rows append.
- Actual production ELF equals the independently assembled reference and private
  prediction literally: **366 changed bytes**, **311 target code bytes**, **zero
  exclusions**. Other differences are qualified symbol/string metadata, including
  the fixed-address target's size 12 to 420. All other named definitions, addresses,
  extents and string-name multiplicities remain fixed. **720 protected data owners
  /189,088 bytes** remain exact. Owner SHA256
  `17d3750dca7439f8149117fff96d13e310ce1f0ff93eb6a007660d0742315797`.
  ELF SHA256
  `96b9c51e291d3b82ef766c19d70c2190871a029a1a239e38bae5a301034a7f2d`.
- Five packaged tests pass against the primary and independently closed twin
  before and after installation: **20 fresh tests**. The twin seals **2,549
  dependencies and 14 task files**. Selected-root imports, opened tool data and
  semantic reports agree. Shared `make tools-check` passes. Unchanged neighbor
  evidence is reused through exact object/pool/image identity, not called fresh.

The owner retains ten existing CFE Warning 712 diagnostics in neighboring
wrappers; the new callback adds none. Existing Make recipe warnings remain.
One bounded Claude Pro advisory completed through verified claude.ai/firstParty
subscription auth, safe mode and tools=[]/mcp_servers=[], with no tool use.
All suggestions were rejected: separate state assignments already emitted
identically; swapping child blocks and caching the first pointer produced actual
compiled alias counterexamples changing 14 and 15 public bytes respectively.
Codex remained the sole writer. No subagents or push.

## Documentation, graph and continuation

Only two aggregate README matching rows change. Five concise indexes link here.
The scoped Graphify refresh covers this C owner and thirteen Python task modules,
retaining all **80,995** prior IDs and qualification metadata; this is not full
corpus extraction. Hook termination, graph publication and immutable accepted-bank
receipts live under `conker/build/game-linked-attachments-update-150f6178-private/`.

Read-only host applicability samples
`64CBFDOGL/recomp_scene/intro_effect_dispatch_out/func_150F6178.c`, which contains
unused initialized locals and a null statement. Active build selection remains
unverified. No host edits, builds or launches; Release stays frozen. The real
dirty `64CBFD Tools` sibling is preserved.

The 90% goal remains active. Next qualify `func_150F5A54`, a 109-word leaf in
the same owner, from the sealed N98 bank. Table `D_800841C0[21]` supplies it;
the original `func_15030468` window passes two pointers and consumes its return.
Its dispatcher and formal SDK argument types still need execution qualification.
`next-read-only-target.json` pins its source, complete original bodies and baseline.
Keep `func_1514EECC` parked and preserve the `func_150AE280`/`func_150A6760`
mixed-boundary handoffs. The next candidate still needs its own complete gates.
