# Game title menu transition - 2026-12-28

[updateTitleMenuTransition](../../conker/src/game/generated_20AE20.c#L3653)
(func_151DF1BC) keeps the actor returned by the lookup throughout the
transition. The local pointer never escapes. Removing its volatile qualifier
and using it directly for the later flag update lets IDO reuse the retail
registers. Declaring the animation target first recovers the stack offsets.

All 238 words now match directly in a 48-byte frame. This removes 18 stack
adjustments and 27 register adjustments. The raw and fitted objects agree
at all 76 relocation sites. Only the target changed among the 59 raw
definitions in both owner profiles. The fitted object and ELF are unchanged.

- The [tools check](https://github.com/gipson-dev/64CBFD-Tools/blob/e18e279d3a96ddf4907953b9c02d91677840689b/tests/test_game_menu_transition_match.py)
  at tools commit e18e279d checks the raw IDO build, empty guard list and
  complete linked slot against ROM offset 0x20C66C.
- [Behavioral verification](../../scripts/verify-title-menu-transition.py)
  checks the page-one JAL at 0x151DF058 and compares the retail MIPS routine
  to native C at O0, O2 and O3. Each profile passed 512 cases for fades,
  actor presence, animation state, menu input and helper ordering. Each
  rejected a deliberately incorrect animation ID. Helpers are modeled.
  No live rendering or audio behavior is claimed.
- 1,475 production objects, 20,292 symbols, 835 native aliases and 132
  retained assembly entries checked. All 5,919 linked functions match.
- The 67,108,864-byte US ROM verified against SHA-1
  4cbadd3c4e0729dec46af64ad018050eada4f47a.
