# Init channel attachment scheduling

[attachAudioChannelChild](../../conker/src/init_B1B0.c#L122)
(`func_1000B3D4`) keeps the existing child when a different incoming
record has the same ID. For a different ID it marks the old child inactive
and installs the incoming record. With no parent it searches three slots.

Testing pointer inequality explicitly and comparing the existing ID first
recovers 25 words. IDO emits 90 of 93 words directly with a 56-byte frame
and four matching relocations. Only the parent register differs at words
11, 14 and 16 (v1 in IDO, t6 in retail).

## Verification

Run `python3 scripts/verify-init-channel-attachment.py` with the US build.

- Checked four caller sites with their delay slots. Compared unpatched IDO
  with retail across 1,296 combinations of six states per slot, pool availability
  and explicit or implicit parents. The guest ran retail allocation, bzero
  and reference repair. Both channel memory regions and saved registers agreed.
- Native SDK32 O0, O2 and O3 each passed 864 fixtures with modeled helpers
  and rejected an inverted ID comparison. These checks do not cover audio playback.
- The private padded object and independently linked ELF matched the baseline.
  Production preserved 1,475 object hashes, ELF, map, binary and progress.
  Existing pointer diagnostics elsewhere in init_B1B0.c remain.
- All 5,919 converted functions match without drift. The 845 guarded
  functions use 71,777 modifying and 2,851 check-only rows. The
  67,108,864-byte US ROM matches SHA-1
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
