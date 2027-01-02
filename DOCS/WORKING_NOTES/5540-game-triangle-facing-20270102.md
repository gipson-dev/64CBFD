# Triangle facing test

[trianglePassesFacingTest](../../conker/src/game/generated_13BB20.c#L61)
(`func_1510E670`) now emits all 77 words directly. Indexing the table
without an entry pointer makes room for a local Y component after the
three vectors while preserving the 88-byte frame. The negative test
preserves the original results for zero and unordered comparisons.
A missing offsets pointer still returns zero.

Only words 62, 63 and 65 changed in the raw object. All three bindings
and the other 13 functions stayed intact. The fitted object, private
ELF and linked binary matched baseline. The map matched after normalizing
the private input and output paths. Production retained 1,502 object hashes.

Run [the verifier](../../scripts/verify-triangle-facing.py) in WSL.
It compiles current C using the Make command and checks all 77 bound
words against retail. The guest replay covers 271 cases, nine cases
across three caller windows and 100 memory access boundaries. Native
32-bit tests exercise 183 cases each at -O0, -O2 and -O3. Five negative
controls cover the normal component, zero, NaN, winding and vertex offsets.
This replay does not establish live gameplay or hardware FCSR behavior.

Game reaches 4,590 direct matches. Overall 5,225 functions now match
directly, leaving 694 guarded functions and 64,833 guard rows.
