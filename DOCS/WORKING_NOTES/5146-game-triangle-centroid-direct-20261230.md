# Triangle centroid and sound

`func_1500B714` now emits all 120 retail words from C. Summing the three
signed 16-bit components directly in 32-bit arithmetic and dividing by
three preserves truncation toward zero. Each mean fits in a signed halfword.
The vertex call receives explicitly narrowed coordinates. The sound call
uses the captured coordinates even if the vertex publisher changes the
point arrays. The vertex result survives the sound call.

Removing unnecessary pointer locals recovers the 88-byte frame and
the original volume spill. The unsigned volume cap and sound ID 0x4D
are unchanged. All 75 guards are gone.

## Verification

- [Compiler and slot replay](../../scripts/verify-weighted-channel-states.py)
  compares the entire 480-byte slot and checks the publisher and audio
  call relocations at offsets 328 and 452. The 81 other sized symbols
  in the compact object were unchanged.
- Private guest replay checked 1,600 cases across retail, raw, fitted
  and linked code. Each stream executed 104 of 120 words. All nine
  vertex arguments and twelve sound arguments matched. The caller
  window ran 32 times and fault-prefix replay ran 300 executions.
- SDK32 native replay ran 832 cases at each of O0, O2 and O3 with
  trapping UBSan. Eight negative controls were rejected. These tests
  check the sound call interface. Audio playback was not assessed.
- Production Make preserved the 1,475 object hashes, map, ELF, binary
  and progress file. All 5,919 converted functions match with no drift.
  The full 67,108,864-byte US ROM passed SHA-1 verification against
  `4cbadd3c4e0729dec46af64ad018050eada4f47a`.
