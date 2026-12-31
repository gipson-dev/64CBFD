"""Check the actor effect ring against the current IDO object and US image."""
import contextlib
import csv
import io
import hashlib
import json
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments import game_actor_effect_update_15196748_match as fixture
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.pad_generated_object import parse_object

NAME = "func_15196748"
SOURCE = "src/game/generated_1C2C60.c"


def check_ring_state(raw, obj, manifest, symbols, elf, rom):
    name = "func_15199A10"
    code, refs = payload(raw, name)
    fitted, bindings = payload(GAME / obj, name)
    assert hashlib.sha256(code).hexdigest() == manifest["raw_owner_functions"][name]["sha256"]
    assert len(code) == len(fitted) == 548 and refs == bindings and len(refs) == 7
    before = struct.unpack(">137I", code)
    after = struct.unpack(">137I", fitted)
    # The stride is now direct. Only the attachment register changes from a1 to a2.
    assert before[67] == after[67] == 0x24150028
    fields = {68: 16, 69: 21, 76: 21}
    assert [i for i in range(137) if before[i] != after[i]] == list(fields)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        rows = [row for row in csv.DictReader(stream) if row["function"] == name]
    assert len(rows) == len(fields)
    for row, (i, shift) in zip(rows, fields.items()):
        assert int(row["offset"], 0) == 4*i and 4*i not in refs
        assert row["expected_relocations"] == row["replacement_relocations"] == "-"
        assert row["omit"] == "false" and not row["insert_after"] and not row["insert_after_relocations"]
        assert before[i] == int(row["expected"], 0) and after[i] == int(row["replacement"], 0)
        assert (before[i] >> shift) & 31 == 5 and after[i] == before[i] + (1 << shift)
    at = elf_slot_offset(elf, 0x15199A10, 548)
    assert elf[at:at+548] == rom[0x1C6EC0:0x1C70E4] == struct.pack(">137I", *bound_blob(fitted, bindings, symbols))
    at = elf_slot_offset(elf, 0x8008A230, 4)
    assert elf[at:at+4] == rom[0x22ECF0:0x22ECF4] == bytes.fromhex("15199A10")
    print("Ring state slot 12, 137 words and three attachment register guards verified")


def images(tmp, elf):
    obj = "build/" + SOURCE + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    cmd = next(shlex.split(line) for line in plan.splitlines()
               if "/cc -c " in line and f" -o {obj}.compact " in line)
    raw = tmp / "ring.o"
    subprocess.run(cmd[:-2] + [raw, cmd[-1]], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    manifest = json.loads((GAME / "game_flamethrower_15198570_owner.json").read_text())
    assert hashlib.sha256(code).hexdigest() == manifest["raw_owner_functions"][NAME]["sha256"]
    assert hashlib.sha256(parse_object(raw)[0]).hexdigest() == manifest["raw_text_sha256"]
    assert len(code) == 1028 and len(refs) == 15
    assert (code, refs) == (fitted, bindings)
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(row[1] == NAME for row in csv.reader(stream))
    symbols = {name: r[1] for _, name, r, _ in symbol_rows(elf) if name}
    at = elf_slot_offset(elf, 0x15196748, 1028)
    rom = (GAME / "conker.us.bin").read_bytes()
    check_ring_state(raw, obj, manifest, symbols, elf, rom)
    retail = rom[0x1C3BF8:0x1C3FFC]
    assert elf[at:at+1028] == retail == struct.pack(">257I", *bound_blob(code, refs, symbols))
    at = elf_slot_offset(elf, 0x15147740, 400)
    assert elf[at:at+400] == rom[0x174BF0:0x174D80]
    at = elf_slot_offset(elf, 0x8008A208, 4)
    assert elf[at:at+4] == bytes.fromhex("15196748")
    return {"raw": bound_blob(code, refs, symbols), "padded": bound_blob(fitted, bindings, symbols),
            "retail": list(struct.unpack(">257I", retail))}


def native_checks(tmp, native):
    count = native.vector_header()
    source, body = native.program()
    path = tmp / "ring.c"
    exe = tmp / "ring"

    def run(text, opt):
        path.write_text(text)
        subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", str(path), "-o", str(exe)],
                       cwd=GAME.parent, check=True)
        return subprocess.run([exe], capture_output=True, timeout=60)

    for opt in ("-O0", "-O2", "-O3"):
        result = run(source, opt)
        assert (result.returncode, result.stdout, result.stderr) == (0, b"", b"")
    controls = [
        ("payload->kind & 1", "payload->kind & 2"),
        ("delay > 0", "delay >= 0"),
        ("velocity[1] += payload", "velocity[0] += payload"),
        ("lifetime < 0", "lifetime <= 0"),
        ("remaining = payload->field8C;", "remaining = payload->field8C + 1;"),
        ("* backwardMark) >> 8", "* backwardMark) >> 7"),
        ("(owner) == 0", "(owner) != 0"),
        ("= records[*(s8 *)(owner + 0x2D)].point;",
         "= ((EffectRecord15196748 *)*(u8 **)(owner + 0x94))[*(s8 *)(owner + 0x2D)].point;"),
        ("    if (payload->field64 != -1) {",
         "    payload = (EffectPayload15196438 *)*(u8 **)(owner + 0x98);\n    if (payload->field64 != -1) {"),
        ("= 0.0f;", "= -0.0f;"),
    ]
    for old, new in controls:
        assert old in body
        result = run(source.replace(body, body.replace(old, new)), "-O2")
        assert result.returncode == 1 and len(result.stderr) == 8 and not result.stdout, old
    print(count, "SDK32 cases per profile and ten negative controls passed", flush=True)


def verify(tmp):
    elf = (GAME / "build/conker.us.elf").read_bytes()
    programs = images(tmp, elf)
    baseline = tmp / "baseline/conker/build/conker.us.elf"
    baseline.parent.mkdir(parents=True)
    baseline.write_bytes(elf)
    src = (GAME / SOURCE).read_text()
    start = src.index("s32 " + NAME + "(")
    body = src[start:src.index("\n}", start)+2]
    with patch.object(fixture, "OUT", tmp), patch.dict(fixture.MANIFEST, body=body):
        from tools.tests import game_actor_effect_update_15196748_guest as guest
        from tools.tests import game_actor_effect_update_15196748_native as native
        native_checks(tmp, native)
        with patch.object(guest, "streams", return_value=programs), contextlib.redirect_stdout(io.StringIO()):
            cases = guest.main()
            aliases = guest.aliases()
            callers = guest.callers()
            faults = guest.faults()
        print(cases["cases_per_stream"], "guest cases,", aliases["guest_only_alias_cases"], "aliases,",
              callers["cases_per_stream"], "caller cases,", faults["full_state_own_access_prefix_sets"],
              "fault prefixes passed")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
