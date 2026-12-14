# Actor water and script flags match - 2026-12-14

`func_15103430` replaces its zero-return placeholder with the actor water/script flag callback. Its **149-word body, three alignment words and original 40-byte frame** match retail. IDO emits 147 words directly; two expected-word guards exchange the operands of symmetric BNE comparisons. There are no inserted or omitted instructions, register reallocations, stack-home rewrites, profile overrides or new assembly providers.

| Measurement | Accepted result |
| --- | --- |
| Total exact C | 4,990 / 5,527 (90.28%) |
| Game exact C | 4,317 / 4,854 (88.94%) |
| Init / Debugger | 492 / 492; 181 / 181 |
| Address drift / still different | 0 / 537 |
| Active 95% threshold | 5,251; 261 more functions |

The owner is `generated_1308E0`, source `conker/src/game/generated_1308E0.c`, VA `0x15103430..0x15103690`, ROM `0x1308E0..0x130B40`. Its original 596-byte body SHA-256 is `0adeac896de22e10bddfbba7b2546a431f1ee48c3c9a370fd48ac247f29a0f58`. The original assembly remains in `conker/asm/1308E0.s`.

## Recovered behavior and actual interfaces

The existing dispatcher, `func_15130230`, passes the actor address as an `s32` word and ignores the callback result. The recovered callback therefore uses **`void(s32 actorAddress)`**, with an explicit SDK32 conversion to the existing `struct108 *` actor type. Its attached record is the existing `struct127 *`; `in_water` is the actual field at offset `0xAD`. The SDK checks confirm the word signature is compatible with the dispatcher's existing function-pointer declaration. No shared header, caller source or unrelated table signature is changed.

The callback snapshots the actor's tag at `0x23D`, combining it with `0x9000`. It sets actor flag `0x01000000` only when the attached record's `in_water` byte equals one, clearing that bit for all other values. It then reads the current category once:

- Category `0x34` queries selector `0x406D` and sets or clears bit `0x200`.
- Category `0x30` short-circuits queries `0x403C` and `0x403D` to update the same bit.
- Category `0x2D` short-circuits `0x4053`, `0x4054`, `0x4056` and `0x4057` to update bit `0x20000000`, then `0x4058` and `0x4059` to update bit `0x80000000`. The last pair uses literal `0x9000`, rather than the actor's tag.
- Other categories retain the script-controlled bits. Each update preserves other bits from the actor's latest flag word, including changes made by a query provider.

Every query uses the existing **`s32 func_1509BE40(s32 count, ...)`** interface with count one, key six and one payload word. The original helper selects provider slot three, writes the selector/key/payload into `D_800D2F60`, temporarily sets `D_800D3840` to three, calls the provider and restores the saved count. Its complete existing 92-word padded body is independently confirmed byte-exact. The actual provider at `0x150A04D8` remains bounded in this qualification; its implementation is not newly recovered or credited.

## Source shape and two exact guards

The ordinary O2/g3/MIPS2/o32 profile already emits the full body and frame. Declaring `queryFlags` before the local actor pointer restores its retail spill at **SP+0x24** across the early short-circuit queries. The integer address callback API then preserves every stack home and saved-register lifetime without a guard for either.

Only words **25 and 127** differ: raw BNE compares `v0,v1`; retail compares `v1,v0`. Equality/inequality is symmetric for arbitrary operand values, so the target, unconditional delay slot and all register/memory/FP effects are identical. Six proof controls reject altered opcodes, operands or displacements. The guards preserve bindings and reject unexpected source encodings.

Retail retains a final duplicate category-`0x34` test after the earlier category-`0x34` path. Its body is unreachable, but IDO naturally retains it from the complete C. Keep this source shape: removing the duplicate would remove original instructions. The guest visits 130 root words; the remaining 19 words are the literal dead category branch and four duplicate load words. All 149 words and the three slot-padding NOPs remain exact.

