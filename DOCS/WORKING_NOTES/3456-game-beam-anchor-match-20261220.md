# Note 3456 - Bone ray and beam resources

## Behavior

The table entry at 0x80089D0C points to func_15101378. A scan of the named retail routines found no direct JAL. The callback returns zero for an inactive or stale actor. If the bone array is missing or the actor is masked, it hides the five optional resources and returns one.

The first transform sets the start point. A second transform supplies a ray for the collision query unless the actor already has aim data. A cached mode of zero projects the endpoint 2,000 units along the direction without reporting contact. On a mode-one impact farther than 40 units the effect is placed 20 units back along the ray. The tip requires contact and mode two or three.

## Matching and checks

IDO emits 352 of 403 words directly. The 240-byte frame includes 56 reserved bytes of unknown original purpose. The 51 expected-word guards cover 39 register choices, ten words for the hit and miss paths and two for the null line return. The collision result is zero or one. Retail reloads the success byte unsigned and shares the copy into the mode register. The compiler reloads it signed and masks it before the copy. The null line path loads the same return byte in the taken delay slot instead of branching through the shared return block. No relocation changes were required.

The raw owner passed 4,096 MIPS comparisons with controlled helpers across all 32 resource combinations. A freestanding native 32-bit harness passed 1,024 cases at each of -O0 and -O2. Tools commit b90d9d66 covers the impact offset, tip modes, cached projection, masking and tag rejection. All 70 selected tests passed. Gameplay remains untested.

Predicted, isolated Make and production ELF SHA-256 agree at `aa7acea0c6af1162fbfeb20d881548378babb685412f6ad95ad686ff61ff3709`. All 5,925 other named functions, 1,454 other objects and 189,088 protected bytes remained unchanged. No symbol records moved.
