"""Check the projection draw register rotation, caller and emitted display lists."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_projection_filtered_draw_15035d6c_native as native

OWNER = "src/game/generated_61D10.c"
OBJ = f"build/{OWNER}.o"
NAME = "func_15035D6C"


def verify(tmp):
    guest = native.g
    screen = tmp / "qualified-screen"
    screen.mkdir()
    raw = screen / "candidate.o"
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    args = shlex.split(next(line for line in plan.splitlines()
                            if "/cc -c " in line and f" -o {OBJ}.compact " in line))
    subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    padded, final_refs = payload(GAME / OBJ, NAME)
    assert refs == final_refs and len(refs) == 18 and len(code) == len(padded) == 636

    # Each changed field moves red, green or the opaque segment address.
    # The prologue saves the same three registers at their original stack slots.
    words = list(struct.unpack(">159I", code))
    for i, old, new in [(1, 17, 18), (2, 16, 17), (11, 18, 16)]:
        assert words[i] == 0xAFA00000 | old << 16 | (old - 15) * 4
        words[i] = 0xAFA00000 | new << 16 | (new - 15) * 4
    for i, fields in [(5, (11,)), (6, (11,)), (27, (16,)), (34, (16, 21)),
                      (75, (16,)), (86, (21,)), (108, (16,))]:
        for shift in fields:
            old = (words[i] >> shift) & 31
            new = {16: 17, 17: 18, 18: 16}[old]
            words[i] ^= (old ^ new) << shift
    assert struct.pack(">159I", *words) == padded
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert len(rows) == 10 and all(r["omit"] == "false" and not r["insert_after"] for r in rows)

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    for addr, data in [(guest.ENTRY, struct.pack(">159I", *guest.bind(padded, refs))),
                       (0x150318B4, struct.pack(">I", 0x0C000000 | ((guest.ENTRY >> 2) & 0x3FFFFFF)))]:
        start = elf_slot_offset(elf, addr, len(data))
        offset = addr - 0x15000000 + 0x2D4B0
        assert data == elf[start:start + len(data)] == rom[offset:offset + len(data)]

    guest.OUT = native.OUT = tmp
    guest.run()
    source = (GAME / OWNER).read_text()
    (screen / "selected-owner.c").write_text(source)
    body = source[source.index("/* IDO emits SLLV"):source.index("#undef PROJECTION_LIST_BIT")]
    data, count = native.rows()

    def execute(text, opt):
        path = tmp / "draw.c"
        exe = tmp / "draw"
        # The shared descriptor now includes matrix and list links beyond the
        # historical 40-byte prefix. Keep the prefix offsets and check all 92 bytes.
        harness = native.harness(text, data)
        size = "sizeof(ProjectionDisplayDescriptor61D10)!=40"
        assert size in harness
        path.write_text(harness.replace(size, "sizeof(ProjectionDisplayDescriptor61D10)!=92"))
        subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", path, "-o", exe], check=True)
        return subprocess.run([exe]).returncode

    for opt in ("-O0", "-O2", "-O3"):
        assert execute(body, opt) == 0
    for old, new in [("& 31)", "& 7)"), ("renderMode != 1", "renderMode != 0"),
                     ("G_CULL_FRONT", "G_CULL_BACK")]:
        assert old in body and execute(body.replace(old, new), "-O2") in (11, 12)
    print(count, "native cases per profile and three controls passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
