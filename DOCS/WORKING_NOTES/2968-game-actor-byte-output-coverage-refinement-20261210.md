# Actor-byte output coverage refinement - 2026-12-10

The `func_15162510` fixtures now assert actual coverage of all256 actor output
byte values. The previous corpus initialized all256 byte-valued bases, but
its per-byte callback mutations overwrote some bases before use. That proved
the initialized input set, not the blanket output-coverage label. The original
label overstated the measured outputs; the pinned old receipts are retained
as superseded evidence for that claim.

The dedicated byte sweep now disables those mutations. The separate Cartesian
corpus retains all callback mutation modes, live field/pointer updates, both
stack phases, conversion boundaries and guest aliases. The guest fixture
collects the original MIPS actor bytes and asserts that the observed set is
exactly0..255. The native C program maintains its own256-entry observed-output
array and fails if any value is missing. This assertion runs at O0/O2/O3 with
all previous sanitizer/aliasing/LTO settings, including float-cast-overflow.

Fresh guest40 passes1,154 cases/3,462 original-raw-padded executions and reports
**256 distinct observed actor output bytes**. Fresh native41 passes360 cases
per profile/1,080 runs, with its actual C coverage assertion; all8 ordinary
defined C controls still compile and fail explicit checks. The goldens change
to SHA256
`db48cc36128cca74e7a729bc431af9c59b1e94299102ec1896145182653bb097`.
The original dispatcher/provider, ABI, rebasing and access-cut scope remains
as described in [Note 2967](2967-game-sine-driven-actor-byte-callback-direct-match-20261210.md).

The public guest/native fixtures, fingerprint seal selector and manifest are
updated. Fresh six-test suites run in both embedded and owned sibling
namespaces; shared checks and unchanged prior helper hashes are checked in
both. Production C, headers, object, ELF, guard ledger and README are unchanged.
The existing Make/link/owner-image qualification is explicitly reused under
identical fingerprints; no source rebuild is needed for a test-only change.

**No additional matching credit.** Total remains4,935/5,527(89.29%),
Game4,262/4,854(87.80%), zero drift,592 different,40 more to threshold4975.
The production ELF remains
`7c05204defb1786bb2fb7df0a8b98400b929c29dddbd0fc486cd99b28677b706`.
N324's compatible type/copy scheduling and the final27 symbol/span audit stay
open. Continue with `func_151621B8`; its registered API and the inconsistent
`func_1515D4D4` shared declaration need qualification before installation.
Codex remains the sole writer; Claude calls0. No push or Release change.
