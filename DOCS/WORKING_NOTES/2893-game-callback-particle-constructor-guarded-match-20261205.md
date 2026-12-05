# Callback particle constructor guarded match

Date: 2026-12-05. `func_151B7328` replaces its false zero-return placeholder in
`conker/src/game/generated_1E37D0.c`, VA `0x151B7328..0x151B7678`, ROM
`0x1E47D8..0x1E4B28`. The complete body is **212 words / 848 bytes**, frame
**256 bytes**. It uses **28 expected-word guards**, with no inserted or omitted
words. All 19 relocation bindings are retained.

The five o32 words are a payload pointer, low-byte callback index, signed
32-bit payload length, low-byte priority, and context. The function builds a
28-byte request and a 12-byte initial header, asks `func_15147A80` to allocate
the record and a 16-byte payload prefix, then copies the initial header and
caller payload. It calls `D_8008FB90[index](record, record + 0x10)`. Callback
failure releases the record and returns NULL. Allocation failure returns NULL.
On success it submits a complete 112-byte particle packet and writes the
particle result through the saved original payload-header pointer. It returns
the record even if particle allocation returns NULL or the callback changes
the record's current payload pointer.

The request sets duration 300, flags 20, kind 16, mode 2, count 20, and copies
the template vector `D_800A5480`. Its six retained bytes and the initial
header's three retained bytes are carried without invented initial values.
The payload prefix type records the actual 16-byte data offset; only its
first 12 bytes are copied. The particle uses the four-word local palette
snapshot from `D_800AA460`, float RNG times 800 plus `D_800AA480`, a live
request-position snapshot, two separate global vector copies, and two parity
RNG calls. It initializes 103 bytes and leaves bytes `0x67..0x6F` untouched.

The raw C body already has the retail length, frame, saved-register lifetime,
call sequence and branches; 184 words match at the same index. Guards close
temporary roles, the unexposed flag cell `SP+0x4C` versus retail `SP+0x48`, a
six-word OR/incoming-home schedule, and two independent outgoing argument
stores around the final JAL. They preserve ordered floating multiply then add.
Twelve symbolic terminal segments cover all 212 original and raw words,
arbitrary ABI words, symbolic palette selection, arbitrary floating outcomes
and status, and arbitrary public/exposed-local callback effects. Eight
effective corruption controls reject changed data flow. The private cell
bijection is not a claim of identical raw physical fault order.

Fresh focused results:

- Guest reference: **448 cases / 1,344 executions** over retail, raw C and
  normalized streams; all 212 words reached, full request/header/particle
  bytes, callback indices and priorities 0..255, failures, four FP rounding
  modes, global/request mutations, saved-header lifetime, and guest-only
  incoming-home redirects. Raw mapped frames agree; normalized literal state
  and access traces agree.
- Separate SDK32 target/provider/five-word caller: **8,192 executions** across
  O0/O2/O3/LTO, direct and volatile function-pointer routes, strict aliasing,
  trapping UBSan, LTO type checks, all priority bytes, both modeled callback
  routes, failure paths, live request/global changes and saved-header
  redirection. Eight negative controls fail. Native checks observe the 103
  initialized bytes and copy all 112; the nine retained bytes are unspecified.
- Complete original **19-word `func_1506AC0C`**: 64 cases / 192 executions,
  including the object pointer, selector byte and three retained payload
  bytes, callback 0, size 8, priority 255, context 1, all parent words, and the
  full child. The unchanged caller's retail and frozen linked bytes agree.
- Original **115-word `func_15147A80`**: 32 focused cases exercise 84 words
  under this request's actual count/entry/resource/optional arguments. All
  11 original memcpy words execute, including the full 28-byte request copy
  and allocator mutation of the exposed request. Two negative controls fail.
  Allocator and bzero internals remain contracted; this is not whole-helper
  path coverage. The unchanged particle factory's previous 112-byte copy
  qualification is retained through frozen source/body/binding fingerprints.
- Both full padders equal independent original-assembly substitution; all
  16 raw and padded neighbors remain fixed, including the K&R definition
  `func_151B8370`. Raw data pools are fixed. `.reginfo` adds only CPR1 mask
  bit 11 (`0xD37F5 -> 0xD3FF5`); all other fields remain fixed.
- Sixteen GNU links across four carry seams preserve all 19 bindings for ten
  movable symbols. Literal normalized fault checks pass 292 first-access
  pairs, 292 sparse pairs, and 12 additional aliases (three reach faults),
  across 109 instruction sites. This is not every dynamic access cut.

The actual complete-owner Make recipes and independent baseline/reference
links pass. The zero-exclusion predictor accounts for **692 changed ELF
bytes: 654 code, 38 metadata**, with no growth. Only the target extent changes
from 12 to 848 bytes. Two closed symbol/string permutations involve seven
positions and derive from the independent original ASM link, rather than an
excluded metadata region. All **5,948 other named functions** and all
**189,088 protected data bytes** stay fixed. Predicted and production ELF SHA:
`dbfcaa9aedc6ad474c134565dc63164832a802d9c3e0a2bd2a0eae01c1dbcf19`.

Production uses one compiler invocation, three owner stages and a 712-object
audit. Fresh recount: **4,867 / 5,525 (88.09%)** overall; Game **4,194 / 4,852
(86.44%)**; Init 492/492; Debugger 181/181; zero drift and 658 different.
Another **106 accepted matches** reach 4,973 / 5,525, the 90% threshold.

The six-group public task is replayed before installation, after installation
and after commit in both the embedded and isolated sibling tools namespaces.
`make tools-check`, committed-byte and guard-prefix audits, source/body/binding
neighbor reuse, scoped Graphify retention, and preserved-bank checks pass.
The real dirty tools sibling, parked cache candidate N243/N192 and all earlier
banks remain intact. Tools are committed before the consumer pin. No remote
push or host build/launch is part of this task. Root README changes only its
two aggregate matching rows; detailed updates stay here.

Callbacks and RNG bodies are typed providers in this constructor suite;
existing callback qualification is retained, rather than counted as fresh
full-parent execution. The concrete FP backend uses masked SSE and is not
R4300 NaN-payload/trap, interrupt, timing or gameplay acceptance. Failed private
declaration, fixture import/layout and native-prefix screens are retained;
they are not production failures or accepted receipts. The wider 90% goal
remains active.
