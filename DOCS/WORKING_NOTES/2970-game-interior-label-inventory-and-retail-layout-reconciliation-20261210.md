# Interior labels and retail layout inventory - 2026-12-10

The bounded **27 absolute C placeholders / seven missing layout names** audit
is complete. All27 are interior labels in the preserved original assembly.
They gain no standalone function rows, defined-symbol tags or C matching
credit. Six already-counted routines now have explicit retail-layout rows;
the Init layout name now agrees with its existing semantic source name.

The actual production result stays **4,936 / 5,527 (89.31%) total**, Game
**4,263 / 4,854 (87.82%)**, Init492/492, Debugger181/181, zero drift,
591 different. **39 more matches** reach the current90% threshold4,975.
This checkpoint changes zero executable or ELF metadata bytes. The wider
matching goal and N324 type/copy deferral remain active.

## Original label and caller protocol

The frozen census examines all352 original top-level assembly files and
387,188 annotated words. Each of the27 omitted numeric C names has one
zero-return C stub and a12-byte SHN_ABS ELF symbol. Each original label lies
strictly inside a routine with its own entry/endlabel; it has no independent
stack-frame entry or endlabel. All observed literal jumps to each label
come from its own enclosing routine, and no original literal JAL targets it.
The complete five implicated original files contribute4,376 words checked
against the pristine ROM. Computed callers are not excluded by that scan.

The decision follows the original live-register/control-flow protocol, not
the existence of a generated C stub. For example, `func_150A717C` consumes
the enclosing routine's F8/F19 and loop registers, then shares its epilogue.
Its enclosing `func_150A70C0` correctly keeps all66 words through71C8.
The helper rooted at15018500 returns through savedS4, inside its actual
parent protocol; its interior labels cannot be called as ordinary C stubs.

| Original file | Enclosing routine | Interior names kept within it |
| --- | --- | --- |
| `conker/asm/45880.s` | `func_150183D0` | `func_15018470`, `func_150184B8` |
| `conker/asm/45880.s` | `func_15018500` | `func_150185D4`, `func_1501863C`, `func_150186A0`, `func_150186B0` |
| `conker/asm/D3040.s` | `func_150A5B90` | `func_150A5C88` |
| `conker/asm/D3040.s` | `func_150A5E44` | `func_150A5FA4`, `func_150A60C4` |
| `conker/asm/D3D10.s` | `func_150A6860` | `func_150A6A5C`, `func_150A6E3C`, `func_150A6F2C` |
| `conker/asm/D4450.s` | `func_150A6FA0` | `func_150A7068`, `func_150A7080` |
| `conker/asm/D4450.s` | `func_150A70C0` | `func_150A717C` |
| `conker/asm/D4450.s` | `func_150A71C8` | `func_150A72B4` |
| `conker/asm/D4450.s` | `func_150A7360` | `func_150A745C`, `func_150A74CC` |
| `conker/asm/D4450.s` | `func_150A751C` | `func_150A769C` |
| `conker/asm/D86A0.s` | `func_150AC9C0` | `func_150ACB28`, `func_150ACB50`, `func_150ACBD8`, `func_150ACBF8`, `func_150ACE08`, `func_150ACEC4`, `func_150AD264`, `func_150AD2F4` |

Six further `D_150A75BC`, `D_150A75F0`, `D_150A760C`, `D_150A7624`,
`D_150A763C`, `D_150A7654` source stubs are continuations within150A751C.
The original places their addresses inV0 and jumps to150A76F0, which returns
throughV0 with live FPR/GPR state. They are absent from both the progress
and layout inventories. They do not inflate the exact count. Their false
C bodies stay untouched until an enclosing-owner restoration can handle
the whole protocol together. No such restoration is credited here.

## Six layout splits and one rename

The actual map progress already contains these separate functions. The old
layout ends their preceding routines at the following entry, crossing the
missing function's range. Only those preceding ends and explicit rows are
changed; 151F2890/151F2960 also crosses an owner boundary. These are retail
slots, including any inherited unlabelled tail words, not newly inferred
extra entry points.

