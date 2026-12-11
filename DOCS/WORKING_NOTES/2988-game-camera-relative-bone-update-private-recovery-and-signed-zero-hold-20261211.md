# Camera-relative bone update: private recovery and signed-zero hold - 2026-12-11

`func_15036310` remains a production stub and receives **zero matching credit**.
Its first C recovery has the original 149 code words, but uses frame152 instead
of frame120 and changes real signed-zero arguments passed to the matrix helper.
The arithmetic-preserving private version26 is153/frame128 and also remains
uninstalled. Further source fitting or compiler observation is required.

Accepted production stays **4,949 / 5,527 (89.54%)**, Game **4,276 / 4,854
(88.09%)**, with zero drift and578 still different. Init492/492 and
Debugger181/181 remain exact. **26 more** matches reach the current90% threshold.
The accepted source, guards, profiles, all1,455 objects, ELF and tools pin remain
unchanged from [Note2987](2987-game-path-history-clipping-wave-callback-guarded-match-20261211.md).
The root README is unchanged.

## Original body and interface evidence

Owner `conker/src/game/generated_637C0.c` contains one function; original
assembly remains `conker/asm/637C0.s`. Code VA15036310..15036564 and
ROM637C0..63A14 contain149 words, followed by three alignment words to63A20.
The596-byte original body SHA-256 is
`b45ce3a40a7671e8aada33c09673176e0b8a26e8025a15110febc7067eb01abd`.

The full original parent `func_150345E4` is81 words and is already literal
retail in its current padded owner. Its two direct calls are at ROM61B78 and
61B8C, passing0, actor slot, bone9 or4, and rotate0. Both results are ignored.
The complete ROM scan finds those two JALs and no aligned function pointer.
The proposed interface is `void(s32 unused, s32 slot, s32 bone, s32 rotate)`;
complete C caller qualification is still pending.

The body reads an actor from the26-entry table `D_800CC2D0`, stride812. If its
bone buffer is non-null, it selects a64-byte matrix, captures its position,
and subtracts that position from `D_800DBFF0`'s camera coordinates. Optional
rotation swaps X/Z and negates the old X. Two cross products derive the up
vector for `func_150440A0`, using the original nine-float argument interface.
After that call, it applies the live horizontal scale to six matrix entries
and the live vertical scale to three entries, each gated against1.0.

Fresh IDO/native SDK checks pass16 layout/type pins and50 incompatible
declaration controls on version26. They confirm scale offsets14C/150, buffer
offset1D4 and camera offsets2F8/2FC/300. The inherited SDK buffer pointee
`struct255` is580 bytes; an explicit conversion to a64-byte matrix pointer
is necessary before bone indexing. No shared SDK header is changed.

## The measured hold

The bounded guest diagnostic executes the complete original stream and six
private raw variants over256 finite cases, both stack phases and both rotate
values. It reaches113 of149 original words: scales are1 and the buffer is
non-null in this diagnostic, so this is not all-word or full-path coverage.

Versions4/7/8 each differ publicly in88 cases. For camera(-1,-1,-0), zero
position and rotate1, the original up-X argument is negative zero while the
first C recovery passes positive zero. IDO folds four cross-product
multiplications by zero; only eight pre-helper multiplications remain,
whereas retail has twelve. Equal word count does not establish a match.

Union-bit versions14/25/26 retain all twelve multiplications and pass this
diagnostic, but do not fit the original frame and length. Version26 is153
words/frame128; its source SHA-256 is
`a9ccdb4455994f821fc40414d77c64286e91607a16d4ac220e6ea23f68b8797a`.
The three axis constants add integer stores and floating loads. No frame,
operation-removal or wholesale guard workaround is installed.

Array order, genuine aliases, union views, component loops and an O1 control
do not fit. Integer and double literal spellings compile identically to the
first recovery. Aggregate initialization creates a new `.data` pool and is
rejected; the stopped version21 attempt remains intact rather than assigning
an invented address to its new section reference. Reading strings from the
recompiled compiler binaries exposes host symbol names, not usable evidence
of an original compiler option. Production remains on its existing O2/g3
profile.

## Advisory disposition and continuation

One attempted/completed packet-only Claude Pro advisory used effective empty
tools/MCP lists, no tool calls and no account/provider/model change. The1,833-word
packet SHA-256 is
`ad1b0ca731ecdb89eac3a0022fc8dfdb85d3beb2ff5e56505ae15207857b09bc`;
the510-word answer SHA-256 is
`9fbbad068297f9d7b43de8ea33982d8ddf41aa8a63ae81f3e15ddbe80782a131`.
Both suggested controls are independently rejected. Distinct plain zero
scalars still yield149/frame152, only eight multiplications and88 failures;
early target-coordinate captures yield159/frame176 with the same failures.
Different physical zero registers do not prove different original C variables.
The direction values also remain inputs to the second cross product, so the
proposed lifetime explanation is not established. No repeat review is needed
on unchanged evidence.

Receipts, all failed probes and the independently read-back private bank are
under `conker/build/game-next-function-15036310-n344-private`. All14,563 accepted
inputs and14,519 frozen copies are checked before documentation changes.
The real tools sibling's358 dirty states, existing private holds, frozen
artifacts, Release and saves are preserved. No additional cleanup is made.
Native execution, complete C caller, padding/rebases, normalized fault states
and full-image/production adoption remain pending for this private function.

Continue with `func_15108850` in `generated_135D00.c`, a153-word paired state
constructor with a256-byte frame. Its original body and current stub have
been inspected after a Graphify query. The alternate lookahead151BC104 is
not selected or credited. N330/N332/N339/N344 stay private and uncredited,
and the final27 assembly inventory stays closed. The90% goal remains active.