The generated and layout padders agree on all function bytes and bindings. The complete padded single-function owner equals an independent substitution of the entire original root. There are no neighbor functions or prior owner guards; every previous guard CSV byte remains an exact prefix.

## Qualification evidence

- Guest: **1,612 cases / 4,836 runs**, including all 256 category and tag bytes, query short-circuit patterns, negative/nonzero return words, provider mutations, private spill-home probes and two stack phases. The original, raw C and padded C have identical architectural registers, memory, accesses, calls, private stack and fault-prefix states.
- Fault prefixes: **182 cuts / 546 executions**. Original helper execution reaches **65 of its 92 words**, precisely its root-reachable count-one path. The script provider remains bounded; other variadic counts and hardware exceptions are not claimed.
- Caller/table: the sole retail pointer literal is ROM `0x22E16C`, VA `0x800896AC`, slot **15** of `D_80089670`. Its 192-byte table span is pinned, including the graphics-command tail; the full 256-byte data owner is covered by the complete-image audit. The complete original **17-word dispatcher** executes for **256 cases / 768 runs**, covering all 17 words, selector zero's skip and slot 15's integer address call. Other callback slots are outside the newly qualified runtime domain.
- Native: **100 vectors / 600 entries**, four SDK32 translation units at O0, O2-LTO and O3-LTO, strict aliasing, UBSan and fatal LTO type checks. The existing C variadic helper and complete C dispatcher bodies are copied unchanged into the native harness. Direct root and actual table calls agree across three complete 4,096-byte object banks and all 40 script-global bytes; provider parameters and relevant actor fields are observed at each call. No output bytes are excluded. All **24 deliberate C defects** fail on valid paths.
- ABI/relocation: **15 GNU links across five independent layouts**, two quiet SDK definition/caller builds and **34 hard type/size/offset rejections**. Seven guest semantic controls reject concrete defects.
- Replay: both tools namespaces pass **nine tests, seven fresh qualification roles and two real IDO compilations each**. Post-install image/input checks are fresh. Unchanged cold semantics and broad shared suites are explicitly reused under their fingerprints.
- Build/image: private actual Make and ordinary production Make each use one IDO invocation and the existing three-stage recipe. All **1,455 objects** are audited; **1,454 other objects and 5,947 other named functions** remain fixed. All **189,088 protected bytes across 720 owners** are exact. Independent original-substitution linking, complete-image prediction and production agree: **483 changed bytes (481 code, 2 metadata)**, zero growth, symbol permutations or exclusions. The settled Make plan needs zero compilers.

Accepted ELF SHA-256: `a78dd06ba70d8a59e08a64f37ce66c5268ea7d1ea93b9935d3f84b8116faf5b0`.

## Preservation and continuation

The ignored evidence directory is `conker/build/game-next-function-15103430-n390-private/`. The independently read-back pre-install bank SHA-256 is `dd59255750f2442f90ee9a31f742cadcf5a369d3133a0b6034d2980cd7530ff5`; the final checkpoint records local tools-first commits, complete readback, current inputs and the graph snapshot. New native-output directories inherit NTFS compression to retain evidence while limiting build-space use.

The scoped Graphify refresh retains all **107,080 previous node IDs** and 33 N327 annotations while reconciling the current C definition and eleven task AST files. The existing fail-closed full-update receipt is explicitly reused; this is not a full-corpus extraction. The main README changes only its two aggregate rows. Index publication preserves the previous UTF-8 bytes outside the new block and one checkbox.

All seven formal private holds, N384 and N388 screens, C declaration deferrals, the 27-entry ASM audit, OLD383 junction/backing and the real sibling tools checkout's 358 dirty states remain protected and uncredited where appropriate. Host applicability is read-only. Frozen Release, saves, active host provenance and gameplay/hardware acceptance are unchanged.

- [x] Qualify, bank, adopt, recount and commit the actor water and script flag callback.
- [ ] Continue ordinary Game matching toward total 95%, preserving private holds and the remaining ASM inventory audit.
