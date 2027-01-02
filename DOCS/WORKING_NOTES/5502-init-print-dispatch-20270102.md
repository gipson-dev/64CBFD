# Init print dispatch - 2027-01-02

The control flow of func_160021FC provided a reference for func_10002718
(dispatchInitPrintConversion). The Init function uses its own descriptor,
a shared numeric union and the o32 argument cursor. The explicit low-byte
mask keeps the wide _Litob prototype while reproducing the byte argument
in the two integer branches. The float sign comes from the first halfword
on big-endian MIPS.

IDO produced 420 words and seven bindings. Make binds the switch section
to jtbl_8002BFA4_init. All 52 entries resolve to retail destinations.
The other three raw bodies stayed identical. Dropping 296 guards left
two zero words after the function. Only the symbol size changed in the
object and linked ELF, from 1,688 to 1,680 bytes. The code image and map
after path normalization stayed identical.

scripts/verify-init-formatted-output.py exercises 356 guest output cases
and 114 guest floating-point cases. The SDK32 builds run the dispatcher
with the parser for 356 cases and check four integer conversions through
the _Litob call boundary at each of -O0, -O2 and -O3. The native argument
cursor models word arguments only. Unicorn raised a CPU exception during
integer formatting, so these checks do not claim execution of the full
integer arithmetic helper. The production count remains 5,919 exact.
