# Surface-effect spawn direct match - 2026-11-30

`void func_151CF898(u8 *owner, f32 height, f32 lowerBound)` in
`conker/src/game/generated_1FA770.c` replaces its zero-return placeholder.
All **109 retail words emit directly from semantic C**, with the original
**104-byte frame**, zero new guards, and no inserted, omitted or alignment
words. The complete 436-byte slot is exact at 0x151CF898..0x151CFA4C,
prepared offsets 0x1FCD48..0x1FCEFC. Canonical names are retained; the local
types, variables and comment describe the recovered behavior.

Fresh production is **4,767/5,525 (86.28%) total**, **4,094/4,852 (84.38%)
Game**, Init 492/492 and Debugger 181/181. There is zero address drift and
758 still different. This earns **one new exact C function**; **206 more**
reach 4,973/5,525 and at least 90%. Conversion rows and the denominator are
unchanged. Previous accepted result: [Note 2791](2791-game-ground-effect-preset-dispatch-direct-match-20261130.md).

## Recovered behavior and source order

The owner pointer is required. A null attachment at owner+0x318 returns
immediately. Otherwise a random float is compared with the original
0x3E6353F9 threshold, approximately 0.222000018. The routine fetches position
and heading through the attachment's unsigned byte at +0x23D, samples an
angle and radius, and queries a surface from the supplied starting height.
A hit replaces the point's height with the query result. A type-32 effect
receives a fully initialized 16-byte payload containing that point and a
zero float. Unsigned RNG modulo 131 produces a lifetime from 51 through 181.
Allocation failure skips the copy.

The first direct 109-word candidate exposed unspecified C evaluation order:
GCC at O0/O2/O3 could read origin coordinates before the trig callbacks.
An adversarial but valid provider mutation detected both premature reads.
The accepted source explicitly sequences the gate RNG, angle RNG,
coefficient load, sine and cosine before the mutable values they can update.
Reusing the existing live scalar slots and preserving retail's addition
operand order recovered all 109 words again. No instruction literals,
inline assembly, dummy stores or artificial padding were introduced.

The point contains a genuine three-element float array for the query
interface. The old unsequenced candidate is preserved as an effective
negative control. It is not the accepted source.

## Caller, owner and image qualification

The original prepared-code census finds two calls, 0x150AF310 and
0x150CF560, and no loaded literal entries. Both complete 18-word handlers
ignore the return register. The former converts two signed halfwords to
starting height and lower bound; the latter uses the global actor's height
plus 300 and a lower bound of -10000.

`generated_DC6B0.c` receives only a pointer-typed declaration and one explicit
cast at its call. Both actual five-stage before/proposed recipes produce a
caller object byte-identical to the frozen production object. All raw
functions, bindings, pools and non-debug sections agree. The temporary
171,532-byte `.mdebug` provenance is explicitly audited, with per-run hashes
retained; it is not linked. This is a section-level dependent-object audit.
The second caller already has the correct interface.

The unchanged O2/g3/mips2/o32 profile, actual three-stage target Make, both
padders and separately assembled retail code agree. All 51 other raw and
padded functions and literal pools remain unchanged. Both baseline padded
objects are byte-identical to production; this owner has no retail jlabels.
Sixteen actual GNU links test four independent code/data placements across
19 relocation sites, including eight HI16/LO16 sites and libm/libc calls.
The Makefile, conversion rows and complete existing guard CSV are unchanged.

Independent original-ASM and C full links equal a predictor reconstructing
**every ELF byte with zero exclusions** and zero growth. Exactly 348 target
code bytes and 12 metadata bytes change, 360 total. The only canonical
definition change is the target's extent from 12 to 436. A two-position
symbol/string ordering change involving D_80084160 is derived solely from
the original-ASM reference link. All other definitions, loaded code, and
189,088 protected GameData bytes across 720 owners remain identical. The
rebuilt typed caller remains byte-identical.

## Behavioral evidence

- **8,790 cases per stream / 35,160 guest executions** cover all 109 natural
  target words, all 256 unsigned identities, all 131 lifetime remainders,
  gate equality and NaN boundaries, signed zero, four rounding modes, three
  valid output placements, outcomes and provider mutations. The original
  49-word factory and 11-word memcpy execute with bounded lower allocator,
  surface and math contracts. All public bytes, calls, payloads and ordered
  observations agree. There are 177 positively fired access-cut quads and
  six effective instruction controls. Private-home mutations are guest-only
  evidence, not portable native C behavior claims.
- **4,424 cases per stream / 17,696 caller executions** connect both full
  18-word original handlers to the target, factory and copy. Every caller
  word executes. Signed halfword extrema, float-height boundaries, both stack
  phases, all identities, query/allocation outcomes and provider effects are
  checked. All literal stream states agree.
- **4,315 cases at each O0/O2/O3 / 12,945 SDK32 executions** compile the actual
  qualified body with strict aliasing, no inlining and UBSan traps. An
  independent guest-checked protocol supplies all provider boundary vectors.
  Every public byte and boundary hash, all nine factory arguments and all
  16 payload bytes agree, including valid output aliases and retained-point
  mutations. Nine source controls fail, including the unsequenced candidate.

The 14-file tools packet runs before and after installation in the primary
tools root and an independently populated sibling overlay. Import/data
closure and report rows are compared without exclusions. Shared tools-check,
actual production Make, recount and strict image audits pass. Tools are
committed before consumer source, caller, documentation and pin. Graph refresh
retains all prior IDs; the final committed evidence bank is replayed.

Evidence: `conker/build/game-surface-effect-spawn-151cf898-n141-private`.
Suites: `tools.tests.test_game_surface_effect_spawn_151cf898_match` and
`tools.tests.test_game_surface_effect_spawn_151cf898_installed`.

The real dirty sibling, existing banks and unfinished candidates are
preserved. Codex is the sole writer; no advisory model calls were needed.
Host Release remains frozen. These bounded tests do not establish full
surface/allocator/math-engine behavior or host gameplay acceptance.
Continue the unmatched Game queue toward 90%; the pulsed overlay and
`func_151895F4` renderer remain private and uncredited.
