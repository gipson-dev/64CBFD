"""Verify the unguarded record resource lifecycle against the US image and SDK32."""
import csv
import hashlib
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
GAME = ROOT / "conker"
sys.path.insert(0, str(ROOT))
from tools.experiments import game_record_resource_activation_15113c88_compile as record
from tools.experiments.game_actor_classifier_candidates import sections
from tools.tests import game_record_resource_activation_15113c88_guest as guest
from tools.tests import game_record_resource_activation_15113c88_native as native


def check_native(tmp, source, cases):
    start = source.rindex('#include "structs.h"', 0, source.index("void func_15113C88(void) {"))
    body = source[start:source.index("\n}", start) + 2]
    rows = tmp / "rows.bin"
    rows.write_bytes(b"".join(native.packed(case) for case in cases))
    asm = tmp / "rows.S"
    asm.write_text('.section .rodata\n.balign 4\n.global rows\nrows:\n'
                   f'.incbin "{rows}"\n.section .note.GNU-stack,"",@progbits\n')
    placement = [f"-Wl,--section-start=.test_{name}={addr:#x}" for name, addr in (
        ("records_a", guest.A), ("records_b", guest.B),
        ("resource_a", guest.RA), ("resource_b", guest.RB))]
    entry = native.START.replace("void _start(void)",
                                 "__attribute__((force_align_arg_pointer)) void _start(void)")
    unit = tmp / "native.c"
    exe = tmp / "native"
    unit.write_text("#include <ultra64.h>\nextern s32 D_800DBEF0,D_80082FA0;\n"
                    "extern u8 *D_800DBEF4;\n" + body + f"\n#define ROW_COUNT {len(cases)}\n"
                    + native.RUNTIME + entry)
    for opt in ("-O0", "-O2", "-O3"):
        subprocess.run(native.native_command(opt, True) + [
            "-fstrict-aliasing", "-fno-inline", *placement, unit, asm, "-o", exe],
            cwd=ROOT, check=True)
        result = subprocess.run([exe], capture_output=True, check=True)
        assert not result.stdout and not result.stderr


def verify(tmp):
    with (GAME / "retail_word_patches.us.csv").open() as table:
        assert not any(row["function"] == record.FN for row in csv.DictReader(table))
    target = "build/" + record.SOURCE + ".o"
    plan = subprocess.check_output(["make", "-n", "-W", record.SOURCE, target],
                                   cwd=GAME, text=True)
    command, = [shlex.split(line.split(" &&")[0]) for line in plan.splitlines()
                if "/cc -c " in line and target + ".compact " in line]
    assert command[-3:] == ["-o", target + ".compact", record.SOURCE]
    obj = tmp / "raw.o"
    subprocess.run(command[:-2] + [obj, record.SOURCE], cwd=GAME, check=True)
    raw, refs = record.payload(obj, record.FN)
    assert (raw, refs) == record.payload(GAME / target, record.FN)
    assert hashlib.sha256(raw).hexdigest() == "322eaec7adb96957231fa447b9a1a4cd203cadabdf6f85c0d1d1f3a8cf92cdb8"
    elf = GAME / "build/conker.us.elf"
    syms = {name: fields[1] for _, name, fields, _ in record.symbol_rows(elf.read_bytes()) if name}
    base, game = sections(elf)[".game"]
    linked = game[record.ENTRY-base:record.END-base]
    words = tuple(record.bound_blob(raw, refs, syms))
    assert struct.pack(">115I", *words) == linked
    images = [("raw", words), ("linked", struct.unpack(">115I", linked))]
    cases = list(guest.corpus())
    assert len(cases) == 2876
    check_native(tmp, (GAME / record.SOURCE).read_text(), cases)
    for case in cases:
        guest.compare(case, images)
    # Replay the production caller's jal and delay slot in the existing oracle.
    (tmp / "original-func_15019130.bin").write_bytes(game[0x15019130-base:0x1501933C-base])
    with patch.object(record, "O", tmp):
        assert guest.callers(images) == 16
    faults = guest.fault_prefixes(images)
    print(f"115 unguarded words, {len(cases)} cases per image and native profile, "
          f"16 caller runs, {faults} fault prefixes")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        verify(Path(directory))
