"""Verify the scene pass against retail, including views outside 0..31."""
from pathlib import Path
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.experiments import game_scene_node_render_15030e08_match as match

OWNER = "src/game/generated_5D2C0.c"
OBJ = f"build/{OWNER}.o"


def verify(tmp):
    # The historical oracle reads symbols under baseline/ at import time.
    # Point it at this build without requiring the original scratch archive.
    (tmp / "baseline").symlink_to(GAME.resolve().parent, target_is_directory=True)
    match.OUT = tmp
    from tools.tests import game_scene_node_render_15030e08_native as native
    guest = native.g
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()

    def linked(addr, size):
        start = elf_slot_offset(elf, addr, size)
        offset = addr - 0x15000000 + 0x2D4B0
        code = elf[start:start + size]
        assert code == rom[offset:offset + size]
        return code

    for site in (0x1502BCE4, 0x1502BD04, 0x1502BD20):
        assert linked(site, 4) == struct.pack(">I", 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF))
    words = bound_blob(*payload(GAME / OBJ, match.FUNCTION), guest.S)
    assert struct.pack(">99I", *words) == linked(guest.ENTRY, 396)
    visits = set()
    for count, case in enumerate(guest.cases(), 1):
        initial = guest.fixture(case)
        model = guest.Oracle(words, initial, case)
        model.run()
        guest.check(model, initial, case)
        visits.update(model.visits)
    print(count, "guest cases,", len(visits), "visited", flush=True)

    # Use the live function and current pointer-returning renderer ABI.
    source = (GAME / OWNER).read_text()
    start = source.index("/* SLLV uses")
    body = source[start:source.index("\n}", start) + 2]
    match.MANIFEST["body"] = body
    cases, excluded = native.vectors()
    code = native.program().replace("s32 func_150311C4", "Gfx *func_150311C4")
    code = code.replace("return(s32)answer;", "return (Gfx *)answer;")

    def run(text, opt):
        path = tmp / "pass.c"
        exe = tmp / "pass"
        path.write_text(text)
        subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert run(code, opt) == 0
    for old, new in [(" & 31)", " & 15)"), ("node, actor, view, 0", "node, actor, mode, 0")]:
        assert old in body
        assert run(code.replace(body.replace(match.FUNCTION, "subject"),
                                body.replace(match.FUNCTION, "subject").replace(old, new)), "-O2") > 0
    print(cases, "native cases per profile,", excluded, "guest-only aliases, two controls passed")


if __name__ == "__main__":
    check_compiler({OBJ: [(match.FUNCTION, 396, 5)]})
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
