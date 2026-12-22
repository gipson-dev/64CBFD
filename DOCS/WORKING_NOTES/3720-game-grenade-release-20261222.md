# Grenade release - 2026-12-22

func_15063B64 uses attachment key 100 for actor IDs 0x75 and 0xB1 and key 44 otherwise. If the attachment is present, it submits an owner, a position and a one-based actor slot to handler 11. The position comes from joint four when a palette exists and from the actor otherwise. After the release call it reads the current player record, decrements a nonzero grenade count and clears the byte at 0x11A.

All 63 words and six relocation bindings match without guards. The build retains the existing jtbl_800997A0 binding and the separate compiler settings for func_15065A5C. The MIPS harness ran 7,200 cases from func_15065A5C and func_15194BF0 at 0x1506A0A0 and 0x15194D68. It used the linked attachment search, both matrix formats, the dispatcher and its actual handler func_1506AB7C. Controlled endpoints at func_15103E40 and func_150836CC checked the submitted parameters and simulated a change of player record. The native 32-bit harness ran 131,072 cases at two optimization levels and rejected 16 mutations.

The production build preserved all 1,475 object hashes, the ELF, map, guard CSV and 189,088 protected bytes. All 5,664 converted functions matched with zero address drift. Of these, 3,958 have no guard CSV entry. The complete 67,108,864-byte US ROM matched retail SHA-1 4cbadd3c4e0729dec46af64ad018050eada4f47a. No gameplay or host-port test was run.
