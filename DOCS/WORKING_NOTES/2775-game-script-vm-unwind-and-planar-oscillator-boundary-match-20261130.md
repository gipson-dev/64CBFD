# Script VM unwind and planar oscillator boundary match - 2026-11-30

Accepted production is **4,755 / 5,527 (86.03%) total**, **4,082 / 4,854
(84.10%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **772
different**. This adds **one direct C match**, not three. Two false C placeholders
are reclassified as handwritten assembly, and one real C boundary is added.
The total function inventory increases from 6,048 to 6,049; converted C functions
decrease from 5,528 to 5,527. **220 more** reach 90% at **4,975/5,527**. The wider
goal remains active. Tools commit `ae422d86d3e99d08dbb50b72b1f2d971a2e213a6` precedes source installation.

`generated_DAFA0.c` previously represented a handwritten interpreter and its
nonlocal unwind as zero-return C stubs. The original source explicitly marks
`func_150ADAF0` handwritten. Its 484-word body includes the saved-context epilogue
at `0x150AE0AC`. `func_150AE280` is six words that load and clear `D_800D3858`,
replace SP in the branch delay and jump backwards to that epilogue. It returns
through the saved interpreter RA, not its immediate caller, and preserves the
incoming V0. Restoring both through separate GLOBAL_ASM blocks preserves their
true execution model and gives **zero C matching credit**.

The old 55-word `func_150AE280` span also swallowed an independent C routine after
two alignment NOPs. `func_150AE2A0` occupies VA `0x150AE2A0..0x150AE35C`, ROM
`0xDB750..0xDB80C`: **47 words /188 bytes**, frame 40, all emitted directly from
semantic C under the unchanged O2/g3/mips2/o32 profile. There are **zero guards,
insertions or omissions**. The original owner ASM receives only label/endlabel
repairs; all 688 instruction annotations and ROM words remain intact. The layout
now ends the unwind slot atAE2A0 and adds the separate oscillator row. Existing
`func_150AE35C` and the unfinished `func_150AE36C` remain byte-for-byte unchanged
in raw and padded owners. The latter is still unfinished, not credited.

The oscillator ABI is `s32(PlanarOscillatorActor150AE2A0 *)`. A partial actor view
places its two phases at+0x178/+0x17C and planar outputs at+0x20/+0x28; the state
base is+0x170. This does not claim a complete actor layout or prove that these
outputs are velocities. Each phase advances with its own live timestep read,
then passes through `func_15144B68`. The routine reloads the phases around helper
calls and multiplies the two sine results by live coefficients before returning1.

The sole aligned literal callback is `D_800898B0[11]`, VA `0x800898DC`, ROM
`0x22E39C`; the 25-entry registry and physical pointer agree. No aligned direct
JAL targets the oscillator. The actual 13-word dispatcher at
`0x15132244..0x15132278` supplies the actor in A0, skips index0 and expires an
actor only for a zero callback result. The earlier parent gate is a precondition;
this is not a full-parent acceptance claim. The two actual unwind JAL windows
at `0x1509F9A8` and `0x1509FBB4` both have NOP delays and are tested explicitly.

`D_8009F750/754/758/75C` are backed Game data with exact original words
`3D851EB8/3D463F14/40458107/40BD3F7E`. `D_800BE9A4` and `D_800D3858` are absolute
symbols without allocated ELF backing; they denote mutable guest RAM, not
invented ROM constants or zero-initialized storage.

Acceptance evidence:

- Complete raw owner: the 484-word interpreter, six-word unwind and 47-word C
  routine independently equal original assembly and ROM. Both padders preserve
  complete text, function extents, relocations and the two unchanged C neighbors.
  The generated padder retains original jump-label symbols that the generic
  padder lacks; that symbol-only distinction already exists before this change.
  Paired raw intermediate objects differ only in `.mdebug`; every other raw
  section is identical. Full intermediate hashes and debug differences are
  retained in `raw-metadata-audit.json`. Their code/relocations/extents/pools
  agree, and the padded owners and complete ELF images are byte-identical.
- The actual five-stage Make recipe performs preprocessing, IDO compilation,
  GLOBAL_ASM postprocessing, padding and GNU assembly. Private source/ASM
  redirects are explicit. Installed Make automatically discovers GLOBAL_ASM,
  rebuilds only this owner and produces the exact predicted padded object.
- **662 independent guest cases /2,648 executions**, all 47 words, mutable helper
  effects, five-global address aliases, signed zeros, subnormals and modeled
  exceptional values. **78 access-cut triplets** and eight effective instruction
  regressions pass. All four streams agree in complete modeled state and trace.
- **24 actual callback-window cases /96 executions**, with index0/11, flags,
  stack phases and provider mutations; result1 retains the actor.
- **192 saved-context cases /768 executions**, entry and both real JAL windows,
  saved stacks on both sides, two stack phases, restored RA/S0..S7/GP/FP and six
  even FPRs. Five effective unwind regressions are rejected. This is not a claim
  of complete script-interpreter semantics.
- **192 connected wrap cases /768 executions**, actual 24-word retail helper,
  independent iterative binary32 reference, all 24 helper words reached, bounded
  terminating finite ranges. Sine remains a typed opaque provider; no hardware
  FCSR, NaN payload or unbounded phase-loop claim is made.
- Exact SDK32 source compiled in separate target/caller/provider translation
  units at O0/O2/O3: **363 cases per wrapper/profile /2,178 calls**, plus 1,089
  selector-zero bypasses. Strict aliasing, LTO ABI checks, binary32 SSE and
  trapping UBSan pass; all 384 actor bytes and five live globals are compared.
  Seven effective source regressions are rejected. All256 flag/padding patterns
  are included. Synthetic actor/global overlaps are guest-only: they do not
  represent simultaneously valid aggregate and scalar native C object lifetimes.
  The rejected optimized overlap fixture and intentionally equivalent native
  cached-timestep control are retained privately, not hidden as production bugs.
- **Sixteen GNU relocation links** qualify complete owner entries and signed
  HI/LO seams. All688 padded text words equal the independently reconstructed
  mixed owner, including its unchanged unfinished neighbor; this is not a claim
  that the entire owner is now retail-exact.
- Independent original-ASM and proposed-C complete ELF links agree. A separate
  predictor reconstructs **every ELF byte**, including five finite symbol/string
  ordering cycles, two extent updates, the new function symbol, all section
  geometry and alignment padding. **Zero exclusions**. The ELF grows32 bytes;
  code changes1,630 bytes within the declared2,156-byte restoration window. Other
  loaded bytes, all other canonical definitions and protected 189,088 Game data
  bytes/720 owners remain exact. The guard CSV and compiler profiles are unchanged.
- Four fresh preinstall tests pass in each selected tools root, followed by three
  installed tests in each root. Import and data closures, task fingerprints and
  all printed reports agree without comparison exclusions. The isolated overlay
  uses frozen dependencies; the real dirty sibling is read-only and preserved.
  Shared `make tools-check` passes. Frozen inputs:4,958, immutable copies:4,529.

The source SHA-256 is
`1751ba8afe5bd905afcec3611749b57972e1a7c99eb0adb7f18abf07133d8737`.
The accepted padded owner is
`40cc6ffe74afd1d256bda669748133d1a3f58a4200d1b86d23475b23d2352b43`;
the strict predicted ELF is
`e717755ce02e644bbdddccad8f17ccb283a1a6a9827b7d4073ab596a23b26f70`.
Detailed receipts remain in ignored
`conker/build/game-vm-unwind-and-oscillator-150ae280-private/`.

Graphify receives a scoped AST refresh with old-ID retention. Superseded C
placeholder nodes become historical references; active handwritten definitions
carry zero C credit. The real oscillator is the single new credited C definition.
This is not a full-corpus graph extraction. The root README has aggregate rows
only. No host-port files/builds or frozen Release artifacts change. Claude calls: 0.

Next: audit the adjacent 145-word `func_150AE36C` from the committed bank, using
the corrected caller/owner boundaries. Keep `func_1514EECC` parked and the 90%
goal active. Continue one qualified owner at a time.
