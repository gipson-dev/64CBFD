# Attachment particle-ring updater matched - 2026-12-10

`func_1519D240` replaces its zero-return placeholder with the complete ring
update. Its **133 words, eight-byte frame, savedS0 lifetime, loop shape and
branch-delay behavior** match retail.125 words emit directly; eight checked
guards allocate a closed position copy and commute one equality comparison.
There are no inserted or omitted words, algorithm substitutions, inline assembly,
volatile declarations or dummy operations.

Actual production: **4,938 / 5,527 (89.34%)** total and **4,265 / 4,854 (87.87%)**
Game, zero address drift,589 different converted functions. Init492/492 and
Debugger181/181 remain exact. **37** more functions reach the current90%
threshold4,975. Only the updater earns new credit; all conversion rows remain fixed.

## Source and contract

Owner `conker/src/game/generated_1CA420.c`; original `conker/asm/1CA420.s`.
VA `0x1519D240..0x1519D454`, ROM `0x1CA6F0..0x1CA904`,133 words.
The original slot SHA-256 is
`f286cc57f178646d09844f9ac73b6d605a3ca362b549357e2b2c4896738d8c24`.
Selected source `candidate-v9.c` has SHA-256
`6ae26f04a743ee1ebd1a3b0d9aae215d807ba6264bc6894b12504677e4e22cc5`.

The actual API is `s32 func_1519D240(u8 *effect)`. Its only literal function
pointer word in the complete original ROM is `D_8008A200[3]`, atVA0x8008A20C /
ROM0x22ECCC. There are no literal JAL sites; computed callers are not excluded.
The actual100-word dispatcher `func_15147740` invokes it with the effect pointer
and treats return0 as expiration. The existing constructor selects this registry
entry through its real factory call. Confirmed presets0/3/4 allocate11/15/15 entries.

The updater reads the96-byte payload through effect+0x98 and36-byte particle
storage through effect+0x94. Capacity is unsigned byte+0x25; count/front/tail are
signed bytes+0x2C/+0x2D/+0x2E. Fewer than two entries with payload flag0x1 returns0.
Otherwise it walks backward from tail toward the live front, resets each entry's
byte at0x20, damps X/Z velocity, adds Y acceleration, integrates position, updates
signed16 delay/remaining counters with explicit32-bit wrap, and advances scale.
A negative remaining counter clears payload flag0x2 and retires the prefix.
The controller receives its front position while count is positive, or three
zeros otherwise; that path returns1.

## Array and allocation boundary

The actual factory's `EffectCore15147A80.position` is **f32[3]**, at byte0x54.
The C source accesses those scalar array elements with their real types. It
does not cast that known array to an incompatible vector aggregate. The new
particle position contains the existing compatible three-float point wrapper;
its velocity remains a real three-element float array. SDK checks compile the
actual115-word factory C body and reject replacing its position array by that
point aggregate. Shared headers and all existing provider bodies are unchanged.

Source ordering recovers the original count/payload/entry registers and the
separate indexed velocity address, naturally retaining the saved-register
frame. The final eight differences are explicit and bounded:

- Word96 swaps equality operands only, preserving the likely branch target
  and its load delay slot.
- Word116 changes the temporary copy address fromV0 toT8; words117/118,
  119/120 and121/123 transfer the same three32-bit values from the same source
  offsets0/4/8 to destination offsets0x54/0x58/0x5C, using retail integer
  registers instead of compiler float registers. Access widths, addresses,
  order and bits are unchanged, including the final store in a branch delay.
  V0 is overwritten by return1; the other changed registers are caller-saved.

The raw C comparison therefore uses complete memory/access traces, return and
preserved-register projection. Original and padded code also compare full
register states. COP1-available execution is the guest model; COP1-unusable
exceptions and full hardware FCSR behavior are not modeled. Native copy-only
tests independently check both the exact bits and unchanged actual MXCSR.
This is a specific representation-copy qualification, not a general claim
that arbitrary floating operations commute or preserve hardware state.

All eight guard preimages are checked. Both padders reject corruption of each
one:16 effective rejects. Every previous ledger byte is preserved, including
the owner's36 existing rows; the constructor's zero-guard direct match and
the existing callback's12-row qualification remain intact.

## Validation

-23 raw owner functions qualified; all22 other raw and padded functions fixed.
  Both padding routes equal an independent original-assembly substitution;
  complete owner SHA-256 is
  `c53f7e5dc1ba9036f501ac7db2dd22825438fdef66f99f3b84edafaf4bce83d4`.
  Reginfo, options and pools remain fixed. The added undefinedD_800BE9A4 object
  is correctly recorded as a four-byte STT_OBJECT. Sixteen GNU links across
  four rebases exercise both global bindings and HI16/LO16 carry seams.
-25 SDK layout pins and24 effective layout/ABI rejects pass on actual IDO and
  native32 compilers, including the actual s32(u8*) registry assignment and
  the actual factory definition. No compiler profile change is used.
