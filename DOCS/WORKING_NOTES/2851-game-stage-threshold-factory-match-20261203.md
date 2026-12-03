# 2851 - Stage threshold factory reconstruction and guarded match

Accepted2026-12-03. `func_1516295C`, owner `game_18D770`,
VA `0x1516295C..0x15162B28`, prepared image `0x18FE0C..0x18FFD8`.
The complete routine is115words /460bytes with a104-byte frame.
Baseline consumer `4215320b54997e701fc80accb47dc19654caa489`, tools
`4e80a53060b343d1b219ef274605eddd5db48c55`.

Final target-source SHA256:
`682c8d3fef07119c1b0227bb1b3def08f01fbf310a268f388877a892b49ab2df`.
Unrelated commented drafts are preserved from the frozen source. That cleanup
is separately verified through all78owner bodies/bindings, pools and identical
padded bytes; both tools environments rerun the final source's installation gates.

## Recovered source, ABI and overlapping packet

The zero-argument, zero-return placeholder becomes a complete thirteen-argument
factory returning `struct225 *`. Its arguments are an SDK `struct226 *` owner,
three unsigned bytes, a signed halfword, five signed bytes, a32-bit extra-size
word, an unsigned priority byte and a32-bit category. The original address
name remains; interpretations beyond the measured field operations are inferred.

Selector>=5 returnsnull. Six five-entry float tables initialize the payload,
including the first-pair difference, three accumulated thresholds and the
reciprocal of the threshold step. Ordered less-than comparisons choose stage0
through4, preserving equality, NaN and branch-likely behavior. The creator
`func_1516037C` receives the header, owner, extra-size+48, priority and category.
The size addition explicitly wraps as32-bit unsigned arithmetic before the
signed API view. Success copies48bytes to the result+24; failure returnsnull.

The original stack relationships are represented explicitly by a52-byte local
struct, with the SDK Header beginning at payload+44. No separate-stack-object
overlap is assumed, and no volatile qualifier or inline assembly is introduced.

| Local offset | Contents |
| --- | --- |
|0x00..0x23|Nine float words|
|0x24|Selected stage|
|0x25..0x28|Four signed tag bytes|
|0x29..0x2B|Three retained, unspecified bytes|
|0x2C..0x31|Six-byte SDK Header|

The48-byte copy includes the first four header bytes. Header byte4, passed to
the creator, lies just outside that copy. The retained bytes and Header pad
byte remain unspecified in portable C; they are not initialized to manufacture
a match. Native comparisons check all45 defined payload bytes and five defined
header bytes. Guest execution checks every copied byte, including seeded
unspecified bytes, against the literal original machine code.

The sole C caller, `func_15009990` in `game_36680`, now declares the complete
typed interface, retains the SDK record pointer and addresses its trailing
byte through a byte pointer. The misleading `struct132 *` result view is
removed. Its extra-size argument1 reserves that byte at result+0x48, immediately
after the48-byte payload. The creator requests73bytes for this call. All82
caller-owner bodies/bindings, pools and complete padded bytes remain unchanged;
the caller receives no additional matching credit. Shared headers are fixed.

## Matching and checked compiler-layout normalization

**This is guard-assisted matching, not raw-C byte identity.** The semantic C
naturally emits115words/frame104 and all original relocation bindings. Its23
remaining word differences are explained by three closed FPR allocation maps
and a cached second-threshold value. Twenty-three expected-word/binding rows
normalize those roles and restore the initialized local read at index61,
replacing a compiler NOP. There are zero insertions or omissions.

The cached value is stored to SP+0x48 at index45. No intervening slot write or
provider occurs before the restored read, whose consumers are the two original
third-threshold comparisons. Every non-NOP source operation retains its order
under the role maps; all integer operations, control flow and binding sites
are unchanged. The five normalized streams are literal retail. Raw access
traces differ by precisely that one initialized read on applicable paths;
raw fault behavior, timing and caller-saved FPR reflection are not claimed equal.
The normalized stream restores the original access and fault-prefix behavior.

