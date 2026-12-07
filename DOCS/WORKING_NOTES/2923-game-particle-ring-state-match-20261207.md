# Particle ring-state updater recovered and matched - 2026-12-07

`func_15199A10` replaces its zero-return placeholder with the complete particle ring-state updater. The **137-word body / 56-byte frame** has **133 direct C words and four guarded allocation/scheduling words**. Production is **4,894 / 5,527 (88.55%) exact C**, Game **4,221 / 4,854 (86.96%)**, Init 492/492 and Debugger 181/181. Address drift remains zero; 633 converted C functions differ. The current threshold is **4,975 / 5,527**, requiring **81 more matches**. Conversion rows and denominators stay fixed.

## Recovered behavior and real interfaces

The body occupies VA `0x15199A10..0x15199C34`, ROM `0x1C6EC0..0x1C70E4`, in `conker/src/game/generated_1C2C60.c`. Its API is `s32(u8 *)`. The actual registry entry is **`D_8008A200[12]`**, VA `0x8008A230`, ROM `0x22ECF0`; its original table bytes and the original 100-word `func_15147740` caller are frozen and verified against production.

The updater snapshots the descriptor at state+0x98 and ring base at+0x94. It clears descriptor flag0x10 before its early gate. Signed active count below two together with state flag0x8 returns zero. A signed descriptor selector+0x48 optionally calls the initial filter, with zero rejecting the update.

The pending ring cursor at state+0x2E moves backwards toward the signed head at+0x2D, wrapping below zero to the unsigned count+0x25 minus one. Each **0x28-byte record** contains named position and velocity vectors, an offset0x18 scalar and retained unknown bytes. The existing `func_1519BE1C` advances position/velocity with descriptor acceleration+0x20 and global timestep `D_800BE9A4`. The scalar then receives rate+0x30 times the reloaded timestep. A normal `do` loop recovers the two originally different branch operand orders without guards.

A qualifying attachment at descriptor+0x148 receives three truncated head coordinates through its child pointer+0x14, at halfword offsets0xE/0x10/0x12. This uses the head captured by the loop comparison. The final signed selector+0x38 optionally refreshes sound position. The updater clears descriptor flag1, then publishes the current head vector at state+0x54..0x5C when active is positive, or writes three zero floats.

The provider audit corrected two source interfaces. `D_8008F8BC[0]` is the existing **void `func_1519BFBC(PointSoundOwner *)`**, so the table and call now use that compatible type. `D_8008F8C4[0]` is `func_1519C910`; its original code overwrites A1 before use and consumes one state argument. Its old unused extra formal parameter is replaced with a named unsigned local `ownerId`. All **14 raw words and their bindings remain unchanged**. Its two existing comparison-operand guards remain unchanged. The shared vector typedef moves before the updater so the actual four-argument kinematic prototype is available. No additional matching credit is assigned to these interface repairs.

The four new guard offsets are 0x10C,0x110,0x114 and0x130. They preserve the retail independent stride rematerialization order and one closed attachment-pointer register choice, including its branch and child dereference. Every expected source word and empty relocation set is enforced. No profile, volatile qualifier, register binding or padding declaration was introduced. All earlier guard rows remain an identical byte prefix.

## Whole-owner pool binding

This owner already has a guarded 2500.0f literal binding for `func_151987CC`. The checker still verifies its four literal bytes, twelve zero alignment bytes, allocation flags, absence of pool relocations, exact function set/extents/bodies, all text relocations and the two zero-addend literal references before rebinding them to `D_800A8ADC`.

The checker gains an explicit optional **`--owner-manifest`** input. Its old default profile and default binding assembly remain valid and identical. The new Make recipe explicitly selects the requalified **complete 69-function owner profile**; there is no automatic profile fallback. The new source under the old profile is rejected, as is the old source under the new profile. All **68 other raw and padded functions**, all pools and the existing proximity binding remain fixed.

The private binder qualification passes **337 controls**: 128 pool-bit changes, every one of the 137 new target words, the first word of each of 68 neighbors, extent/relocation corruptions and the two stale-profile cases. API and CLI output agree; CLI failure creates no bound output. Both complete padders equal independent original-body substitution, using the old guard ledger for that reference substitution. Twenty-four guard controls check wrong expectations, wrong relocations and visible removal of each row in both routes.

## Behavior and image evidence

