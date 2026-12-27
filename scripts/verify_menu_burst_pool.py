"""Check the menu emitter's literal pool before binding it to the US image."""
from pathlib import Path
import sys

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.pad_generated_object import parse_object

BASE = "D_8009FD68"
NAME = "func_150B82D0"


def check(obj, rom):
    data = sections(obj)[".rodata"][1]
    if len(data) != 32 or data != rom[0x244828:0x244848]:
        raise ValueError("menu particle literals differ from the US image")
    text, functions, refs = parse_object(obj)
    if set(functions) != {NAME} or functions[NAME]["size"] != 752:
        raise ValueError("unexpected menu particle unit")
    sites = sorted((at, kind) for at, entries in refs.items()
                   for kind, name in entries if name == ".rodata")
    if [kind for _, kind in sites] != ["R_MIPS_HI16", "R_MIPS_LO16"] * 8:
        raise ValueError("expected eight menu particle literal pairs")
    addends = [int.from_bytes(text[at+2:at+4], "big") for at, _ in sites]
    if any(addends[::2]) or addends[1::2] != list(range(0, 32, 4)):
        raise ValueError("unexpected menu particle literal order")


if __name__ == "__main__":
    _, owner, option, binding = sys.argv
    name, path = binding.split("=", 1)
    if option != "--literal-object" or name != BASE or NAME in parse_object(owner)[1]:
        raise ValueError("expected standalone menu particle literal unit")
    check(Path(path), (ROOT / "conker/conker.us.bin").read_bytes())
