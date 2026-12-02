# 2830 - Animated quad placement C match

Accepted 2026-12-02. `func_15171D4C` in `game/generated_19F150.c` replaces
its zero-return placeholder with the complete animated quad placement routine.
The original 110-word / 440-byte body and slot match retail. Semantic C emits
109 words with the original 48-byte frame: 41 words already match after alignment,
68 relocation-aware expected-word replacements normalize registers/scheduling,
and one inserted zero word restores the MFC1 latency NOP at retail word 59.
There are no omissions or alignment-tail words. This is guarded exactness.
The stock O2/g3/mips2/o32 profile, shared headers, layouts and conversion rows
remain fixed. No assembly is embedded in the C body.

Production: **4,805/5,525 (86.97%) total**, Game **4,132/4,852 (85.16%)**.
Init 492/492 and Debugger 181/181 remain exact; zero address drift, 720 different.
**168 more matches reach 4,973/5,525 and the 90% threshold.** The goal stays active.

## Recovered semantics and ABI

VA `15171D4C..15171F04`, prepared `19F1FC..19F3B4`; original SHA-256
`955cdd0bc686b230d91552d3f81a7bfa593ac389c180180c0f4c3ef6b0268a94`.
The original symbol name is retained, with a role comment and named arguments:

```c
void func_15171D4C(f32 x, f32 y, f32 z, s16 lifetime, u16 color,
                  u8 imageIndex, f32 angle, s32 radius, s32 scale,
                  s32 flags, s32 frameStep, s32 alternate, u8 slot,
                  s32 context);
```

This matches the existing fourteen-argument void declaration and recovered
caller in `generated_197120.c`. O32 passes x/y in F12/F14, z bits in A2 and
lifetime in A3. The allocator receives sign-extended lifetime, unsigned color,
unsigned image/slot selectors and the remaining integer values. Null allocation
returns before the target reads the record or asset table.

When flags bit 1 is clear, submit the record vertices and original x/y/z/angle,
radius and scale to `func_15172B20`. Read texture width from the **post-allocation
record image selector** at +0x58. A zero helper result releases the saved record
through `func_1516972C`. The original caller physically passes the full LHU width
word, while the existing typed helper consumes its low unsigned byte; that helper
declaration is preserved. Guest checks cover the physical word; native checks
cover the typed value. These helpers are opaque contracts in this qualification.

When the bit is set, create four XZ vertices with common truncated y, x +/-
rounded float scale and z +/- rounded float scale, then narrow to signed16.
The horizontal path uses the **incoming** unsigned image selector. Texture
origins are 0x2000; far coordinates use `(dimension + 0x100) << 5` narrowed to16.
Width is read **before** writing vertex1 T-origin; height is read after the S
stores and vertex0 T copy. The two pointer-table reads remain observable at
their original public-memory write frontiers.

The earlier private form03 wrote T-origin before reading width. A header alias
exposed the change; it was corrected by explicitly capturing width first.
Form05 retains the same 109-word length and 48-byte frame. The 73-artifact
initial screen remains sealed, and the old object is an effective rejection
control in every fresh symbolic replay. Neither old form was installed/credited.

The complete prepared-image census finds four direct JALs and no aligned target
pointer literals. All 246/68/163 original caller words are checked against the
prepared ROM. The recovered 68-word `func_1516A538` also equals production;
the other two callers remain explicit production stubs. Both calls in
`func_150E4550` replace V0 before using it, `func_1516A538` has a void epilogue,
and `func_151B9964` immediately calls RNG and replaces V0. No caller repair is
required. Execution below covers four original call/delay-slot windows, not
complete caller execution.

## Qualification evidence

- Four complete symbolic execution paths across four placements cover all
  109 raw and 110 original words. Unknown public reads include the complete
  canonical record-byte overlay, so overlapping asset/table storage cannot
  conceal a different write frontier. Calls compare full physical arguments
  and record state, can replace public memory, and clobber volatile state and
  their outgoing argument homes. The ordered floating expression stream,
  operand order, private frame and saved GPR/FPR/SP/GP/RA state agree. Ten
  effective controls include the rejected pre-capture source object.
