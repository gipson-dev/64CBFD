# Conditional bone command writer - 2026-12-22

## Two dispatch entries

In func_15033FE0, actor types 0x5A, 0x74, 0x7A and 0x8D call func_150343B0 at 0x15034164. Type 0x98 calls func_15034340 at 0x15034150. Each entry occupies its own 112-byte slot. The instruction streams match exactly. The extracted image has one direct call to each and no absolute pointers to either.

The signed byte at actor offset 0x1D1 selects the output. Zero leaves the cursor unchanged. Otherwise the writer emits command 6, rereads the byte, stores 200 times its value as a signed halfword and returns the cursor advanced by four bytes.

## Verification against 2b041b84

All 28 raw words match after two actor table relocations with no guard. A MIPS test executed the actual dispatcher and jump table with the downstream query and finalizer calls controlled. All 5,120 cases covered the five types, four slots and every signed byte. They checked the entry address, output, cursor, terminator and surrounding bytes. Native 32-bit builds tested all byte values over 64 slots at two optimization levels for 32,768 calls and rejected 12 mutations.

Make preserved all 1,475 object hashes, the map, ELF, patch CSV and 189,088 protected bytes. Only the language of func_150343B0 changed in the aggregate and Game progress files. The linked recount reached 5,590/5,590 exact with no address drift. Independent US ROM verification reproduced 67,108,864 bytes with SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No host-port build or gameplay claim.

## Reconciliation with [the frozen inventory](3626-assembly-ef2126c6.tsv)

Each original symbol still has its listed address and length. All 541 ranges (322,416 bytes) matched their frozen SHA-256 values in both the extracted image and the executable ELF sections. Matching by symbol against progress.csv found 80 conversions covering 20,100 bytes. The remaining 461 ranges cover 302,316 bytes and exactly exhaust the current assembly entries.

| Section | Remaining | Original triage categories |
| --- | ---: | --- |
| Game | 413 | 300 frame candidates, 41 leaf reviews, 22 register reviews, 21 handwritten markers, 8 entry reviews, 8 shared control, 6 exit reviews, 3 retained handwritten, 2 mixed code and data, 1 ABI review and 1 syscall |
| Init | 47 | 30 retained, 10 shared decoder, 5 shared diagnostics, 1 MMIO review and 1 bitmap review |
| Debugger | 1 | Retained handwritten entry |

These are screening categories. Compiler provenance still requires individual review. The two remaining assembly writers in generated_61490.c have private candidates. For func_15034420 six words differ in register allocation after splitting the signed halfword. For func_150344A0 nine words differ in the schedule of the scale load and actor address calculation. Neither candidate received credit.
