# Selective display-list interpreter match - 2026-12-13

`func_15040A78` replaces its zero-return placeholder with the complete selective
display-list interpreter in `conker/src/game_6D800.c`. All **148 words** at VA
`0x15040A78..0x15040CC8`, ROM `0x6DF28..0x6E178`, match retail after the
checked owner pipeline. The original **184-byte frame** emits naturally.
**54 words emit directly** at the retained bindings; **96 expected-word rows**
normalize register/stack allocation, switch schedules and the legal segment
end binding. Two rows change relocation identity without changing the bound
retail word. There are no insertions, omissions, auxiliary profiles or new
linked data. All 64 neighboring functions remain fixed; this owner previously
had no word guards. The raw compiler object is not itself byte-exact.

The resulting aggregate is **4,980 / 5,527 byte-exact C functions (90.10%)**,
Game **4,307 / 4,854 (88.73%)**, Init **492 / 492**, Debugger **181 / 181**,
zero address drift and **547** different C functions. The active **95%** target
is 5,251 exact functions, **271 more**. The earlier 90% milestone is complete.

The recovered three-pointer API accepts the first command, the inclusive
callback start and the inclusive callback end. It resets the sixteen segment
words at `D_800C6860`, then restores segment zero to zero. Nested `0xDE` calls
push the next command and resolve a segmented address; invalid segments undo
the push. `0xDF` returns pop the cursor. Move-word `0xDB` updates a segment for
field type six using its byte offset divided by four. `0x01` retains retail's
empty vertex delay while active; other commands advance. Execution continues
while the cursor is in range or a nested call remains outstanding.

The opcode is sampled before the handler. Handler changes to command words
and segment entries remain visible at the later retail reads, while the
cached opcode still selects control flow. Range-end deactivation occurs after
the callback. The source retains the SDK's `Gfx` and handler types; its opcode
view reads the original big-endian byte on N64 and the logical high byte on
little-endian native validation. No SDK or shared header changes are needed.

The defined C contract is a mapped, balanced command stream with depth at most
twenty and segment update offsets below 64 bytes. Every return slot is used
by depth-one through depth-twenty cases; no artificial stack padding is added.
Root-END underflow and depth overflow remain outside that C/native contract.
The bounded original-ROM census finds no aligned direct calls, pointer literals
or short materializations for this entry. Arbitrary computed calls and higher
level use are unresolved; no actual retail caller execution is claimed.

The six retained switch targets at `jtbl_80098A94_game` occupy ROM
`0x23D554..0x23D56C` / VA `0x80098A94..0x80098AAC`. The compiler's 32-byte pool
has six function-owned text relocations and eight alignment bytes. A new
fail-closed checker verifies the pool, its exact target order and all 65 raw
owner bodies/bindings before reusing the original 24 bytes. Seven effective
mutations reject changed targets, alignment, section permissions, target or
neighbor code and text/pool relocations. The original 256-entry handler table
at ROM `0x228F70..0x229370` is independently pinned, not replaced by a new table.

The segment-array end is also the adjacent flag `D_800C68A0`; their 64-byte
relation is preserved. Twenty-four actual GNU links test six low-half layouts
(`0`, `0x7FC0`, `0x7FF8`, `0x8000`, `0xFFC0`, `0xFFF8`). At the two signed-low
carry boundaries, the unfitted compiler object's shared-symbol HI/LO end
addend would misaddress the base by 0x10000. Retaining separate retail end
bindings prevents this. All original and both fitted streams match; 36 rebased
guest runs verify their behavior. All **192 stale-guard checks** reject.
**121 original/fitted literal access cuts** agree. Raw interior fault-prefix
identity is not claimed across independent schedules.

Independent-reference guest checks pass **1,188 cases / 2,376 runs**, covering
all 256 opcodes, segment offsets and subword offsets, all twenty nested depths,
callback mutations, range gates, O32 saved state and all 148 original words.
SDK32 native checks add segment installation during a callback and run
**1,192 guest-checked vectors / 7,152 entry calls** at O0, O2-LTO and O3-LTO.
They use four separate translation units, actual 32-bit mapped guest addresses,
256 distinct native handlers, strict aliases, UBSan and fatal LTO type checks.
Full command/segment memory, canaries and handler-table preservation agree;
16,710 handler observations and seven effective semantic source controls pass.
Two quiet SDK compiles and twelve wrong-API/layout controls reject incorrect
types. Synthetic provider execution establishes the dispatch boundary, not
all original graphics handlers or visible gameplay rendering.

A supplementary private address gate adds **768 cases / 2,304 raw, original
and fitted guest runs** for all 256 segment-selector bytes, all sixteen entries,
the 24-bit offset mask and modular 32-bit address addition. Another **3,072
native entry calls** at O2-LTO and O3-LTO pass, while two selector/offset-mask
source controls fail. This uses the identical qualified source; the packaged
cold gate receipts remain unchanged. Its script, vectors, binaries and receipt
are included in the final evidence bank.

All six packaged tests and five qualification roles replay freshly in both
embedded tools and the independent sibling overlay, with three real IDO
compilations per namespace. Shared checks and unchanged-helper fingerprints
pass in both. Fresh installed source/object/full-image checks run in both;
unchanged semantic and private-Make receipts are explicitly reused under their
exact pins. All 358 real sibling Tools states remain intact. Routine work uses
zero Claude calls. The private integer fault snapshot was corrected to allow
an absent unused FCSR field; production C did not change for that fixture fix.
Existing unrelated Make override warnings are checked against the frozen
baseline, including identical target identities and line numbers.

Private actual Make uses one IDO call and four stages: the original default
compile, the scoped switch check, the plain-owner padder and GNU assembly.
The shared plain recipe is unchanged. Its complete ELF equals an independent
original-body substitution and full-image prediction: **453 changed bytes,
451 code plus two size-metadata bytes**, no symbol permutations, growth or
exclusions. All 1,455 objects, the other 1,454 whole objects, 5,947 other named
functions and **189,088 protected bytes across 720 owners** are audited.
Ordinary production Make runs **705 planned IDO calls**, no forced old targets,
in **418.87 seconds**, reproduces the complete predicted ELF
and map, preserves conversion rows, and leaves zero compiler jobs pending.

Selected source SHA-256: `3267bcdedf7ec3e4f0847a9cebac07cb56b6d76245b6adc893f34ea3729f50c3`.
Padded owner SHA-256: `9ad20ed52de6bc1a7f8a9e694e191d56ae8888865cf69728d906bc8bee230838`.
Production ELF SHA-256: `4431e3803ce0fb9ed9da916cd025c97487d50f54e4735be68aa97fea32314e53`.
Native vector SHA-256: `589303132dd6af370fe6e530b0480bd5c687e409220acf0085b6964ec029b213`.
Read-back private bank SHA-256: `b72b9b35438f014762645b3b59eb325374ef7160f48f25f910f7f247022fb0f8`.
The final bank also records committed source, tools, production and graph
evidence. Scoped AST refresh retains all prior graph IDs and the 33 N327
annotations; no full-corpus re-extraction is claimed. README changes only two
aggregate rows. The sampled host stub is unchanged, with no active-build
provenance established; host Release and saves remain frozen. All seven
private holds, C deferrals and the 27-function original ASM audit stay open.

- [x] Qualify, bank, adopt and recount `func_15040A78`.
- [x] Qualified `func_1502A8A0`; see [Note 3021](3021-game-queued-event-router-natural-match-20261213.md). Active 95% continues.
- [ ] Continue private holds, C deferrals and the original ASM boundary audit.
