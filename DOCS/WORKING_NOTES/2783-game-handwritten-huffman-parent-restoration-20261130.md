# Original handwritten Huffman parent restoration - 2026-11-30

`func_151F8994` and `func_151F8B4C` are restored from zero-return C
placeholders to their original handwritten assembly. Their complete **110
and 105 words** match retail, with **48-byte frames**, no alignment tails,
no guards and the unchanged O2/g3/mips2/o32 owner profile. Canonical function
names, custom child registers, signed trapping instructions and both saved
RA words are preserved. [Note 2461](2461-game-handwritten-huffman-pair-restoration-20261115.md)
had already identified these two handwritten decoder parents.

This restores **two assembly functions with zero new C-match credit**.
Fresh production is **4,760/5,525 (86.15%) total**, **4,087/4,852 (84.23%)
Game**, Init **492/492** and Debugger **181/181**; zero address drift and
**765 different C functions**. The numerator remains 4,760. The percentage
changes because two false C placeholders now have the correct assembly
classification. **213 further C matches** reach 4,973/5,525 and the active
90% goal. [Note 2782](2782-game-actor-movement-reset-byte-match-20261130.md)
is the preceding accepted checkpoint.

## Original interface and behavior

The pair/sign parent spans VA `0x151F8994..0x151F8B4C`, ROM
`0x225E44..0x225FFC`, 440 bytes. A0/A1/A2/A3 supply a byte cursor,
bit-counter pointer, bank and output index. Four incoming stack words supply
escape width, output limit and the two output-cursor pointers. It decodes
pairs, expands escapes, reads signs for nonzero values, advances halfword/sign
outputs and writes back the bit and output cursors. V0 returns the index.

The quad/sign parent spans VA `0x151F8B4C..0x151F8CF0`, ROM
`0x225FFC..0x2261A0`, 420 bytes. Its seven argument words are the same
first four, followed by the bit limit and two output-cursor pointers.
It expands a nibble into four halfwords, reads four sign bits, rewinds unused
bits and the byte cursor, and stops at the bit limit or output index 576.
The temporary sign-byte store and ordered final stores remain intact,
including output aliases exercised by the bounded model.

Both parents call the authentic 47-word `func_151F8870` pair decoder and
13-word `func_151F892C` bit reader. Child calls pass state in A0/T0,
S0/S5 and S1. Original ADD/SUB/ADDI traps remain distinct from unsigned
arithmetic. No shared header or ordinary C declaration is invented.

The full aligned input census finds one JAL per parent in original
`func_151F63C4`: ROM `0x223C98` /VA `0x151F67E8` and ROM
`0x223D34` /VA `0x151F6884`. It finds no literal entry pointers or direct
J targets. Actual setup windows supply eight/seven argument words and store
V0 into the output-index home. This does not establish absence of computed
references or execution of the whole enclosing caller.

## Qualification and production acceptance

- Actual five-stage Make reproduces the before owner byte for byte. Both
  padders agree across all six owner entries; four neighbors and all pools
  remain unchanged. Raw owners have no data pool; padded owners consistently
  contain an empty data section. No initialized bytes are added.
- **16 independent GNU links** cover four code/data groups and HI16/LO16
  carry boundaries. Both padders and Make agree with original assembly.
- **4,352 guest cases through four streams /17,408 executions** connect
  both original children and compare an independent byte/bit/output model.
  All 215 parent and all 60 child instructions execute. Streams agree in
  complete modeled lower-32-bit registers, FPRs, memory, access traces and
  calls. Cases cover table/tree paths, every packed value, escape widths,
  bit offsets, limits, stack phases and output aliases.
- **298 fired access-prefix sets**, **nine signed arithmetic trap cases**
  and **six effective instruction controls** pass. LWL/LWR model logical
  big-endian aligned-word reads; no hardware bus, CP0 exception-state or
  full 64-bit register claim is made.
- **40 executions** connect authentic setup/result windows to the complete
  parents and children. Three controls reject a wrong bank, wrong output
  cursor argument and missing result store. All modeled saved registers and
  FPRs survive. Full caller/gameplay/hardware acceptance remains separate.
- Independent original-ASM and candidate full images agree. The separate
  predictor accounts for **all 638 changed ELF bytes**, **zero exclusions**,
  no growth and no symbol/string permutation. Only the two slots and their
  extents change. All **189,088 protected data bytes /720 owners** remain
  at their addresses. Three image controls reject changed parent code,
  neighbor code and target extent.
- Four fresh pre-install tests pass per selected tools root, with six equal
  reports and exact imported/opened dependency bytes. Installed tests execute
  actual production object/ELF streams; unchanged owner/image/rebase evidence
  is explicitly pinned and reused.
- Production compiles only `generated_225D20`. The ELF equals the strict
  prediction; the CSV changes exactly two language fields from C to assembly.
  All other source/header/compiler/object/layout/guard pins stay fixed.
  `make tools-check` passes. Existing duplicate Make recipe warnings remain.

The first isolated replay exposed four older decoder dependencies absent
from the frozen overlay. Exact working bytes were added after verification
against the original tools commit, with configured CRLF/LF serialization
recorded separately. Both roots then passed without an import fallback.
The first harness reread the ROM per execution; its replacement caches the
same frozen helper bytes once.

Committed replay checks live proposals against exact qualified bytes and
verifies all four Git blobs modulo configured CRLF-to-LF conversion. Line
ending serialization does not loosen compiler or ASM byte pins. Before
snapshots and qualified instruction bytes remain immutable.

## Reproduction and continuation

Production ELF SHA-256:
`73314958f3a5a7e7eaebb258a8d7d826fa626bc2a63fce552f9b642ce5e4a584`.
Ignored packet/bank:
`conker/build/game-huffman-parents-151f8994-n132-private`.
From the consumer root in PowerShell:

```powershell
& 'C:\Users\grego\AppData\Roaming\uv\tools\graphifyy\Scripts\python.exe' -I -B -X utf8 conker/build/game-huffman-parents-151f8994-n132-private/run_pair_native.py installed
```

Tools are committed before the consumer. The immutable bank and post-commit
both-root replay check exact accepted commits, proposal Git content, six
documentation files and the compressed/decoded graph fingerprint. Simulated
documentation/ELF drift, counterfeit bank documents, stale HEAD and corrupt
graph archive must reject without real file changes.

Graph publication retains every old ID and records two current handwritten
definitions with zero C credit. It is scoped, not full-corpus re-extraction.
README changes only aggregate rows. The separate 958-word `func_151F8CF0`
stays unrecovered. Resume genuine C matching; `func_1517F564` is a next
screen. The unresolved viewport initializer `func_15015FBC` and other
private candidates remain uncredited.

Native C qualification does not apply to original assembly protocols. The
frozen host Release and dirty sibling tools checkout are preserved. Zero
Claude calls are needed for this restoration. No push is performed.
