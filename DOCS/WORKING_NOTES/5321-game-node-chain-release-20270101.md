# Game node chain release

[releaseOwnerNodeChain](../../conker/src/game_1FFF60.c#L280) (`func_151D3130`)
captures the signed release kind and next pointer before invoking the node
callback. Comparing the skip sentinel first and testing the saved next pointer
at the loop boundary recover the retail branch and delay slot. All 49 words and
six relocation sites match directly. The retail name remains available for linking.

[The verifier](../../scripts/verify-node-chain-release.py) rejects guards and
compares the raw and production objects with the linked ELF and retail bytes.
The guest suite exercised all 49 words over 1,120 cases at three addresses,
66 fault prefixes, 96 generic release cases and 36 cases across two original
wrappers. Some helper calls use test providers. The native suite ran 1,536
cases and eight effective negative controls at each of -O0, -O2 and -O3
with UBSan. Signed out-of-range child indices are guest-only checks.

All 1,475 production objects, the ELF, map, binary and progress CSV retained
their previous hashes. The linked recount reported 5,919 matches and zero
differences. The 67,108,864-byte US image retained SHA-1
`4cbadd3c4e0729dec46af64ad018050eada4f47a`.