- Guest updater:5,613 cases/16,839 executions, all132 statically reachable words
  visited. Word0x1519D278 is an original unreachable duplicate load and remains
  in the133-word slot. All256 controller count bytes and payload flags are
  observed in actual first memory reads, independently measured across all5,613
  executions (5,321 read the payload flag).4,110 copied word patterns include signed zero, subnormal values,
  infinities and quiet/signaling NaNs.79 original/padded access-cut pairs pass.
  One time-global/particle alias is a guest-only access-order case.
- Actual dispatcher:884 cases/2,652 executions,200 new-callback invocations
  and666 destructor observations. All99 reachable dispatcher words are visited.
  Its original100th word,0x15147870, is another unreachable instruction after
  an unconditional branch; static control-flow checks account for it. Both
  original slots remain literal and complete. Other callbacks/destruction are
  typed observers, rather than claims of their execution or new recovery.
- Native:6,129 cases per O0/O2/O3 profile, including872 actual C dispatcher
  cases and4,490 copy-only MXCSR checks per profile. Five translation units
  execute the actual updater, factory, SDK byte-copy and dispatcher bodies;
  allocation/bzero/other callbacks/destruction are typed boundaries. The
  updater is behind an argument observer in the registry fixture. Untagged
  allocated storage, compatible field types, strict aliasing, LTO type checking
  and trap UBSan pass.13 ordinary defined-C controls fail by explicit result
  checks; no signal, timeout or invalid-access control is credited. Identical
  O2 support objects are reused for those controls. Guest alias and stack-phase
  variations are excluded from the native claim.
- Actual isolated Make compiles one owner. Normal production Make rebuilds
  all704 planned IDO outputs, with no ignored prerequisites and all previous
  profiles fixed. All1,455 objects are freshly audited; every other1,454 whole
  object remains unchanged. Ready Make adds zero compiler invocations.
- Actual Make, independent1,454-input original-substitution link and complete
  image prediction agree:399 changed bytes =397 code +2 symbol-size bytes,
  no growth, no symbol permutations and zero exclusions. All5,947 other named
  functions and189,088 protected bytes across720 owners are fixed. The complete
  linker map and all four progress CSVs are unchanged. Four deliberate whole-
  image corruptions are rejected by the predictor.
- Both tools namespaces pass six fresh focused tests before and after
  installation. Shared checks pass in both;10,301 previous helper/fixture files
  are freshly fingerprinted. Prior broader suites are explicitly reused.
  The actual sibling's358 dirty hash/status states remain intact.

Production ELF SHA-256:
`02adce929e58c63c056fbd745e2b49ca1b6a59157d752991bba620130da9d3a5`.

## Evidence and replay

Private evidence:
`conker/build/game-next-function-1519d240-n329-private/`.
The selected public task seal is **task-seal-v39.json**. The initial package26
replay put SDK checks after their dependent guest checks; its failed replay28
is superseded by fresh replay40. C sources, compiler inputs and qualified
private receipts did not change. Earlier guest14's fixture overlapped payload
with the oracle stack; guest15 fixes the fixture. Caller16's100-word coverage
expectation is superseded by caller19's99 reachable plus one retained unreachable
word. Objects10 stopped at an incorrect zero-size symbol expectation;11 records
the measured four-byte float object. None of these failed variants earns credit.

Pre-install qualification bank SHA-256: `538fd6160ca1a7c989f00193cbb9d1781e0e80b89be5dc5ecc8c64ee7cf8d604`.
The frozen baseline and compiler-context-v25 remain pinned. Both namespaces use
the existing parsers/oracles; the real dirty sibling is preserved by an owned
overlay retaining its independently verified identical bytes.

```sh
python3 -B -m unittest tools.tests.test_game_attachment_ring_update_1519d240_match -v
```

Use a fresh owned replay child via `CBFD_ATTACHMENT_RING_UPDATE_1519D240_OUT`.
The harness recompiles the full owner and reruns padding, rebases, controls,
SDK, guest, caller and native roles in dependency order. Full private Make/link
receipts are fingerprinted and explicitly reused by its image predictor.

## Continue

- [x] Recover and qualify the133-word updater and actual registry/return contract.
- [x] Preserve the factory array type and qualify all eight allocation guards.
- [x] Complete both owner/image routes, semantic controls, production and both namespaces.
- [ ] Recover `func_1519D454`, the adjacent producer in the same family.

N324 remains deferred and uncredited; the bounded final27 inventory/layout audit
stays closed. This retail change has no local host source checkout to update:
the current64CBFDOGL directory has only.codex and recomp_scene. Release, saves,
ROM and original assembly are untouched. Graphify retains all prior IDs and
qualifications during a scoped AST reconciliation after its ordinary updater
refuses a corpus shrink. Tools are committed before the consumer checkpoint.
