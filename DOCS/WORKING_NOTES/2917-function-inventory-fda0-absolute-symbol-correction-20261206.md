# Function inventory: restore the FDA0 definition to progress - 2026-12-06

The progress inventory now represents the existing, unmatched `func_1515FDA0` C placeholder. This corrects a linker-symbol classification and a stale cross-owner extent. It adds **zero C matches** and changes no source routine, instruction, data byte, address or function size.

The actual production recount is **4,888 / 5,526 (88.45%) total**, Game **4,215 / 4,853 (86.85%)**, Init 492/492 and Debugger 181/181. Address drift is zero; 638 C functions differ. The current 90% threshold is **4,974 / 5,526**, so **86 more matches** are needed. Converted-source inventory is 5,526/6,050 overall and 4,853/5,329 in Game. Converted-byte percentages stay fixed because the two C rows partition the same byte interval.

## Root cause and durable correction

`generated_18D250.c` already defines a 12-byte zero-return placeholder named `func_1515FDA0`, at the start of its own padded object. The preserved original in `asm/18D250.s` is a separate 117-word routine with its own 64-byte frame, saved registers, callback loop and complete epilogue. It is also called by the framebuffer path in `init_49E0.c`. It is not the preceding function's interior label.

An old entry in the ignored generated `undefined_funcs_auto.txt` assigned this real definition an absolute value. GNU ld kept the function's address, type and size but changed its section index to SHN_ABS. The map-based progress producer consequently missed its definition and extended the preceding `func_1515FC60` row across it.

The tracked `conker/symbol_addrs.us.txt` now declares `func_1515FDA0 = 0x1515FDA0; // type:func defined:true`. This uses the existing project convention and prevents Splat from recreating the bad automatic assignment. The current generated auto file has the obsolete line removed. The actual pinned Splat symbol parser accepts the declaration, and its exact undefined-function writer excludes FDA0 while retaining an unresolved interior-label control. Removing the defined tag makes the control regenerate the bad assignment. No broad extraction is performed.

The tracked retail layout now ends FC60 at **0x1515FDA0**, and gives FDA0 its own **0x1515FDA0..0x1515FF74** row in `generated_18D250`. Fresh map progress changes FC60's byte length **788 -> 320** and inserts FDA0's **468-byte** C row. Every other progress row stays fixed. FC60's original 78-word body retains two alignment words; FDA0 remains an unmatched zero stub.

## Validation and limits

- Two independent private GNU links reproduce the previous ELF and the proposed result. The full-image predictor changes only FDA0's 16-bit symbol section index, SHN_ABS -> the existing Game section 5. Exactly **two ELF metadata bytes** differ, with **zero exclusions**. All code/data, addresses, bodies, extents and other symbol records stay fixed.
- The actual map-progress producer reproduces the old Game CSV exactly and emits only the declared row changes after correction. The combined CSV contains two repeated section-header records from the existing concatenation rule; these are expected headers, not duplicate functions. Its valid function count changes 6,049 -> 6,050.
- Production performs **one GNU link and zero IDO compiles**. Its ELF and combined progress CSV equal the independent predictions. All **712 production objects** remain byte-for-byte unchanged. The Makefile does not currently list the generated symbol files as ELF prerequisites; the successful plan explicitly marks the existing `build/conker.ld` dependency newer to request that relink. The initial symbol-file-only Make request correctly produced no work and is retained as a diagnostic.
- Note 2916's source, object, ABI and guest/native receipts are reused by exact unchanged code/object evidence. They are historical qualification receipts; no fresh matching-suite pass or new source recovery is claimed for this metadata correction. The two tested Splat parser/writer functions run directly from the pinned source into private outputs, without invoking unrelated splitter stages.

Production ELF SHA-256: `9e0468e02f7cb6188637146d1c253d140f58e705348deed3965335e62c9bf69e`.
Map-progress producer SHA-256: `7636172c8dae59dc434d433ae5f82b7d12ab85f59549231c3a6cc23e0e115f8d`.
Evidence packet: `conker/build/game-function-inventory-n271-private/`; key receipts are `inventory-clean-v3.json`, `FDA0-metadata-preview-v5.json`, `defined-symbol-qualification-v8.json` and `production-audit-v7.json`.

## Remaining inventory work

The broader census found **29 numeric C names** missing from the old progress inventory. All were zero stubs with 12-byte absolute linked symbols. FDA0 is the one independently qualified and corrected here. The **other 28** retain their current classifications until their original entry/call/return and owner protocols are checked; a source stub is not automatic evidence of another standalone function or conversion row.

Seven pre-existing progress names also lack like-named retail-layout rows. One is the Init rename `func_1001DA28` -> `n_alSynGetOutputLPRef`; the remaining cases need explicit owner review. The separate `func_151F2890` layout span reaches across `func_151F2960`, although their actual progress rows already have the separate correct lengths. These concerns stay open before final 90% acceptance. No other symbol, provenance class, denominator or layout span was adjusted.

Next: finish that bounded inventory classification, bank any justified metadata changes, then resume Game matching. `func_1515FDA0` is a useful integer-only recovery candidate after its inventory is settled; its C body is still untouched. N269's current-rounding vertex candidate remains parked and uncredited. The real dirty sibling tools and all predecessor evidence banks are preserved. Host applicability: linker/progress metadata only; no host edit, build or launch, with Release frozen. No push; the 90% goal stays active.
