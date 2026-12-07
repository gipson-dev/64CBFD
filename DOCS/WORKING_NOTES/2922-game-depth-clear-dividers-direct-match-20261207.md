# Depth clear and split-screen dividers recovered and matched - 2026-12-07

`func_151106A8` replaces its zero-return placeholder with the complete depth-buffer clear and split-screen divider command builder. All **135 retail words / 32-byte frame** emit directly from C with **zero guards**, no alignment tail and the existing O2/g3/mips2/o32 profile. Production is **4,893 / 5,527 (88.53%) exact C**, Game **4,220 / 4,854 (86.94%)**, Init 492/492 and Debugger 181/181. Address drift stays zero; 634 converted C functions differ. The current threshold is **4,975 / 5,527**, requiring **82 more matches**. Conversion rows and denominators remain fixed.

## Behavior, names and ABI

The routine occupies VA `0x151106A8..0x151108C4`, ROM `0x13DB58..0x13DD74`, in `conker/src/game/generated_13D350.c`. Its recovered API is `Gfx *(Gfx *)`: it accepts and returns the display-list cursor. The code uses the existing SDK graphics macros and established helper declarations, with a semantic function comment. Address-based public names remain stable.

Only view zero clears depth. The command sequence synchronizes the pipeline, selects fill mode with the same legacy low bits used by neighboring `func_15110544`, selects shade combining, redirects the RGBA16 color image to the depth-buffer address, and fills with packed maximum depth. It restores the full-frame scissor through `func_1501A490`, appends the depth rectangle from X=2 to width-2, synchronizes again and restores the color framebuffer through `func_1501A680`.

If the current split-screen maximum is nonzero, the routine restores the scissor again, selects opaque black fill and appends a twelve-pixel horizontal divider around half-height. A maximum other than one also appends a two-pixel vertical divider around half-width. The force-cover byte `D_800BEAC2` adds a full-frame rectangle inside this split-screen block. These globals are reloaded after helper calls as in retail. The depth address remains a stored 32-bit GPU address; width subtraction in graphics encoding is unsigned. Signed shifts follow the established SDK32/MIPS implementation.

The first semantic early-return form emitted 140 words. Ordinary nested gates retain the common cursor epilogue and emit the complete retail sequence directly. No compiler-profile, guard, layout or shared-type change was needed.

The authentic caller window in `func_1510FEA0`, VA `0x1510FF6C..0x1510FF9C`, contains twelve words. It emits clear-cull state, advances A0, calls the target at `0x1510FF84`, appends a pipe synchronization at the returned V0 and advances the caller's cursor. The full parent remains an unfinished C placeholder; its complete behavior is not credited or claimed here.

## Qualification and limits

An independent command-word/cursor reference passes **499 guest cases / 998 original-and-raw executions**, covering all 135 target words, every gate, alternate sizes, high-bit words, disabled null input, helper-side global changes, redirected return cursors and eighteen authentic caller-window cases. Providers deliberately clobber caller-saved registers, FPRs, HI/LO and outgoing homes. Word-level command/global aliases are guest-only controls and do not claim legal typed C aliasing.

Another **288 executions** connect the actual original integer providers: all **19 words of `func_1501A680`** and **38 words of `func_1501A6CC`** are covered, with bounded dimensions, clipping and both framebuffer indices. These original bodies come from frozen retail spans and ROM bytes. `func_1501A490` remains an opaque provider with a bounded full-frame-scissor command model; its floating-point branches are outside this routine's qualification. Synthetic marker providers, mutations and cursor redirects are ABI tests, not descriptions of retail helper side effects.

SDK32 source passes **493 cases at each of O0/O2/O3, 1,479 native executions**, with strict aliasing and UBSan. The typed native caller reproduces only the twelve-word window. Five effective negatives detect a reversed view gate, changed depth fill, wrong rectangle edge, reversed vertical gate and reversed force-cover gate. No invalid typed aliases are included. The native freestanding launcher explicitly realigns its entry stack for the i386 ABI.

Two fixture errors were corrected without changing the selected C body: the first guest buffer inadvertently overlapped the shared stack base, and the initial native launcher entered optimized C without the normal call-frame stack alignment. Their failed artifacts are retained. Both padding routes independently equal their complete original-substitution objects. The generic and generated routes retain identical function payloads and allocatable bytes; their complete object files differ because generated padding preserves 21 additional original data/label symbols. That metadata difference is checked explicitly.

All **33 other raw and padded owner functions**, including retained assembly providers `func_15114CC4` and `func_15114D24`, preserve their payloads, relocations and pools. Sixteen GNU links cover nine external bindings and signed HI16/LO16 carry placements. **234 bounded dispatched memory-access cut pairs** agree in complete machine state. The existing word-guard ledger stays byte-identical.

The actual five-stage Make is checked independently. All **1,454 link inputs** are frozen and audited. The independent old link reproduces the baseline ELF; original substitution, candidate and every-byte predicted ELF agree with no exclusions or image growth. Production changes **441 target code bytes and 2 metadata bytes**, with target size 12->540. All **5,947 other named functions**, **189,088 protected bytes / 720 data owners**, addresses, conversion rows and progress CSVs stay fixed. One production IDO compile reproduces the exact predicted owner and whole image.

Four fresh preinstall checks pass in each of two independent tools namespaces. Two fresh installed guest/native checks pass in each namespace; preinstall padding, relocation and full-image receipts are reused only after exact production source, owner and ELF identity. Seven published task files provide replay support against the local private frozen bank. Shared wrapper checks pass, with unchanged shared padder-unit receipts reused by fingerprints. The actual dirty sibling checkout remains untouched: its independent overlay uses 478 matching copies and 4395 frozen fallbacks.

Graphify receives a scoped AST reconciliation that retains every previous ID and neighboring qualification. This is not full-corpus extraction. This function used zero Claude calls. No host source was edited, built or launched; Release remains frozen. No hardware, visible gameplay or complete-parent acceptance is claimed.

Production ELF SHA-256: `b3bb3493d5639b54a2b0b8dfe9f1814bdef74a7af203ca060313abb6e50143cd`.
Evidence: `conker/build/game-next-function-151106a8-n279-private/`; primary receipts are `guest-v5.json`, `native-v7.json`, `objects-v8b.json`, `images-v9.json`, both preinstall namespace suites, both installed namespace suites and `production-audit.json`.

## Preserved investigations and continuation

The preceding actor-sprite renderer `func_1502C408` remains private, uninstalled and uncredited in `game-next-function-1502c408-n278-private/`. Its best representative has 119/128 words and the correct frame128, but retains different argument-home lifetimes and a local packet at SP+0x68 rather than retail+0x6C. Declaration, width, aggregate, profile and global-lvalue screens did not recover the missing schedule. Qualified optimizer captures establish candidate behavior only; they cannot establish nonexistent retail compiler records. One bounded Claude advisory misread the candidate positive control as a retail match and was rejected. All **211 private-artifact pairs** are independently banked and checked.

The constructor `func_15008BF0`, N269 `func_150A70C0` rounding difference, coupled decoder ABI, 27 absolute-stub classifications and progress-span inventory remain open. Existing lossless build cleanup receipts remain sealed; no old build was deleted for this adoption.

Continue the ordinary Game matching queue from a fresh remaining-function ranking while retaining these parked investigations. The 90% goal remains active. No remote push.
