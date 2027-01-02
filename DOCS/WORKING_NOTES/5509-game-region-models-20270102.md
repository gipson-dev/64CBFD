# Mode 0 region model emission matches directly - 2027-01-02

The [Mode 0 emitter](../../conker/src/game/translation_units/region_models.c)
uses the sampleAngle boundary from modes 3 and 4. Two additional block
boundaries before copying the model table and calculating the height span
restore IDO's allocation of f28 and f30. The clock call keeps its retail
delay slot. The compiler emits all 376 words with a 280-byte frame.

The existing separate literal unit recipe binds the seven floats at
D_80096120. The build checks the pool contents and all seven high/low
pairs. Removing these literals from game_39750 shifts 12 expected low
addends in the remaining two guarded emitters by 28 bytes. Their
replacement words did not change. All six fitted neighbors retain the
same words and bindings. Removing 18 guards brings the total to 65,029.

Run `python3 -B scripts/verify-region-emitter-pair.py`. It checks the
three direct modes against the fitted bodies and runs the guest and
SDK32 cases. Each mode has 256 cases per native profile. All three
profiles passed. The linked code and normalized map are unchanged.
The only ELF section changes were .symtab and .strtab. The multisets
of names and symbol attributes agree. The 45 Mode 0 bindings resolve
to the retail slot. Production matched the private prediction and all
5,919 linked comparisons passed.

The separate owner preset func_151A4590 still has nine guards. Explicit
selector and owner temporaries disrupted the frame and schedule.