- 1,234 guest cases / 4,936 executions compare original, raw and both padded
  streams. All public bytes, physical helper words, provider observations and
  saved state agree. Coverage includes null/unmapped allocation, both branches,
  helper failure/release, signed/unsigned argument boundaries, byte selectors,
  mutating providers, two stack phases, signed narrowing, three overlapping
  header placements and arbitrary projected floating payloads.
- 256 executions through the four original call/delay-slot windows agree.
  Another 321 fired original/padded memory-fault prefixes agree in full modeled
  machine state. Original and both padded streams also agree in full normal
  machine state. Raw comparison uses the ordinary void ABI, excluding volatile
  return state and exact private read/fault scheduling.
- 1,095 valid SDK32 native cases / 3,285 executions pass O0/O2/O3 with SSE
  single precision, strict aliasing and trapping UBSan. The fourteen-argument
  function-pointer type, 16-byte Vtx and 96-byte record are compiler checked.
  All 5,232 public bytes per case, calls and provider observations are compared
  directly. Typed texture dimensions and compatible signed/unsigned halfword
  aliases are included. Seven deliberate C mutations fail checked exits19/20.
  Guest-only incompatible storage aliases and invalid float-to-int conversions
  are outside the native claim. No FCSR/enabled-trap or gameplay claim is made.
- Both complete object padders equal an independently assembled original owner
  substitution, every byte. All six raw/padded neighbors and literal pools
  remain fixed. Six controls cover stale expected words, missing NOP and wrong
  inserted instruction under both padders. The documented measured insertion
  facility is used; no fake local or frame adjustment supplies the extra word.
- Sixteen GNU links across four placements qualify seven relocation sites:
  four HI/LO and three JAL, including signed-low carries. All110 linked words
  equal the original. The actual three-stage Make route reproduces every raw
  owner byte after predicting38 source timestamp records, all seven functions
  and bindings, and the complete padded owner. There are no byte exclusions.
- Independent original-ASM and actual C full links equal production. Exactly
  335 ELF bytes change:333 target code and two symbol-size bytes. No ELF growth,
  moved address, symbol-order change or excluded bytes. All720 protected data
  owners /189,088 bytes retain SHA-256
  `0bbc00e1adfac5ffe6117f5be9c941575f87b341a77d808004603ac1cb87c670`.

Both selected tools roots pass four fresh pre-install and four fresh installed
tests, with equal canonical reports and closed imports/data inputs. The replay
pins5,799 inputs,5,385 frozen copies,56 independent qualified artifacts,
3,687 twin tools dependencies and13 independently copied task files. Four
additional caller inputs are separately frozen and rechecked against live files;
the private assembly bodies are bound to the prepared ROM. Shared tools-check
passes. The real dirty sibling's356 dependency paths and two extra states are
preserved. No historical broad suite is described as freshly run.

Source SHA-256: `75d432c02f6c817e242eaadca7b70475534dfde310532730395e19b2d269c0a2`.
Raw owner: `3b023fbf1374a7b0ecef9052cf84cc3dbcd1c295b986456743e8460bd0a109db`.
Padded owner: `6835075a424a7233a6bfc930198b46211b3765b35c8206601373c544d43ccf8a`.
ELF: `f6dafa260aa2d4cd77a873e6e4417a2f4cccbbde4052e862c8ac43cce6b68674`.
Tools commit: `276ecee50a2ba5a336bb3e68d6307fa90891e92d`.

Evidence: `conker/build/game-animated-quad-placement-15171d4c-n180-private/`.
The authorized storage cleanup also compressed507 independent transient files
from nine older accepted N168..176 builds and18 newly owned replay artifacts.
SHA-256, logical size, modification time and file identity checks pass before
and after compression. No files were deleted or moved; frozen snapshots,
current production inputs, saves and host Release were excluded. The older
build receipts are in `conker/build/_cleanup-20261202-completed-replays/`;
current replay compression receipts remain in this function's evidence folder.

Graphify uses scoped AST reconciliation with complete old-ID retention;
this is not a full-corpus extraction. Root README changes two aggregate rows.
Retail-only applicability: no host edit/build/launch, Release remains frozen.
Parked candidates, original screens and evidence banks remain preserved.
Claude calls0. Continue matching from the committed bank toward90%.