An independent reference passes **1,544 guest cases / 4,632 executions** across original, unpatched C and guarded C. It checks ring wrapping, every gate, captured pointers, mutable heads/counts/timestep, output truncation, flag clears, raw memory aliases and hostile caller-saved registers/homes. Unpatched C agrees in public memory, calls, return and preserved state; guarded C agrees in complete terminal state.

Another **1,152 executions** connect the actual original 39-word kinematic helper, initial filter, 44-word final sound callback and original caller. All 39 kinematic and 44 final callback words execute. **135/137 updater words** are reachable from the declared entry; indices25 and122 are unreachable compiler duplicates. The initial filter executes all **13 reachable words out of14**, with duplicate index11 unreachable. These dead words remain compared and retained; they are not removed from layout or the matching count. The unchanged parent is pinned across all 100 words and exercises 42 words on the bounded target-dispatch/release paths. Audio and release services remain opaque models.

SDK32 source passes **1,920 cases at each of O0/O2/O3, 5,760 native executions**, with strict aliasing, trapping UBSan and LTO type checks. It uses the actual typed C parent and three provider bodies with observing adapters. Five effective negatives detect the wrong initial flag, ring wrap, scalar update, attachment gate and head-output snapshot. Guest-only aliases are excluded from native inputs. This is bounded SDK32 and guest evidence, without a hardware, full floating-environment or visible-gameplay claim.

Twenty independent GNU links cover four external bindings and signed HI16/LO16 carry placements. The raw route honestly retains four differences; original, normalized, generic and generated routes match all137 words. **453 dispatched memory-access cut pairs** match in complete original/normalized machine state.

The actual five-stage Make uses O2/g3/mips2/o32 and the explicit complete-owner profile. All **1,454 link inputs** are frozen and audited. The independent old link reproduces the baseline; original substitution, candidate and every-byte predicted ELF agree. Production changes **404 target code bytes and 42 accounted metadata bytes**, including **2 exact named-symbol record permutations**, with no exclusions or image growth. All **5,947 other named functions**, **189,088 protected bytes / 720 owners**, addresses and progress CSVs stay fixed. One production IDO compile reproduces that exact image.

Five fresh preinstall checks pass in each of two independent tools namespaces. Three fresh installed binder/guest/native checks pass in each namespace; unchanged rebase, fault and full-image receipts are reused only after exact production source, padded owner and ELF identity. Ten tools files publish the suite, explicit profile and compatible checker update. The private sibling overlay preserves 478 independent matching copies and 4,401 frozen fallbacks, replacing one old checker copy atomically; the actual dirty sibling remains untouched. Two shared wrapper checks pass; unchanged shared padder-unit receipts are reused by fingerprints.

One focused, tool-free Claude Pro advisory completed. Its narrow register/schedule observation was independently checked. Its source-impossibility claim was not accepted, and no retail declaration was inferred from compiler coloring. The source ABI corrections came from the actual providers and registry. The first public replay caught an import-order fixture error; its failed receipt remains preserved, and both corrected pre2 namespace replays pass. An initial private coverage assertion incorrectly demanded execution of dead duplicates; static control-flow reachability corrected the fixture without changing source, guards or counts.

Graphify receives a scoped AST reconciliation retaining every prior ID and neighboring qualification, with the existing ID-gate annotation updated to its verified one-argument API. This is not full-corpus extraction. The historical host path currently contains cached guest-context recompilation outputs, which do not establish an active host build. No host source was edited, built or launched; Release artifacts remain untouched.

Production ELF SHA-256: `3f343896c3ad4e24448881d3e588e1dfd66ba37f6baba0552f2556333c98da0b`.
Evidence: `conker/build/game-next-function-15199a10-n280-private/`; primary receipts include `selection-v17.json`, `binder-v12.json`, `guest-v15.json`, `native-v18.json`, `objects-v19.json`, `images-v20.json`, both pre2 namespace suites, both installed namespace suites and `production-audit.json`.

## Continuation

Keep the 90% goal active and continue the ordinary Game queue. The sealed N279 checkpoint and 604 independent evidence pairs remain intact. The private `func_1502C408` and `func_15008BF0` investigations remain uninstalled/uncredited. The coupled decoder ABI, N269 rounding, 27 absolute-stub classifications and progress-span inventory remain open before final 90% acceptance. Existing lossless cleanup receipts stay sealed; no old build was deleted for this adoption. No remote push.
