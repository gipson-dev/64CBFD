"""Verify the paired resource table and actor callback under the live IDO profile."""
import shlex
import shutil
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.tests import game_actor_angle_resource_150de458_caller as caller
from tools.tests import game_actor_angle_resource_150de458_native as native
from tools.tests import game_actor_angle_resource_150de458_oracle as guest

SOURCE = "src/game/generated_10B7D0.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_150DE458"


def verify(out):
    check_compiler({OBJ: [(NAME, 640, 6)]})
    plan = subprocess.check_output(["make", "-Bn", OBJ], cwd=GAME, text=True)
    cc = shlex.split(next(line for line in plan.splitlines()
                          if "/cc -c " in line and f" -o {OBJ}.compact " in line))
    raw = out / "qualified-owner.o"
    subprocess.run([*cc[:-2], raw, SOURCE], cwd=GAME, check=True)
    fitted = out / "qualified-padded.o"
    shutil.copyfile(GAME / OBJ, fitted)
    assert payload(raw, NAME) == payload(fitted, NAME)

    asm = (GAME / "asm/10B7D0.s").read_text()
    slot = asm.split("glabel " + NAME + "\n", 1)[1].split("endlabel " + NAME, 1)[0]
    ref = out / "retail-reference.o"
    text = (f".text\n.set noreorder\n.set noat\n.globl {NAME}\n.type {NAME},@function\n"
            f"{NAME}:\n{slot}\n.size {NAME},.-{NAME}\n")
    subprocess.run(["mips-linux-gnu-as", "-EB", "-march=vr4300", "-o", ref],
                   input=text, text=True, check=True)
    rom = (GAME / "conker.us.bin").read_bytes()
    elf = GAME / "build/conker.us.elf"
    frozen = out / "frozen/conker/build/conker.us.elf"
    frozen.parent.mkdir(parents=True)
    shutil.copyfile(elf, frozen)
    data = frozen.read_bytes()
    at = guest.elf_slot_offset(data, guest.ENTRY, 640)
    for obj in (ref, fitted, raw):
        assert struct.pack(">160I", *guest.words(obj)) == rom[0x10B908:0x10BB88] == data[at:at+640]

    guest.out = caller.out = native.out = out
    source = (GAME / SOURCE).read_text()
    native.selected = native.body(source, NAME)
    native.header = native.HEADERS.replace("D_80090204[]", "D_80090204[][2]")
    assert native.header.split("extern s32", 1)[1].strip() in source
    guest.main(expected_helpers=(True, True))
    caller.main()
    native.main()


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as tmp:
        verify(Path(tmp))
