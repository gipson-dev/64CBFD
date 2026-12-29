"""Verify the US guard-free angular particle emitters from the Make compiler command."""
import csv
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob

GAME = ROOT / "conker"
SOURCE = "src/game/generated_DFBF0.c"
OBJECT = "build/" + SOURCE + ".o"
# Entry, word count, relocation sites, registry address and prepared image offset.
EMITTERS = (
    (0x150B2EB4, 181, 20, 0x8008AA24, 0x22F4E4),
    (0x150B3188, 329, 70, 0x8008AA28, 0x22F4E8),
)


def main():
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        guarded = {row["function"] for row in csv.DictReader(stream)}
    elf = GAME / "build/conker.us.elf"
    image = elf.read_bytes()
    symbols = {name: row[1] for _, name, row, _ in symbol_rows(image) if name}
    base, game = sections(elf)[".game"]
    plan = subprocess.check_output(["make", "-Bn", OBJECT], cwd=GAME, text=True)
    command, = [shlex.split(line) for line in plan.splitlines()
                if "/cc -c " in line and line.endswith(" -o " + OBJECT + ".compact " + SOURCE)]
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        target = Path(tmp) / "particle.o"
        command[-2] = str(target)
        subprocess.run(command, cwd=GAME, check=True)
        with (GAME / "conker.us.bin").open("rb") as retail:
            for entry, count, sites, registry, offset in EMITTERS:
                name = f"func_{entry:08X}"
                if name in guarded or symbols.get(name) != entry:
                    raise ValueError(f"Guarded or relocated emitter {name}")
                raw, refs = payload(target, name)
                if len(raw) != count * 4 or len(refs) != sites:
                    raise ValueError(f"Unexpected extent or relocation count for {name}")
                if (raw, refs) != payload(GAME / OBJECT, name):
                    raise ValueError(f"Compiler output or bindings changed during fitting for {name}")
                bound = struct.pack(f">{count}I", *bound_blob(raw, refs, symbols))
                linked = game[entry - base:entry - base + len(raw)]
                retail.seek(0x2D4B0 + entry - 0x15000000)
                if bound != linked or linked != retail.read(len(raw)):
                    raise ValueError(f"Emitter differs from retail at {name}")
                pos = elf_slot_offset(image, registry, 4)
                retail.seek(offset)
                if image[pos:pos + 4] != struct.pack(">I", entry) or retail.read(4) != image[pos:pos + 4]:
                    raise ValueError(f"Unexpected callback entry for {name}")
                print(f"{name} directly matches {count} words and {sites} relocations")


if __name__ == "__main__":
    main()
