# Note 3373 - Recursive display-list validation

`func_15040350` initializes the segment table and calls `func_150403C8`. The restored routine walks a bounded range or stops before G_ENDDL when the end pointer is zero. It follows aligned nested lists, tracks recursion depth, validates vertex and triangle commands and reports synchronization violations. Opcode reads account for host byte order. The alignment helper `func_150408CC` now returns the result used by the validator. Its nine instructions are unchanged.

## Switch tables and compiler

The 216-word IDO body uses an 80-byte stack frame. The 56 guards bind the validator table, adjust branches around the segment-table store, restore its delay slot and remap temporaries. The padded result matches the 217 retail words starting at ROM offset 0x6D878.

The compiler emits the existing interpreter table first. Retail places the validator at 0x80098960 and the interpreter at 0x80098A94. Tools commit `c4d4abe7` checks all 83 switch entries and the compact owner identities. The validator table was decoded from the retail binary at 0x23D420. Tests rejected modified targets in both tables and modified alignment padding.

## Evidence and limitations

Guest comparisons covered all 256 opcodes, both termination modes, nested lists, depth rollover, segment writes and synchronization errors in 1,064 cases. Native 32-bit C passed the same cases at -O0 and -O2. Diagnostic callbacks, the syscall and the refresh service were modeled at their call boundaries. No gameplay or hardware acceptance is claimed.

The independent prediction, mirror and production ELF agreed at `9fbb14b6264c6d904f665f9a4e886a819e648af542db1ed16073598200dd2ab9`. Only the validator slot and its symbol size changed. The previous placeholder used 20 bytes. All 5,925 other named functions, 1,454 other objects and 189,088 protected data bytes remained unchanged.
