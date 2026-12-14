# Material animation updater match - 2026-12-14

`func_1511A494` now matches all 154 words in its 616-byte slot. IDO produces
152 words directly. Two relocation-aware guards reorder independent address
additions. The production count is **4,991 / 5,527 (90.30%)**, including
Game **4,318 / 4,854 (88.96%)**, Init **492 / 492**, and Debugger **181 / 181**.
There is no address drift. Of the 536 remaining differences, 260 more matches
bring the total to the 95% threshold of 5,251. The converted count is unchanged.

## Source and callers

The zero-return placeholder in [generated_142560.c](../../conker/src/game/generated_142560.c)
became `void func_1511A494(u8 *record, s32 *materialOutput, s32 *animationOutput)`.
The original spans VA `0x1511A494..0x1511A6FC` and ROM `0x147944..0x147BAC`.
The updater scans the 24 twelve-byte rows between `D_80089324` and `D_80089444`.
It checks the category and material, caches the first two texture command indices,
advances the packed animation step and phase, then loads and queues the frame resource.
The category selects priority 3 for 6 and 0x3B, otherwise 0x3E.

All four original call sites pass a record and two writable words. The two
in-record wrappers now cast their byte offsets to the recovered pointer types.
Their compiled bodies are unchanged.

| Caller | Original words | Material and animation addresses |
| --- | ---: | --- |
| `func_1511A6FC` | 15 | Record +0x80 and +0x84 |
| `func_1511A738` | 34 | Record +0x80 and +0x84 |
| `func_1511A838` | 446 | State +0x20 and +0x24 |
| `func_1511D7BC` | 138 | UV state +4 and +8 |

The full original bodies were pinned against the ROM. The four argument and
return windows ran in 144 cases across three versions. The loader experiment
also executed the full first wrapper. The 446-word caller still has a three-word
C placeholder and receives no credit. SDK32 compiled all three existing C
callers and rejected 15 changed type or layout assertions.

## Why the first attempt was rejected

An earlier 154-word candidate placed the selected-entry store in the delay
slot of the first call. On an injected store fault at entry SP minus 16, the
original preserved the incoming return address and had no branch delay.
That candidate had already set RA to `0x1511A544` and set the delay flag.
Both derived EPCs were `0x1511A53C`. Checking EPC alone would miss the difference.

Computing a named priority at the resource load restored the original call
boundary. A separate table end pointer recovered the remaining address
allocation. The selected C keeps the 104-byte frame, the spill before the
call, and the second-index pointer in its delay slot. Both fault probes now
agree with retail. Only words 10 and 12 exchange their independent nontrapping
ADDIU operations and LO16 relocations for the table and category. The end
address at word 11 is unchanged. Fifteen GNU links across five layouts tested
the low-half carry boundaries. Six corrupt bindings and 13 instruction changes
were detected.

## Loader failure boundary

A return of `0x80000000` alone does not say whether the loader wrote its
extent. A zero compressed size falls through to the extent store. Either
allocation failure can return before that store. All frame IDs in the real
table are in range, and all periods are nonzero. Those facts do not guarantee
a successful allocation or a valid frame for arbitrary input state.

The connected guest test used the original wrapper, index scan, loader and
queue. The offset, allocation, transfer and free operations were bounded.
Row zero selected resource 7195 with ROM compressed size `0x715`. A zero-size
control was synthetic. The expanded size and allocation results were fixtures.
Of 216 cases across three programs, 72 read an unwritten extent at entry SP
minus eight. In 48 of those cases a queue slot was available and the word
affected the stored palette. Seeding that home with `0x1234` yields
`0x80001214` instead of the zero-seed result `0x7FFFFFE0`. A full queue
suppresses the store. A zero second index suppresses the read itself.

The C keeps the original stack behavior. No zero initializer or failure
fallback was added. Native tests exclude reads of an unwritten extent.
These controlled guest examples do not establish an allocation failure in
gameplay, a downstream dereference, or defined portable C behavior on that path.

## Validation and adoption

- The original, raw and padded programs agreed in 1,258 guest cases and
  326 access cuts. All rows and valid phase ticks were exercised. Words
  32, 78, 91, 104, 108, 109 and 110 were checked statically only.
- The SDK32 harness ran 570 defined inputs at O0, O2 with LTO and O3 with
  LTO. The actual C index helper was included. All 1,710 positive runs and
  18 negative controls behaved as expected with undefined-behavior traps.
- Both padders agreed on all 84 functions and bindings. All 83 neighboring
  bodies, ten existing assembly providers, 790 old owner guards, compiler
  profile and Makefile stayed fixed. No instructions were added or omitted.
- Both isolated tools runs executed nine tests with two fresh IDO builds
  apiece. The second ran against an overlay to preserve the 358 existing
  sibling changes. The shared tools checks and 11,056 file comparisons were
  fresh. Unchanged broad suites were reused.
- The five-stage private and production Make builds each compiled one owner.
  The independent original substitution link and complete image prediction
  matched the production ELF. The 482 changed bytes comprise
  442 code bytes and 40 metadata bytes, with two symbol positions
  exchanged. The other 1,454 objects, 5,947 named functions and 189,088
  protected data bytes across 720 owners were unchanged. No ranges were
  excluded. Both installed checks repeated image and input verification and
  reused the pinned semantic results.
- The sampled host scene contains a stub, with no proof that the running
  port uses that source. No host, Release or save changes were made.
  Runtime gameplay and hardware acceptance remain untested.

## Review and evidence

The baseline was consumer `ca293f70` and tools `7ea557ac`. The scheduling
review attempt failed authentication. After the user refreshed the login,
a separate read-only Claude Pro review examined loader failure and queue
visibility. Two attempts yielded one completed review with no tools or MCP
servers. The connected tests confirmed the proposed stale-home witness and
the zero-size distinction. No general allocator reachability or compiler
guarantee is inferred. The compiler scheduling fix was found locally.

The private directory `conker/build/game-next-function-1511a494-n391-private`
contains the original comparison, rejected variants, corrected fault-report
label and preserved prior report, selected source, bank and replay receipts.
The guest driver originally reused the oracle's mode field during guest
fixture setup. A dedicated allocator scenario fixed that test setup. The
caller-window runner also needed to recognize the caller return PC. Both
were corrected before collecting the results above.

| Evidence | SHA-256 |
| --- | --- |
| Original body | `35500abcd887bd180f4a831dcf839f2f8261dd0e25c7164004671bd1ce81d01b` |
| Selected source | `bee23e1b8b08c7099ec336cd2689cf4c21f77d2c75fef8b5c8da5370c3c670bf` |
| Padded object | `7bf42bae74ae2bf34f7386fe8f349a6438007eecfcf088c4f9b1812b016cca97` |
| Review packet v32 | `ae1dd079a679c60c6efc6663c39e5d667efa016a5ba755e9381f35804935f408` |
| Review response v32 | `417440c8fde54eaba460760aed0caadbe4da77f51d25fe4ae7d0efa77f39ce5c` |
| Pre-install evidence | `d9d05d01e92377c06e7a6fd95c2acd69945f3257ead12624665373f45911bfad` |
| Production ELF | `749315ad6257e67da8efe02c3352a5a911daa3e27ce41fefbfc8d66f23017484` |

The next provisional target is `func_1506DE84`. Its 154 original words match
the local assembly listing. Sign-extending the table load offset gives
`jtbl_80099D54_game` at ROM `0x23E814`. All 14 targets and the following
three floats agree between the ROM and the frozen ELF. The aligned function
pointer at ROM `0x22AFF4` is a starting point for the dispatcher audit.
This target has no new matching credit.
