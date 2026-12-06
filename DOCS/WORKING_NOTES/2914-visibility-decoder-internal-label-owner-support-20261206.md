# Visibility decoder: explicit internal-label owner support - 2026-12-06

The generated-object padder can now retain an explicitly declared interior `glabel` inside its complete owning C function. This removes a structural obstacle to recovering `func_150A6760`. The decoder remains private and uncredited; no production C body, original assembly, guard, layout, Makefile, object or ELF changed.

The actual production recount remains **4,886 / 5,525 (88.43%) total**, Game **4,213 / 4,852 (86.83%)**, Init 492/492 and Debugger 181/181. Address drift remains zero, 639 functions differ, and **87 more matches** are required for 4,973/5,525 and the 90% goal. This checkpoint adds **zero C matches**. Root README aggregate rows remain unchanged.

## Original owner boundary

The original decoder has 62 executable words plus two alignment NOPs in its 64-word slot. It occupies VA 0x150A6760..0x150A6858, with the slot ending at 0x150A6860, ROM 0xD3C10..0xD3D10. `func_150A67D0`, at parent + 0x70, is the repeated tree-node load inside that routine. It has no separate layout/progress row or original `endlabel` boundary. The production ELF represents it as an absolute symbol.

The raw generated source also contains an orphan three-word C stub for that interior label. Previously, the generated padder treated every `glabel` as a function boundary and therefore limited the parent to 0x70 bytes: **28 words**. It rejected the recovered 63-word C body before the full 64-word slot could be used. The generic padder accepted the same object by creating an overflow trampoline; acceptance there did not prove a direct in-slot layout.

The new optional declaration is:

```sh
--internal-label func_150A67D0=func_150A6760+0x70
```

It checks the original label address, a unique enclosing `glabel`/`endlabel` pair, positive aligned offset, absence of a separate original boundary, and absence of a separate compiled function body. It retains the original global function symbol at offset 0x70 with zero extent. Invalid metadata, stale offsets, chained owners and conflicting compiled bodies fail closed. Existing layout behavior remains unchanged unless the option is supplied. The original assembly is preserved verbatim; handwritten provenance remains unproven.

The option is documented and tested, including GitHub Actions. It is not enabled in the production Makefile yet: the C body and instruction correspondence still require qualification.

## Fresh evidence

- All 7,756 recorded live inputs and 7,684 frozen copies are audited. The only pre-documentation changes are the scoped padder, its new tests, tools README and tools CI entry. All 712 production objects and the linked ELF remain unchanged. The N266 1,865-pair private bank and six pinned N126 recovery files remain intact.
- Both tools namespaces pass 22 checks each: seven new ownership/object/CLI tests, five existing generated-PC16/guard tests, six generic word-patch tests, the disassembly local-label test and three repository-configuration tests. Namespace implementation checks run against the actual selected helper path. Repository metadata checks use the actual embedded or real sibling Git root, since the independent sibling overlay is not a Git repository. The real dirty sibling remains byte-for-byte unchanged.
- New fixtures independently assemble the expected MIPS object, verify identical whole-object output, exported function type/zero extent, signed HI/LO carry cases through six GNU links, labels inside padding, insertion and omission offsets, malformed metadata, conflicting bodies and stale CLI requests. No retail input is needed for these public tests.
- A fresh complete five-stage frozen Make recipe, with O2/g3/mips2/o32 unchanged and without the new option, reproduces the production owner exactly. A fresh independent whole-image link reproduces every production ELF byte with zero exclusions. ELF SHA-256 remains `527c3a21896ba444a5ba5a41b2fae383d29f6292e2949991ce7781caea720136`.
- For the actual decoder owner, the frozen old and current default emitters produce literally identical assembly. An alias-free private C owner has 16 compiled functions, with all 15 real neighbors and allocatable pools unchanged. Explicit ownership permits its 63-word frameless decoder to fit the complete 64-word slot. Both complete padders agree on this private owner. Both also agree on an independently assembled original-object substitution; the generic comparison restores only the original export metadata, without changing instructions or gaps.
- The complete original caller `func_1510FC34` is 59 words. Its JAL at 0x1510FCE8 passes the plane through A0 from S0; its delay slot stores the selected map entry. Fourteen continuation CFG states show no caller-saved decoder result is consumed. The later 42-word leaf `func_150F33F8` reads only A0 and RA. The literal ROM census again finds the one external JAL and one internal J, with no exact-word pointers. Computed pointers and the full production plane domain remain outside that census claim.
- Fresh bounded guest checks pass 432 cases across 13 streams, **5,616 executions**, including the original, eleven source variants and the alias-free owner. Every original executable word executes, all public bytes agree with the independent reference, and saved registers/SP/RA are preserved. Original access traces agree with the reference; every raw candidate still differs in all 432 cases. These are finite allocated-tree/list tests, not unrestricted alias, full native, fault-prefix, hardware or gameplay acceptance.

## Source experiments and remaining qualification

The earlier 63-word source from [Note 2777](2777-game-visibility-bitplane-private-flow-fit-and-advisory-audit-20261130.md) reproduces on the current baseline. Explicit remaining-bit branches produce 64 words; direct first-leaf entry produces 64; explicit shift-width masks produce 65; combining first entry and masks produces 66. A structured symbol-group loop, shared wrapped decrement, split bit-counter mask, unsigned bit counter and captured pre-decrement test remain 63 words. All measured forms remain frameless. These experiments change no production source or counts.

The owner investigation changes the next step: the C routine need not be forced into the incorrect 28-word subspan. Its complete slot can now be represented explicitly, with the interior symbol retained. A genuine match still needs a complete word/relocation correspondence, loop and alias/access proof, saved/return state qualification, appropriate SDK32 native checks, the actual selected Make route, strict image prediction, installation and production recount. Output agreement or slot fit alone is insufficient. No blanket normalizer or new retail word guards are added in this checkpoint.

The next proof should distinguish prefix initialization, tree traversal and output-node emission, retain signed cursor/tree/list offsets and the late null-output test, and account for all 32-bit shift behavior. The original inner label is a control-flow entry, not an ordinary separately callable C function. A candidate that uses alignment space must account for its function extent and every retained symbol in the full image.

## Working boundary

Private packet: `conker/build/game-next-function-150a6760-n267-private/`. Authoritative receipts are `feature-qualification-v24-*` for fresh namespace replays, `default-Make-and-image-v25.json`, `guest-progress-v22.json`, `interfaces-progress-v13.json` and `pre-input-audit-v26.json`. Older failed fixture revisions remain as diagnostics. Historical N126 writers were never rerun. Current-turn Claude calls: zero; the historical advisory is recorded in Note 2777.

Tools are committed before the consumer pin and documentation. The graph update is a scoped tools AST/document reconciliation that retains all prior IDs and C qualifications; it is not a full-corpus re-extraction. The host sibling has no applicable implementation change: this is an N64 object-layout utility. No host edit, build or launch was performed, and Release remains frozen. No remote push is performed. The 90% goal remains active.
