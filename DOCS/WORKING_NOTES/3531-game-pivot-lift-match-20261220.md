# Pivot lift callback

Preset 78 of `D_80088C90` at ROM offset 0x22DAF8 selects `func_15117F3C`. Both dispatch sites (0x15113EE8 and 0x15113FC0) pass the record in a0 through the callback at +0x38. The callback returns void. IDO generates 652 words with a 168-byte frame in `conker/src/game/generated_142560.c`.

## Attachment and motion

Categories 1 and 41 share a case. Categories 11, 23, 40, 47, 53, 60, 64 and 65 have individual settings. All other categories return immediately. The callback rotates and translates a scaled attachment point using `func_15117DA4` and tests eligible players against a squared capture radius. The alternate path in category 65 uses a negative threshold to suppress new captures.

In mode 2 the callback can resume an existing player link outside the initial radius. The normal path sets a 50-tick delay, then advances the pivot angle, limits speed to 30 and stops at the category limit. Keep the repeated transform and coordinate writes for an attached player. Alternate operation advances the player link through states 3 and 4 without raising the pivot. The low bit of +0x7C holds the activation flag and bits 8 through 15 hold the countdown.

## Compiler and relocation audit

The raw comparison matches 452 words at their retail positions. The 200 differences follow a floating-point register permutation, five reordered spill stores, and a radius reload that moves from raw word 184 to retail word 303. The player scan moves one word earlier. The audit checks the six affected branch destinations and every instruction after applying that mapping. Two additional relocation rows bind the 65-entry jump table to `jtbl_800A3004_game`. All 65 compact destinations agree with retail relative to the function entry.

The new table adds 0x104 bytes before the compact tables and literals used by `func_1511B07C`, `func_1511CB44` and `func_1511E780`. Four expected addends changed. Retail destinations stayed fixed. The wave test now locates both literals through the load instructions and checks their actual values. Both layouts produced identical raw wave code and all 1,248 paired wave runs passed.

## Verification

Tools commit `cf750be1` adds the pivot probes. Run `python3 -B tools/tests/game_pivot_lift_15117f3c_native.py /tmp/pivot.bin` from the checkout in Linux and `python3 -B tools/tests/game_pivot_lift_15117f3c_guest.py /tmp/pivot.bin` with Unicorn available. The native 32-bit harness passed at -O0 and -O2. The guest compared 3,134 unpatched IDO and retail cases across both dispatch sites and detected a shortened countdown. The transform, activation and sound calls use test doubles. Gameplay, actual motion and sound playback remain unverified.

Independent prediction, isolated Make and production ELF agree at SHA-256 `77ec879d22e826c51bd0cb16dac178645c94df031512740832e5a5a339a796ab`. All 83 neighboring functions, 5,925 other named functions, 1,454 other objects and 189,088 protected bytes stayed unchanged. No host-port files changed.
