"""Verify actor channel fades against the US ROM and the current actor loop."""
import csv
import hashlib
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_channel_fade_transition_150617bc_guest as guest
from tools.tests import game_channel_fade_transition_150617bc_native as native
from tools.tests import game_channel_fade_transition_150617bc_callers as callers

NAME = "func_150617BC"
ENTRY = 0x150617BC
SOURCE = "src/game_83300.c"
OBJ = "build/" + SOURCE + ".o"


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True).splitlines()
    preprocess, = [line for line in plan if line.endswith(" > build/" + SOURCE)]
    command, = [shlex.split(line) for line in plan
                if "/cc -c " in line and OBJ + ".compact " in line]
    unit = tmp / "owner.c"
    unit.write_bytes(subprocess.check_output(shlex.split(preprocess.split(" > ")[0]), cwd=GAME))
    raw = tmp / "raw.o"
    subprocess.run([*command[:-2], raw, unit], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, sites = payload(GAME / OBJ, NAME)
    assert len(code) == 432 and len(refs) == 10 and (code, refs) == (fitted, sites)
    assert code[:4] == bytes.fromhex("27bdffe0")
    with (GAME / "retail_word_patches.us.csv").open() as stream:
        assert not any(r["function"] == NAME for r in csv.DictReader(stream))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    assert symbols[NAME] == ENTRY and symbols["func_150619A8"] == callers.PARENT

    def linked(addr, size):
        pos = elf_slot_offset(elf, addr, size)
        blob = elf[pos:pos+size]
        with (GAME / "conker.us.bin").open("rb") as rom:
            rom.seek(addr - 0x14FD2B50)
            original = rom.read(size)
        assert blob == original
        return list(struct.unpack(">%dI" % (size // 4), original)), blob

    truth, blob = linked(ENTRY, 432)
    parent, parent_blob = linked(callers.PARENT, 420)
    programs = [("retail", truth), ("raw", list(bound_blob(code, refs, symbols))),
                ("object", list(bound_blob(fitted, sites, symbols))),
                ("elf", list(struct.unpack(">108I", blob)))]
    assert all(words == truth for _, words in programs)
    return programs, (parent, hashlib.sha256(parent_blob).hexdigest())


def check_native(tmp):
    source = (GAME / SOURCE).read_text()
    start = source.index("void " + NAME + "(struct127 *actor)")
    body = source[start:source.index("\n}", start)+2]
    provider = tmp / "provider.c"
    harness = tmp / "harness.c"
    (tmp / "native-fades.h").write_text(native.HEAD)
    provider.write_text(native.PROVIDER)
    harness.write_text(native.HARNESS)
    unit, exe = tmp / "fade.c", tmp / "fade"
    reports = []
    for before, after in [("", ""), ("- 50", "- 51"), ("+ 50", "+ 49"),
                          ("slot <= D_80082FA0", "slot < D_80082FA0"),
                          ("mask <<= 1", "mask <<= 2"), ("actor->interaction_state != 0", "1"),
                          ("D_800DBFF4.bytes[slot] == 0", "1"),
                          ("func_15060F28(actor, 1)", "func_15060F28(actor, 2)"),
                          ("actor->unk9", "actor->unk8"), ("cursor[0xB] > 0", "cursor[0xB] > 1"),
                          ("func_15060F28(actor, 1);", "{ func_15060F28(actor, 1); actor->unkA = 0; }")]:
        assert before in body
        unit.write_text('#include "native-fades.h"\n' + body.replace(before, after) + "\n")
        for opt in (["-O2"] if before else ["-O0", "-O2", "-O3"]):
            subprocess.run(native.native_command(opt) + ["-fstrict-aliasing", "-fno-ipa-icf",
                           "-flto", "-Werror=lto-type-mismatch", "-DFULL_CORPUS=" + str(int(not before)),
                           unit, provider, harness, "-o", exe], cwd=GAME.parent, check=True)
            result = subprocess.run([exe], capture_output=True, timeout=120)
            assert result.returncode == (42 if before else 0), (before, result.returncode)
            if not before:
                assert struct.unpack_from("<I", result.stdout, len(result.stdout)-16)[0] == 522754
                reports.append(result.stdout)
    assert reports[0] == reports[1] == reports[2]
    print("522754 native cases per profile and 10 controls passed", flush=True)


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Assertions required")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        tmp = Path(directory)
        # Historical fixtures recognize only the two source hashes from Note 2739.
        # Bind both runs to the exact source used in this direct compilation.
        source = (GAME / SOURCE).read_bytes()
        programs, parent = verify(tmp)

        class LivePacket:
            @staticmethod
            def installed():
                assert (GAME / SOURCE).read_bytes() == source
                return True

            @staticmethod
            def prepare():
                LivePacket.installed()
                return programs

        check_native(tmp)
        # Replace the historical candidate bank with freshly verified live streams.
        guest.O = callers.O = tmp
        with patch.object(guest, "target_packet", LivePacket), \
                patch.object(callers, "target_packet", LivePacket), \
                patch.object(guest, "streams", return_value=programs), \
                patch.object(callers, "pin", return_value=parent):
            assert callers.main()["connected_runs"] == 384
            result = guest.main()
            assert result["guest_runs"] == 14960 and result["normalized_fault_triples"] == 122
