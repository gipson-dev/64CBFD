# Vertex RGB collector direct byte match - 2026-11-29

Accepted production is **4,743 / 5,528 (85.80%) total**, **4,070 / 4,855
(83.83%) Game**, Init **492/492**, Debugger **181/181**, zero drift and **785
different**. One exact C function is added. Conversion rows and denominators
are unchanged; **233 more** reach 90% at **4,976 / 5,528**. The goal stays
active. Tools commit `4c86579f32bf86ebb066314959c54698f934aa06` preceded source installation.

`func_15012C84` in `conker/src/game/generated_3FC60.c` now emits all **149
retail words / 596 bytes directly from semantic C**, with no guards,
insertions, omissions or profile changes. The body equals the complete slot,
VA `0x15012C84..0x15012ED8`, ROM `0x40134..0x40388`; there are no frame or
alignment words. The owner's existing retail profile is **O2 without g3**.
The historical function name is retained and its comment describes behavior.

The routine appends vertex RGB bytes at offsets 12,13,14 of each 16-byte SDK
Vtx to the three-byte color array referenced by `D_800BE510[0]`. It reloads
the destination pointer and unsigned16 cursor `D_800BE528` for each component,
then increments and narrows the cursor after blue. These fresh accesses
preserve changes caused by overlapping source, output, pointer or cursor
storage. Zero count performs no data access. The peeled prefix and four-way
unrolled loop are emitted by the unchanged compiler profile, not handwritten
assembly or replacement machine words.

Both globals are pinned **SHN_ABS runtime bindings**, not byte payloads in the
linked ROM data section. No zero-initialization guarantee is invented. The
original parent allocates color storage and initializes the cursor before
dispatching the collector. The complete original **309-word parent
`func_150127B0`** has exactly two aligned direct JALs, at `0x15012914` and
`0x150129CC`; neither consumes the target's V0 or F0 result. The former loads
a full 32-bit count and the latter loads an unsigned halfword. The supported
interface is **`void(const Vtx *, u32)`**. No historical C spelling or absence
of computed routes is claimed.

Raw C and original assembly have identical instructions and bindings. That
literal equality establishes the same machine behavior for all register and
memory states, including the incidental peeled-loop V0 value; it is not
turned into an invented C result. No huge portable C array or complete
billions-of-iterations execution is claimed. Finite concrete tests supplement
the complete-word equality and independent relocation checks.

Per selected-tools-root preinstall replay:

- **668 guest executions**, 334 cases on original and raw streams, cover
  all 149 words and match complete register/FPR/HI/LO state, physical memory
  and every memory access. An independent sequential-byte model checks RGB
  order, fresh pointers/cursors, unsigned16 wrap and output bytes. Counts
  zero through twenty exercise all peel classes and back edges. Cases cover
  source overlap, cursor overlap, output changing its own base pointer,
  signed-boundary cursors and a null input at count zero. Four huge-count
  cases stop at measured unmapped-read boundaries rather than pretending to
  complete the corresponding loops.
- **134 access-cut pairs** compare literal state and access prefixes.
  Effective mutations reject the red offset, signed cursor load and cached
  base pointer. **210 original caller-window executions/probes** cover both
  JALs, their 12-word and 9-word windows, zero/nonzero counts and null first
  lists. Fullword/unsigned16 width probes stop at the call boundary. This is
  a complete parent channel census and bounded window execution, not execution
  of every path through the entire parent.
- **1,161 SDK32 executions**, 387 at each O0/O2/O3, compile the exact semantic
  body with a separate caller TU, strict aliasing, LTO and trapping UBSan.
  SDK Vtx size/offsets, color size, pointer width and unsigned16 cursor are
  asserted. All 65,536 output color entries and all pointer-table entries
  are checked, including counts 65,535, 65,536 and 65,539. Three complete C
  mutations fail. Pointer/cursor overlap tests belong to the guest qualification;
  those artificial layouts are not claimed as portable native C cases.
- Both complete-owner padders agree, preserving all **three raw and padded
  neighbors**, pools and every prior guard byte. This includes the previously
  guarded display-list color collector. Actual GNU Make runs its unchanged
  three-command recipe without new diagnostics. **16 actual GNU links** cross
  four HI16/LO16 data seams and four entry placements; original/raw/generic/
  generated bindings agree. The qualified raw object is immutable, while
  fresh Make output checks every non-debug section and the complete padded
  object so compilation timestamps cannot masquerade as source changes.

An independently assembled original target inside the unchanged complete
owner produces the same object and full ELF. The strict prediction accounts
for all **445 changed bytes: 422 code bytes and 23 metadata bytes**. The
target size changes from 8 to 596. The explicit adjacent symbol/string cycle
is `D_800BE510, D_80099220, D_800E0A30` to
`D_80099220, D_800E0A30, D_800BE510`; named definitions, addresses and extents
remain unchanged. There are no excluded bytes/sections. All other function
bodies, objects, addresses and **189,088 protected Game data bytes / 720
owners** are unchanged.

The packet has **16 task files and twelve immutable qualified snapshots**.
Primary and independently copied tools roots each pass four fresh preinstall
checks (eight total), with selected-root imports and data reads checked.
Native Windows verifies all **4,697 inputs / 4,267 frozen snapshots** before
each replay; nonce/hash-bound receipts preserve the full WSL fallback and
reject wrong-root, wrong-manifest, stale and wrong-phase controls. The source
absent from the preceding source-input map was verified against the recorded
Git commit and frozen before compilation. The private extracted assembly slice
is frozen separately, with its instruction words checked against the retail
ROM; it is not a tracked Git source. The previously fingerprinted padded owner
is also materialized in the target snapshot.

Each root passes two installed checks (four total): **334 fresh production
ELF/object/model executions**, plus explicit fingerprinted reuse of eight
immutable qualification reports. Reused reports are not fresh executions.
Shared tools checks, production Make, the actual ELF recount and the
all-input/changed-object audits pass. The real dirty tools sibling remains
unchanged. No Claude calls are needed for this direct match.

Graphify receives a scoped AST refresh retaining every incoming ID and proof/
classification field after actual hook producers terminate; this is not
full-corpus extraction. Local tools and consumer commits and the immutable
bank are retained under `conker/build/game-vertex-color-collector-15012c84-private/`.
Root README changes only two aggregate rows; five short indexes link here.
Host applicability is sampled read-only; no host edit/build/launch is made,
Release remains frozen and nothing is pushed. Keep `func_1514EECC` parked
and preserve the existing mixed-boundary handoffs.
