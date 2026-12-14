# 3039. Preset emitter and optional object payload

2026-12-14 · Game · [generated_17CAF0.c](../../conker/src/game/generated_17CAF0.c#L275)

## Recovery

`func_15150400` replaces a three-word zero-return placeholder. The original US slot spans VA `[0x15150400, 0x1515080C)` and ROM `[0x17D8B0, 0x17DCBC)`. Before recovery, 242 of 259 words differed. The recovered routine returns no value.

The aligned ROM scan found two direct calls and no pointer literals. The first caller, [func_150C04C0](../../conker/src/game/generated_EC420.c#L376), matches all 98 words. At `0x150C0630` it passes a 100-byte preset, eight bytes of angular limits, a channel byte and a 32-bit context. Its preset selects 9–13 requests and supplies four extra bytes. The second caller, `func_150C0648`, has a [call at 0x150C07E4](../../conker/asm/EC420.s#L1674) in the original assembly. That path requests two objects without extra payload. The current C caller is a placeholder and still differs in 213 words.

| Preset offset | Use |
| --- | --- |
| `0x00`, `0x04`, `0x08` | Count base, inclusive count range and origin |
| `0x14`, `0x1C`, `0x24` | Speed, vertical motion and lifetime pairs |
| `0x28`, `0x30`, `0x34` | Size pair, horizontal jitter and state pointer |
| `0x38`, `0x3C`, `0x44` | Special-mode probability, offset pair and aspect multiplier |
| `0x48`, `0x4C`, `0x50` | Parallel resource and scale tables with a shared count |
| `0x54`, `0x58`, `0x59` | Radius, flags and special kind |
| `0x5C`, `0x60` | Signed extra length and data pointer |

Each iteration draws two angles and uses the same pair to project velocity and position. One resource index selects both the resource and its scale. The emitter passes the 124-byte request to [func_1513264C](../../conker/src/game/generated_15F680.c#L219). After that call it reads the signed length again. It copies to offset `0x170` only if the length is positive and the factory returned an object. The factory still differs in 184 of 256 words. These tests supply controlled factory responses and do not establish factory parity.

## Single-word guard

IDO emits the 240-byte frame and **258 of 259 original words** directly. At offset `0x80`, IDO masks `$a1` with `0xFFFF` into `$t8`. The original copies `$a1` into `$t8`. The preceding instructions select only zero or `0x800` from the low bit of the input flag. Both operations agree on all 256 possible flag bytes. They can differ outside this range, so the proof is local to these instructions.

The guard requires `0x30B8FFFF` and substitutes `0x00A0C025` at that offset only, with no relocations. Removing it leaves exactly this word different. A deliberately stale expected instruction failed the padder check. The previous 449 owner guards remain unchanged. Neither the profile nor the Makefile changed.

## Verification

- The guarded object matched the reference built by substituting original assembly. Both padding tools agreed, and all 40 neighboring functions stayed fixed. Fifteen independent GNU links agreed after the one documented normalization. Tests rejected changes to all 19 calls across five providers.
- Original, raw C and guarded code agreed on 388 cases each, including 24 caller setup runs, all flag bytes and 60 cases using the original random routines. The guest ran the original heading, angle and copy code. Controlled factory responses included 404 successes and 196 failures across the original runs. Ten divide traps and two bounded loop prefixes exercised exceptional inputs.
- Execution reached 258 of 259 words. The store at `0x151505B4` duplicates the branch-likely delay slot at `0x151505A0`. The two branches skip the duplicate. The harness checked both paths, both branch instructions and the absence of a direct branch to that word. At 478 access boundaries, all 1,434 interrupted runs agreed.
- Native SDK32 tests replayed 188 vectors, including 12 caller packets, under strict aliasing and trapping undefined-behavior checks. All 564 entries passed. Eight source mutations failed at each of three compiler settings. These checks cover the emitter and initialized packet fields. Complete caller execution, gameplay and hardware behavior remain unverified.
- Both the embedded tools and the isolated sibling overlay passed seven focused tests and the shared project check. Fresh comparisons covered 11,133 unchanged helpers and fixtures. Prior broad suite results were reused. The separate tools checkout retained all 358 existing changes.
- Private and production Make each invoked IDO once. The patch manifest kept its previous timestamp so unrelated objects stayed current. The selected source forced the affected object to rebuild. All 1,454 other objects and 5,947 other named functions stayed fixed. Production matched the independently linked and predicted ELF with zero exclusions. The 751 changed bytes comprise 750 code bytes and 1 metadata byte. All 189,088 protected data bytes across 720 owners stayed exact. Both tools setups checked the installed image.
- The sampled PC scene source still has an empty body. Its use by the active host build is unconfirmed. The PC checkout, Release and saves stayed untouched.

## Checkpoint

Production gives **4,999 / 5,527 (90.45%)** overall and **4,326 / 4,854 (89.12%)** in Game. Init remains 492 / 492 and Debugger 181 / 181. There is zero address drift. Of 528 remaining differences, 252 more matches would reach 5,251 with the current denominator.

The focused test is `tools.tests.test_game_preset_emitter_15150400_match`. It requires the frozen inputs in `conker/build/game-next-function-15150400-n399-private`.

- Production ELF SHA-256 `96542c291e9f4378410b4d1abc7118e9580d80c07aeb6f8be8b4422eeaff55de`
- Private evidence archive SHA-256 `516277ba16e2a8fcacf0e38aa55167ffecb3519e55aab0ff3f7b1db8794e2ff8`

Next, check `func_1515080C` in the same file. Its 324-word slot has 312 differing words. Private holds remain uncredited.
