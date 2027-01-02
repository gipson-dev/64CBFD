# Init floating-point digit layout - 2027-01-02

The Debugger reference func_16002DE4 identified by Note 5499 provided
the control flow for func_10001AA8 (layoutInitFloatingPointDigits).
Init retains struct246, memcpy, and its own zero digit. The formatter
func_10001550 calls this helper with a format code, digit buffer, signed
digit count and exponent. The helper lays out fixed or scientific output
and assigns zero padding to the appropriate segments.

Both IDO profiles preserved the other six functions. The primary raw
object supplies all 369 instructions and seven relocations. Its frame
is 32 bytes. The 370th word is zero alignment before init_2070.
No edits to Make or the padder were needed. Removing 278 guards reduces
the ELF symbol size from 1,480 to 1,476 bytes. Parsing the ELF32 symbol
tables confirmed this field accounts for the entire object and linked
ELF differences. The private linker map matched after normalizing paths.
The code image and all 5,919 linked comparisons stayed identical.

The extended scripts/verify-init-float-formatter.py checks the raw and
fitted helper, its bindings, the complete ROM slot and the formatter's
call. Its 2,040 guest cases exercise the parent formatter. The SDK32
harness includes both C bodies at -O0, -O2 and -O3. All profiles passed.