Scoped source experiments, including rejected qualifier, array and lifetime
forms, remain in the private bank. A genuine owned CFE/UOPT capture of an
earlier115-word candidate completes both producers and the driver with all78
owner bodies/bindings/pools identical to a normal compile. It is historical
compiler evidence, not a capture of the final candidate. One enforced
packet-only Claude consultation supplied hypotheses; all three suggestions
were compiled independently. No advisory output substitutes for measured proof.

Both complete padders and twenty actual before/selected Make stages across
the two owners qualify. Original-ASM substitution in frozen before-C produces
the same target owner. All77 target-owner neighbors and raw/padded pools are
fixed. Both padders reject46 guarded word corruptions and46 binding corruptions;
184 unguarded word corruptions and22 unguarded binding corruptions remain visible.
All14 relocation sites are checked. Twenty-five GNU links and50 rebased guest
runs cover original addresses and four independent low16/carry groups.

## Execution and source qualification

The expanded guest corpus has3752cases across six streams:22512executions.
Five literal streams agree on complete memory, registers, FCSR model, PCs,
delays and access traces. The raw C stream agrees on public behavior, complete
memory and control flow; its access trace equals retail minus the eliminated
local read. That read executes1528times in the corpus. All13 parameter positions,
all selector bytes, all five valid indices, ordered thresholds, outcomes,
provider header/table/incoming-home mutations and four rounding modes are
covered. Two hundred five access-cut quintuples check original/normalized
fault prefixes. Each stream visits112of115 words; the unvisited comparison
duplicates/alternate stores remain literal and are not removed.

Actual SDK native32 at O0/O2/O3 passes3752cases per profile (11256executions),
with strict aliasing and trapping UBSan. Eleven source controls must fail by
comparison exit42; crashes and sanitizer traps receive no credit. Endian-aware
projections preserve signed halfword/header mutation semantics while leaving
unspecified native bytes uncredited. Incoming-home mutation is a guest-only
probe. Three separate translation units retain the actual typed C caller and
pass3752LTO cases; wrong target arity fails LTO type checking. Twenty-three
IDO/native layout pins and two effective wrong-offset controls are reused with
unchanged fingerprints. IDO only warns for negative typedef-array bounds, so
the actual negative controls use duplicate cases and require compilation failure.

An additional10080guest executions connect all42original caller words,
32original creator words and11original Init memcpy words around the six target
streams. Of those,8064run the full caller. Creator metadata, owner pointer,
48-byte payload and caller's final byte all match the independent model, with
allocation success/failure, global mutations and volatile-register clobbers.
Native LTO retains and type-checks the C caller; that native fixture does not
claim to execute the caller. The full caller execution evidence here is guest.

Floating-point models use masked SSE binary32, not R4300 exception/trap,
denormal or NaN-payload emulation. Exact normalized MIPS words supply the
instruction-identity evidence. No host gameplay or hardware acceptance is claimed.

## Production acceptance and continuation

The independent before-C/original-ASM reference, selected two-owner Make link,
literal predictor and production ELF agree:
`e117b1c247129448e03782c9fa080bb56499d5ca386a0cdfd5413f88057382ce`.
All361changed bytes are accounted for:359target code bytes and two extent
bytes (12to460). There are zero metadata permutations or exclusions. All5948
other named functions and189088protected Game data bytes across720owners are
fixed. Actual production rebuilds both owners with unchanged compiler profiles;
only the target owner object changes. All712pinned objects and remaining inputs
are audited. The CSV retains its full prefix plus23target-only rows; shared
timestamps are suppressed only after hash and complete row-isolation checks.
Conversion rows remain fixed.

Shared tools-check and primary/isolated sibling pre-install and installed
replays pass. The real dirty sibling tools checkout remains untouched.
The private packet records retained-ID scoped AST reconciliation, tools-first
local commits, immutable committed inputs, committed replays and six drift
controls as the closure gates complete. This is not a full-corpus extraction.

Actual recount: **4826/5525 (87.35%) total**, Game **4153/4852 (85.59%)**,
Init492/492, Debugger181/181, zero drift and699different. **147more** are needed
for4973/5525 and90%. The README changes only its two matching aggregate rows.
Continue with the remaining ordinary Game inventory after this committed
checkpoint closes. Preserve held candidates and every original private bank.
The90%goal stays active. No push, host edit/build/launch or Release change.
