"""Verify the selected IDO piece renderer, its temporary registers and caller."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from tools.experiments import game_piece_renderer_1517a3a0_match as source
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.tests import game_piece_renderer_1517a3a0_native as native
from tools.tests import game_piece_renderer_1517a3a0_oracle as guest

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
UNIT = "src/game/generated_1A7260.c"


def verify_viewport(tmp, plan, obj, text):
    name = "func_1517AB7C"
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {obj}.compact " in line]
    raw = tmp / "default.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = source.payload(raw, name)
    assert len(code) == 48 and refs == {24: [("R_MIPS_26", "func_1510B7B4")]}
    assert (code, refs) == source.payload(GAME / obj, name)
    rom = (GAME / "conker.us.bin").read_bytes()
    expected = rom[0x1A802C:0x1A805C]
    assert struct.pack(">12I", *source.bound_blob(code, refs)) == expected
    elf = (GAME / "build/conker.us.elf").read_bytes()
    at = elf_slot_offset(elf, 0x1517AB7C, 48)
    assert elf[at:at+48] == expected
    start = text.index("Gfx *func_1510B7B4(")
    end = text.index("\n}", text.index("void " + name + "(")) + 2
    fixture = tmp / "viewport.c"
    fixture.write_text("#include <ultra64.h>\n" + text[start:end] + r'''
static Gfx commands[2];
static volatile s32 calls, actual;
static Gfx *volatile seen;
Gfx *func_1510B7B4(Gfx *cursor, s32 view) {
    calls++;
    actual = view;
    seen = cursor;
    return cursor + 1;
}
static int run(void) {
    s32 i;
    for (i = -32768; i <= 32767; i++) {
        Gfx *cursor = &commands[i & 1];
        func_1517AB7C(cursor, (s16)~i, (s16)i);
        if (actual != i || calls != i + 32769 || seen != cursor) return 1;
    }
    return 0;
}
''' + native.START)
    exe = tmp / "viewport"
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run([*native.native_command(opt), "-mstackrealign", str(fixture),
                        "-o", str(exe)], cwd=ROOT, check=True)
        subprocess.run([exe], check=True)
    print("Viewport forwarding passed for all 65,536 signed view values per profile")


def verify(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert f"--function-object {source.NAME}={obj}.paired.compact" in plan
    cmd, = [shlex.split(line) for line in plan.splitlines()
            if f" -o {obj}.paired.compact " in line]
    assert "-Wo,-no_const_in_reg" in cmd and cmd[-1] == UNIT
    raw = tmp / "piece.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = source.payload(raw, source.NAME)
    fitted, bindings = source.payload(GAME / obj, source.NAME)
    assert refs == bindings and len(refs) == 26
    assert len(code) == len(fitted) == 676
    assert struct.unpack_from(">I", code)[0] == 0x27BDFFA8
    assert struct.unpack_from(">I", code, 126*4)[0] == 0x27A70043
    assert struct.unpack_from(">I", code, 140*4)[0] == 0xA3A00043
    # The material mode lives in t5 until the call. After it, the list address
    # and the display-list opcode occupy t8 and t7. No mapping spans the call.
    roles = {155: (11, 13, 24), 157: (21, 13, 24), 158: (16, 24, 9),
             160: (16, 15, 10), 161: (16, 15, 10), 162: (16, 24, 9)}
    words = list(struct.unpack(">169I", code))
    for i, (shift, old, new) in roles.items():
        assert (words[i] >> shift) & 31 == old
        words[i] ^= (old ^ new) << shift
    assert words[159] == 0x27180000
    words[159] = 0x25290000  # addiu t1,t1,%lo(D_8008CDF0)
    assert struct.pack(">169I", *words) == fitted
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        rows = [r for r in csv.DictReader(ledger) if r["function"] == source.NAME]
    assert [int(r["offset"], 0) for r in rows] == [4*i for i in sorted([*roles, 159])]
    for r in rows:
        at = int(r["offset"], 0)
        reloc = source.relocations(refs.get(at, []))
        assert r["expected_relocations"] == r["replacement_relocations"] == reloc
        assert int(r["expected"], 0) == struct.unpack_from(">I", code, at)[0]
        assert int(r["replacement"], 0) == words[at//4]

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    retail = list(struct.unpack_from(">169I", rom, source.ROM))
    at = elf_slot_offset(elf, source.ENTRY, source.SIZE)
    assert elf[at:at+source.SIZE] == rom[source.ROM:source.ROM+source.SIZE]
    programs = [retail, source.bound_blob(code, refs, elf_order=True),
                source.bound_blob(fitted, bindings, elf_order=True)]
    assert programs[0] == programs[2]
    text = (GAME / UNIT).read_text()
    verify_viewport(tmp, plan, obj, text)
    start = text.index("Gfx *" + source.NAME + "(")
    body = text[start:text.index("\n}", start)+2]
    (tmp / "selected.c").write_text(text)
    with patch.object(source, "BUILD", tmp), patch.object(source, "SELECTED", body), \
            patch.object(guest, "load", return_value=(ROOT, tmp, programs)):
        guest.main()
        native.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        verify(Path(folder))
