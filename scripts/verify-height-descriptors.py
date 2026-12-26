"""Check both height effects against retail, including original callers and the factory."""

import runpy
import shlex
import subprocess
import tempfile
from pathlib import Path
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler

from tools.experiments import game_paired_height_descriptor_screen as packet
from tools.tests import game_paired_height_descriptor_connected as connected
from tools.tests import game_paired_height_descriptor_native as native
from tools.tests import game_paired_height_descriptor_oracle as oracle
from tools.tests import game_paired_height_descriptor_rebase as rebase


def verify():
    specs = packet.MANIFEST["targets"]
    targets = {
        "build/src/game/" + spec["owner"] + ".c.o": [(spec["name"], 324, 9)]
        for spec in specs
    }
    check_compiler(targets)
    read = runpy.run_path(
        str(Path(__file__).with_name("verify-assembly-inventory.py"))
    )["read_elf"]
    sections, _ = read((GAME / "build/conker.us.elf").read_bytes())
    rom = (GAME / "conker.us.bin").read_bytes()
    assert sections[".game"][1] == rom[0x2D4B0:0x2275E0]
    plan = subprocess.check_output(
        ["make", "-Bn", *targets], cwd=GAME, text=True
    ).splitlines()
    state = {}
    live = []
    for obj, spec in zip(targets, specs):
        name = spec["name"]
        source = (GAME.parent / spec["source"]).read_text()
        live.append(dict(spec, selected_source=source))
        command = next(l for l in plan if "/cc -c " in l and f" -o {obj}.compact " in l)
        args = shlex.split(command)
        raw = packet.OUT / (name + ".o")
        subprocess.run([*args[:-2], raw, args[-1]], cwd=GAME, check=True)
        assembly = (GAME.parent / spec["assembly"]).read_text()
        start, end = "glabel " + name + "\n", "endlabel " + name
        fragment = start + assembly.split(start, 1)[1].split(end, 1)[0] + end
        retail = packet.assemble(
            '.include "macro.inc"\n.set noat\n.set noreorder\n.set gp=64\n.text\n'
            + fragment
            + "\n.size "
            + name
            + ",.-"
            + name
            + "\n",
            name + "-retail",
        )
        generic = packet.assemble(
            packet.pc.emit_padded_assembly(
                raw,
                GAME / "retail_layout.us.txt",
                spec["owner"],
                word_patches_path=GAME / "retail_word_patches.us.csv",
            ),
            name + "-generic",
        )
        state[name] = dict(
            after=raw, retail=retail, generated=GAME / obj, generic=generic
        )
        truth = packet.payload(retail, name)
        assert packet.sha(truth[0]) == spec["retail_sha256"]
        assert all(packet.payload(p, name) == truth for p in state[name].values())
    assert oracle.ordinary(state) == {n: 96 for n in state}
    assert connected.callers(state, rom) == {n: 80 for n in state}
    report = connected.run(state, rom)
    assert all(
        r["cases"] == 80 and r["copy_words_visited"] == 11 for r in report.values()
    )
    faults = connected.fault_prefixes(state)
    assert all(r["access_cuts"] > 0 for r in faults.values())
    assert rebase.run(state) == {
        n: {"symbol_bases": 3, "actual_gnu_links": 12} for n in state
    }
    assert oracle.aliases(state) == {
        n: {"ok": 638, "incomplete-alias-cases": 10} for n in state
    }
    with patch.dict(packet.MANIFEST, targets=live):
        print(native.run())
    print(
        "Per function: 96 ordinary, 80 caller, 80 factory, 638 complete alias cases, 10 incomplete"
    )


if __name__ == "__main__":
    if not __debug__:
        raise SystemExit("Enable assertions")
    with (
        tempfile.TemporaryDirectory(dir="/tmp") as tmp,
        patch.object(packet, "OUT", Path(tmp)),
    ):
        verify()
