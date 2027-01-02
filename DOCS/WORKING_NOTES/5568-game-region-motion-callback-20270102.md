# Region transition and moving-piece callback

In func_150C79BC the Z coordinate is now initialized at the start of the
block that uses it. The X and Y assignments still precede it. The C gates,
helper calls, random draws and reloads after transitions remain unchanged.
See [Note 2981](2981-game-region-motion-callback-guarded-match-20261211.md)
for the original callback and dispatcher contract.

The compact object retains the 96-byte frame and 181 words. All changes
are within words 15 through 64. Seventeen previously guarded positions
now match and three previously direct positions require guards. The net
change is 91 to 77 guards, with 104 direct words. Game uses 59,507 rows
and the full ledger uses 64,767. This function remains guarded.

Run python3 -B scripts/verify-region-motion-callback.py under WSL with
the Note 2981 baseline available. The verifier recompiles the current
source, checks all bindings and undoes the independent instruction
reordering before applying the original register and stack mapping.
Both the ledger and the independent mapping must reproduce the fitted
object, whose bound instructions must match the original ROM window.

The harness checked 730 guest cases, 83 access cuts, 1,460 dispatcher
cases and 703 native cases per profile at -O0, -O2 and -O3. All nine
mutated native bodies failed as expected. Invalid conversions and sparse
indices are guest-only. Helpers are modeled. No gameplay execution or
floating-point exception state equivalence is claimed.

The seven-function fitted object, private ELF and binary matched the
previous checkpoint. Production preserved 1,502 object hashes, the ELF,
binary, map and progress file. All 5,919 converted functions and the US
ROM remained byte-exact.
