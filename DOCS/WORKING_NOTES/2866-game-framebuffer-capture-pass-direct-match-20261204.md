# Framebuffer capture pass: direct C match

`func_151D6778` in `conker/src/game/generated_203340.c` is recovered as a semantic `Gfx *(Gfx *)` capture/composite pass. Normal retail IDO `-O2 -g3` emits all **125 body words and 28 relocation records directly**. Its 32-byte frame and saved-register lifetime match. One separate zero alignment word remains outside the 500-byte body, preserving the complete 126-word slot.

This completes the owner's five functions: all **696 words** now equal the independently qualified retail owner. The existing guards for earlier neighbors remain unchanged; this recovery adds none. No source assembly, literal instruction body, inserts, omissions, profile override, layout change or shared-header change is involved.

Production acceptance raises the total to **4,841 / 5,525 (87.62%)**, Game to **4,168 / 4,852 (85.90%)**, with zero address drift and 684 still different. Init remains 492/492 and Debugger 181/181. The 90% threshold is 4,973 functions: **132 more** are required. Conversion counts do not change because this replaces an existing placeholder.

## Recovered behavior and types

The routine preserves the original alpha/mode/disable gate, snapshots alpha after that gate, emits a pipe sync, and reads the encoded capture address afterward. An existing capture is blended through `func_151D6418`; otherwise it allocates `width * height * 2` bytes with the original 32-bit wrap behavior and returns the advanced cursor on allocation failure. It selects the capture color image, sets the scissor, blits the selected framebuffer through `func_151D5E90`, restores named SDK mode/geometry settings and calls `func_1501A680` before returning the final cursor.

The repeated dimension/capture loads are intentional: helper effects can change their values. Separating the global alpha gate from the outgoing alpha snapshot and using an unsigned capture snapshot after sync recovers the compiler's register allocation directly. The SDK names retain the low four legacy blend-mask bits, perspective/dither selections and the precise blender fields. Types of existing globals remain unchanged. Helper declarations agree with their pinned definitions.

The `game_45B80.c` declaration now returns `Gfx *` and takes a `Gfx *`; two callers use that interface directly. All 16 raw caller functions, bindings, pools, allocatable metadata and the entire padded caller object are unchanged. Both authentic callers consume the returned cursor.

## Object, metadata and whole-image evidence

Both generated and generic padders produce the same complete owner as an independent original-assembly substitution. All four raw/padded neighbors and pools stay fixed. The target has no guard rows; the complete guard ledger remains SHA-256 `3980913ef5bf952b39971ad33693c389445d90b948dfeb28180e16f6e49ede0d`.

The raw IDO object's CP1 allocation mask changes from `0` to `0xD0FF1`. Retail's literal FP-register mask is `0x50551`, a subset; the allocation mask includes only caller-saved FP registers. The exact measured transition is enforced. GPR, other CPR and GP metadata and every other allocatable raw section remain fixed. Complete padded metadata equals the independently assembled reference. This is an audited metadata change, with no metadata exclusions or permutations.

Fresh actual Make qualification covers 12 stages and four private compiler invocations. The production recipe invokes exactly the two intended owner compilers using the unchanged default profiles. All 712 production objects and 7,134 pinned inputs are audited. Only the two C sources, target object and ELF change; the caller object and ledger stay fixed.

The actual ELF equals three independent predictions byte for byte. Exactly **390 bytes** differ from the baseline: 388 code bytes and two bytes in the target's symbol size, changing 12 to 500. Its alignment word, 5,948 other named functions and 189,088 protected data bytes across 720 owners remain fixed. The complete 696-word owner equals the ROM reference. Strict comparison uses zero exclusions.

## Execution and rejection controls

- Guest: 1,958 cases / 7,832 executions reach all 125 body instructions. Full RAM, frame, parameter homes, cursor, helper arguments, helper effects and caller-saved clobbers are checked. Alias cases include command output, globals, capture state and parameter homes. The four streams share 113 literal access-prefix checks and 16 backing-fault checks.
- Native 32-bit: separate target/driver translation units, direct and volatile function-pointer calls, 512-command canaries and terminal globals pass 3,320 cases per profile under O0, O2, O3 and two-TU LTO: **13,280 calls**. Fourteen SDK pins, two bad-layout controls, six semantic mutations and four IDO/GCC ABI controls are effective.
- Original callers: `func_150195A0` (215 words) and `func_150198FC` (175 words) pass 832 cases / 3,328 actual plus 3,328 independent-callee-reference executions. All 390 caller instructions are reached; 1,792 target entries traverse the actual sites `0x15019714` and `0x15019920`. Nested frames, 24 bounded services, effects and clobbers are checked. Four controls detect incorrect cursor results and authentic delay-slot cursor changes.
- Direct-word controls reject all 125 altered words. Both padders expose all 250 word mutations and 56 binding mutations. Four raw-metadata corruptions reject. Twenty independent GNU links and 80 guest rebases cover low halves 0, 0x7FF8, 0x8000 and 0xFFF8 and altered code segments. Six strict-image corruptions reject.
- Fresh two-root suites run before adoption, after installation and after commits. Native preflight pins 7,134 live inputs, 7,062 frozen copies, the graph archive and 23 qualified fixtures before importing tools. The real dirty tools sibling remains unchanged; its isolated overlay supplies the second namespace. Shared `make tools-check` also passes. Six committed-phase drift injections reject without changing production or bank bytes.

The initial native O2 driver fault was traced with GDB to an aligned SSE store in `_start`, where raw i386 ELF entry lacks the usual C-call return-address alignment. `force_align_arg_pointer` on the test driver's entry fixes its ABI. The failed executable, driver, log and GDB trace remain in the private evidence bank. Target C, optimization profiles and UBSan trapping remain unchanged; all profiles pass after the driver repair.

Native cases use disjoint backed output/globals and selected signed dimensions through 4,095. Guest FP cases are bounded to finite signed dimensions; huge dimensions run only through allocation failure before FP conversion. Alias/fault cases are guest-only. FP exceptions, complete native parents, full helper implementations, real rendering, hardware and gameplay acceptance are not claimed.

## Custody and continuation

Tools are committed first, followed by source, aggregate README rows, documentation and the tools pointer. The graph refresh reconciles the two changed C owners and focused Python tools, retains every prior node ID, and records measured qualification; it is a scoped AST refresh. Original/qualified/committed banks and graph archives are independently hashed. No push, Claude call, host source change, host build or launch is involved; frozen Release is preserved. The sparse local host checkout has no applicable source/build tree to update.

Private evidence: `conker/build/game-framebuffer-capture-pass-151d6778-n217-private/`, especially `production-audit.json`, `final-checkpoint.json`, `continuation-audit.json`, the eight qualification reports and phase-specific replay receipts. Replay tools use the prefix `game_framebuffer_capture_pass_151d6778`.

User-authorized old-build cleanup continues through lossless NTFS compression of independent outputs from fully audited closed tasks. Round 13 compressed 56 files from N215/N216 and reclaimed 88,432,512 allocated bytes; hashes, paths and mtimes are preserved. No build files were deleted or moved, and frozen/qualified/baseline banks and active products were excluded.

Continue with an ordinary remaining Game routine after the custody audit. Preserve the parked/shared/handwritten exclusions and keep the wider 90% goal active.

Baseline consumer: `5ca62ed09c0e0e32a2f7d05b71903737433dedde`.
Baseline tools: `8fcd1a2789c50b92e86a464bd3a82e61bb51d5ae`.
Selected source SHA-256: `1ee369afa449f42a89cd5c1faf3cbf3c7b043518ef0d476b6d30df3a2ab7e441`.