| Existing function | Existing owner | Correct retail slot | Words | Progress language |
| --- | --- | --- | --- | --- |
| `func_15043A00` | `game_70200` | `0x15043a00..0x15043a20` | 8 | c |
| `func_1507E7E4` | `generated_AB760` | `0x1507e7e4..0x1507e908` | 73 | c |
| `func_150ADA20` | `game_DAE50` | `0x150ada20..0x150ada68` | 18 | asm |
| `func_151F2960` | `game_21FC90` | `0x151f2960..0x151f2ba8` | 146 | c |
| `func_151F2DFC` | `game_21FC90` | `0x151f2dfc..0x151f2e4c` | 20 | c |
| `func_151F3C1C` | `game_21FC90` | `0x151f3c1c..0x151f3c34` | 6 | c |

`func_1001DA28` is renamed only in the layout to the existing
`n_alSynGetOutputLPRef`, with its1001DA28..1001DAA0 interval unchanged.
The seven names were already present in current progress; no source,
symbol assignment, conversion row, language or denominator changes.

The proposed layout has6,051 rows, up from6,045, and agrees **field for
field across all6,051 rows** with a fresh execution of the existing frozen
layout generator against actual frozen map progress. Its six affected
owner groups are qualified explicitly; every other owner's filtered
layout rows are unchanged. The sixD_ continuations are not part of these
six genuine-function rows.

## Object, image and production evidence

An actual private Make rebuilds the four affected padded owners with their
existing compiler profiles. The MIPS3 PRNG profile and unoptimized libaudio
profile are retained; an initial uniform-O2/o32 preflight assumption was
rejected before any build. A separate preflight caught a spaced absolute
Make variable; the accepted invocation uses a relative path. The accepted
receipt is `make-inventory-v7.json`, not the stoppedv4/v6 preflights.

Both old/new generic padding runs agree for all four complete owners,
including AB760 whose normal route uses original-assembly layout. The two
other layout owners are already excluded from generic padding by the
existing Makefile. All1,455 recorded objects are byte-identical; pools,
neighbors, guards and relocation records stay fixed. A separate1,454-input
GNU link reproduces every byte of the frozen3,254,416-byte ELF with no
substitution, permutation, exclusion or metadata exception.

Production uses the **normal dependency graph**, performing695 actual IDO
invocations with no force-old overrides and exactly the previously captured
commands/profiles. The complete ELF, map and all four progress files stay
byte-identical. A subsequent ordinary Make is ready with zero additional
IDO invocations. Native parallel post-audit rehashes all14,385 anchored
inputs: only `conker/retail_layout.us.txt` differs. All source functions,
headers, original ASM, guards, symbols, tools and1,455 objects stay fixed.
The358 files in the actual dirty sibling tools checkout remain untouched.

The shared tools checks pass fresh. Prior guest/native/ABI function suites
are explicitly reused by unchanged source, object and whole-image identity;
no fresh gameplay or hardware claim is made. No new tools helper or consumer
tools pin is needed. Codex is the sole writer; Claude calls0. Host scope is
project metadata only, so no host edit, build or launch is applicable, and
Release remains frozen. No push.

ELF SHA256: `cbc8ea4e20aee8ef3c5deb332ed55c05cdc32b5a61788ad7e4807cde74a57b3b`.
Layout SHA256: `cbf064c7f172c86c6ae7d9927d08a2f1778d40f8f8360b46219bfbf4346b74f6`.
Pre-install evidence bank: `private-bank-v9.zip`,63 independently read-back
members, SHA256 `ec85a7dabed588e56ffe9da6ce06312c3a83390bc63bb4921a79602a83e4f91d`.
Packet: `conker/build/game-function-inventory-n327-private/`; primary receipts
are `census-v2.json`, `inventory-qualified-v3.json`, `span-controls-v5.json`,
`make-inventory-v7.json`, `production-Make-v10.json`, `production-audit-v11.json`.

- [x] Classify the27 absolute C stubs and the six custom continuations.
- [x] Reconcile the six real missing rows and Init rename with all6,051 progress entries.
- [x] Qualify complete owners, normal production Make and unchanged complete ELF.
- [ ] Resume Game matching at the1519D030/1519D240 owner; keep N324 private.
- [ ] Reach and independently recount the total90% matching threshold.
