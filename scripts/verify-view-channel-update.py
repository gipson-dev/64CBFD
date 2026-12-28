"""Check guard-free view channel publication and both output-array addends."""
import csv
import itertools
import json
import os
from pathlib import Path
import shlex
import struct
import subprocess
import sys
import tempfile
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

UNIT = "src/game/generated_10ED10.c"
NAME = "func_150E1860"
ENTRY = 0x150E1860


def images(tmp):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True)
    assert "--preserve-relocation-order " + NAME in plan
    cmd, = [shlex.split(line) for line in plan.splitlines() if f" -o {obj}.compact " in line]
    raw = tmp / "channels.o"
    subprocess.run([*cmd[:-2], raw, UNIT], cwd=GAME, check=True)
    code, refs = payload(raw, NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert len(code) == 588 and code == fitted and len(refs) == 16
    assert list(refs.items()) == list(bindings.items())
    with (GAME / "retail_word_patches.us.csv").open() as ledger:
        assert all(r["function"] != NAME for r in csv.DictReader(ledger))
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    assert symbols["D_800889E0"] == symbols["D_800889D0"] + 16
    words = tuple(bound_blob(code, refs, symbols, elf_order=True))
    assert words == struct.unpack_from(">147I", rom, 0x10ED10)
    assert [i for i, r in refs.items() if r[0][1] == "D_800889D0"] == [112, 148, 116, 144]

    # Cross a signed LO16 carry between output[0] and output + 4.
    for base in (0x800889D0, 0x80347FF0, 0x80358000):
        values = dict(symbols, D_800889D0=base)
        expected = list(words)
        for hi, lo, addr in ((28, 37, base), (29, 36, base + 16)):
            expected[hi] = (words[hi] & 0xFFFF0000) | ((addr + 0x8000) >> 16)
            expected[lo] = (words[lo] & 0xFFFF0000) | (addr & 0xFFFF)
        for owner in (raw, GAME / obj):
            exe = tmp / "channels.elf"
            subprocess.run(["mips-linux-gnu-ld", "-m", "elf32btsmip", "-e", NAME,
                            "-Ttext", hex(ENTRY), "-o", exe, owner,
                            *[f"--defsym={n}={values[n]:#x}" for n in sorted({r[0][1] for r in refs.values()})]],
                           check=True)
            linked = exe.read_bytes()
            at = elf_slot_offset(linked, ENTRY, 588)
            assert struct.unpack_from(">147I", linked, at) == tuple(expected)

    def checked(address, length, offset=None):
        if offset is None:
            offset = address - 0x15000000 + 0x2D4B0
        at = elf_slot_offset(elf, address, length)
        data = rom[offset:offset+length]
        assert elf[at:at+length] == data
        return data

    assert checked(ENTRY, 592)[588:] == bytes(4)
    for addr, size in ((0x15130230, 17), (0x1509BE40, 92), (0x1509BFB0, 92), (0x150495B0, 54)):
        (tmp / f"original-func_{addr:08X}-v12.bin").write_bytes(checked(addr, size*4))
    table = checked(0x80089670, 144, 0x22E130)
    assert struct.unpack_from(">I", table, 140)[0] == ENTRY
    (tmp / "original-callback-table-v12.bin").write_bytes(table)
    return words


def guest(words):
    from tools.tests import game_view_channels_150e1860_match_boundaries as dispatch
    from tools.tests import game_view_channels_150e1860_match_connected as helpers
    from tools.tests import game_view_channels_150e1860_match_model as model
    visits = set()
    for count, case in enumerate(model.cases(), 1):
        visits.update(model.check(words, case).visits)
    reachable = dispatch.cfg(words)
    assert set(range(147)) - reachable == {94, 127}
    assert {ENTRY + 4*i for i in reachable} <= visits
    print(count, "guest cases", len(reachable), "reachable instructions", flush=True)
    replies = list(itertools.product((0, 1), repeat=5)) + [(0xFFFFFFFF, 2, 0x80000000, 1, 0)]
    for count, (q, mode, phase, rm) in enumerate(itertools.product(replies, (0, 7), (0, 8), range(4)), 1):
        c = model.Case(replies=q, mode=mode, phase=phase, fcsr=rm | 0x54)
        m = dispatch.machine(words, c).run()
        expected, calls, observations = model.reference(m.initial, c)
        assert m.calls == [(ENTRY, (model.VIEW,))] + calls and m.observations[1:] == observations
        assert model.public(m.memory) == model.public(expected) and m.fcsr == c.fcsr
        assert m.r[16:24] == m.before[16:24] and m.r[28:] == m.before[28:]
    bypass = dispatch.machine(words, model.Case(), index=0).run()
    assert not bypass.calls and model.public(bypass.memory) == model.public(bypass.initial)
    print(count, "dispatcher cases and slot-zero bypass", flush=True)
    _, leaves = helpers.inputs()
    patterns = [replies[i] for i in (0, 24, 20, 18, 30)]
    tests = itertools.product(patterns, (0., 300.), (-40., 0., 40.), (0., .125, 1.), (0, 5), (0, 8), range(4))
    for count, (q, p, v, dt, mode, phase, rm) in enumerate(tests, 1):
        c = model.Case(replies=q, current=(model.bits(p),)*4, velocity=(model.bits(v),)*4,
                       dt=model.bits(dt), mode=mode, phase=phase, fcsr=rm)
        m = helpers.Connected(words, c).run()
        expected, calls, observations, leaf_calls, csr = helpers.connected_reference(m.initial, c, leaves)
        assert (m.calls, m.observations, m.leaves) == (calls, observations, leaf_calls)
        assert model.public(m.memory) == model.public(expected) and m.fcsr == csr
    print(count, "connected helper cases", flush=True)


def native(tmp, words):
    from tools.tests import game_view_channels_150e1860_match_native as n
    with patch.object(n, "streams", lambda: (words, words)):
        count = n.vectors()
    (tmp / "native-v17.h").write_text(n.HEADER)
    providers = tmp / "providers.c"
    driver = tmp / "driver.c"
    # The historical harness predates the recovered variadic submission ABI.
    prefix, old = n.PROVIDERS.split("void func_1509BFB0(", 1)
    assert old.rstrip().endswith("}")
    providers.write_text(prefix + """
s32 func_1509BFB0(s32 count, ...) {
    __builtin_va_list va;
    u32 a[4], j;
    const Row *r = &rows[rowIndex];
    __builtin_va_start(va, count);
    a[0] = (u32)count;
    for (j = 1; j < 4; j++) a[j] = (u32)__builtin_va_arg(va, s32);
    __builtin_va_end(va);
    call(0x1509BFB0, a, 4);
    check(++submitIndex <= 4);
    if (!bad && (r->mode & 4)) {
        view.unk84 ^= (s32)0x80000001u;
        for (j = 0; j < 4; j++) D_80088990[j] = 17.25f + 31.f*(f32)submitIndex + (f32)j;
    }
    return 0;
}
""")
    driver.write_text(n.DRIVER + n.START.replace("void _start(void)",
                                                "__attribute__((force_align_arg_pointer)) void _start(void)"))
    source = (GAME / UNIT).read_text()
    changes = [("channel < 4", "channel < 3"), ("0x80021010", "0x80021000"),
               ("192.0f", "193.0f"), ("4.0f, 6.0f", "5.0f, 6.0f"), ("0x2000)", "0x2001)"),
               ("(u8)(u32)", "(u16)(u32)"), ("0x7FFDEFFF", "0x7FFFFFFF")]
    controls = [source.replace(a, b) for a, b in changes]
    assert len(set([source, *controls])) == len(changes)+1
    for opt, body in [(opt, source) for opt in ("-O0", "-O2", "-O3")] + [("-O2", b) for b in controls]:
        path, exe = tmp / "selected.c", tmp / "native"
        path.write_text(body + '\n#include "native-v17.h"\n')
        flags = n.native_command(opt) + ["-fstrict-aliasing", "-fsanitize=float-cast-overflow",
                                         "-Werror=lto-type-mismatch"]
        if opt != "-O0":
            flags.append("-flto")
        subprocess.run([*flags, path, providers, driver, tmp / "native-vectors-v17.c", "-o", exe],
                       cwd=GAME.parent, check=True)
        assert (subprocess.run([exe], timeout=10).returncode == 0) == (body == source)
    print(count, "native vectors per profile and", len(controls), "controls")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        tmp = Path(folder)
        words = images(tmp)
        # Supply the current ELF to the old oracle without requiring its historical build.
        manifest = GAME.parent / "tools/experiments/game_view_channels_150e1860_match_manifest.json"
        baseline = tmp / json.loads(manifest.read_text())["build"] / "baseline/conker/build"
        baseline.mkdir(parents=True)
        (baseline / "conker.us.elf").symlink_to((GAME / "build/conker.us.elf").resolve())
        os.environ["CBFD_CONSUMER_ROOT"] = folder
        os.environ["CBFD_VIEW_CHANNELS_150E1860_OUT"] = folder
        (tmp / "conker/build/game-view-color-script-150d08c0-private").mkdir(parents=True)
        guest(words)
        native(tmp, words)
