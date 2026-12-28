"""Verify the direct route progress match against the US image and lap model."""
import csv
import itertools
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path
from unittest.mock import patch

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_record_progress_lap as lap
from tools.tests.test_game_record_progress_lap import (
    DEFAULT, STACK, LapOracle, base, changed, fixture, public, put, read, reference, source
)

GAME = ROOT / "conker"
UNIT = "src/game/generated_B3020.c"


def payload(path):
    text, functions, refs = source.parse_object(path)
    fn = functions[source.FUNCTION]
    start = fn["value"]
    end = start + fn["size"]
    return text[start:end], {i-start: v for i, v in refs.items() if start <= i < end}


def verify(out):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True).splitlines()
    pre = next(line for line in plan if line.endswith(" > build/" + UNIT))
    cmd = next(shlex.split(line) for line in plan if "/cc -c " in line and obj + ".compact " in line)
    unit = out / "owner.c"
    with unit.open("wb") as f:
        subprocess.run(shlex.split(pre.split(" > ")[0]), cwd=GAME, stdout=f, check=True)
    test = lap.ProgressLapTests()
    test.root, test.out = ROOT, out
    test.obj, test.padded = out / "owner.o", GAME / obj
    subprocess.run(cmd[:-2] + [test.obj, unit], cwd=GAME, check=True)
    code, bindings = payload(test.obj)
    assert len(code) == 848 and len(bindings) == 26
    assert (code, bindings) == payload(test.padded)
    with (GAME / "retail_word_patches.us.csv").open() as f:
        assert not any(r["function"] == source.FUNCTION for r in csv.DictReader(f))

    test.rom = (GAME / "conker.us.bin").read_bytes()
    image = (GAME / "build/conker.us.elf").read_bytes()
    for addr, length, rom in [(source.ENTRY, 848, source.ROM), (source.SELECTOR, 352, 0xB5D58)]:
        pos = source.elf_slot_offset(image, addr, length)
        assert image[pos:pos+length] == test.rom[rom:rom+length]
    test.truth = struct.unpack_from(">212I", test.rom, source.ROM)
    test.helper = struct.unpack_from(">88I", test.rom, 0xB5D58)
    data, functions = source.link_owner(ROOT, out, test.obj, source.OWNER)
    test.words = list(struct.unpack_from(">212I", data, functions[source.FUNCTION]["value"]))
    test.fixed = list(struct.unpack_from('>212I', image, source.elf_slot_offset(image, source.ENTRY, 848)))
    assert test.words == test.fixed
    # The original rebase harness expects a register permutation. Require identity.
    with patch.object(source, "normalized", list):
        test.test_04_independent_original_raw_padded_and_connected_helper_rebases()
    test.test_05_fault_prefixes_and_undefined_division_fail_closed()
    callers(test)
    owner = (GAME / UNIT).read_text()
    lo, hi = source.function_span(owner, source.FUNCTION)
    body = owner[lo:hi]
    with patch.object(source, "SELECTED", body):
        controls = lap.controls()
        controls["wrong-selector-order"] = body.replace("record[0x2D], record[0x2C],", "record[0x2C], record[0x2D],")
        controls["wrong-selector-mode"] = body.replace("*(s8 *)(record + 0x2F)", "0")
        controls["no-event-reload"] = body.replace(
            "D_800D2390 = 1;\n                kind = routes[record[0x2C]][15];", "D_800D2390 = 1;")
        assert all(v != body for v in controls.values())
        with patch.object(lap, "controls", return_value=controls):
            test.test_02_native32_O2_O0_UBSan_all_halfwords_and_result_controls()
    for p in out.glob("*.json"):
        print(p.name, p.read_text()[:400], flush=True)
    guest_cases(test)


def guest_cases(test):
    def cases():
        for p in lap.corpus():
            yield fixture(p)
        for seed, actor, timer in itertools.product((-32768,-1,0,1,32767), range(4), (100,1000,32001)):
            yield fixture(changed(DEFAULT, actor=actor, timer=timer), best_seed=seed)
        for alias, mode, clamp, goal, timer in itertools.product(
                range(1,7), (0,1), (0,1), (1,2,3), (100,360001,0x7FFFFFFF)):
            yield fixture(changed(DEFAULT, mode=mode, clamp=clamp, goal=goal, timer=timer), alias)
        for actor, count in itertools.product((-128,-1,127), (0,4,127,128)):
            yield fixture(changed(DEFAULT, actor=actor, count=count))

    seen = set()
    for n, (memory, args) in enumerate(cases(), 1):
        machine = test.compare(memory, args, (n % 2) * 8)[0]
        seen.update(machine.visits)
    print("Guest cases", n, "words visited", len(seen.intersection(range(source.ENTRY, source.ENTRY+848, 4))))


def callers(self):
    windows=((0x15087658,6,17),(0x15087720,9,16),(0x15088E24,3,20));count=0
    for entry,length,record_reg in windows:
        window=struct.unpack_from('>%dI'%length,self.rom,entry-0x14FD2B50);exit_pc=entry+length*4
        for phase,delta,ticks in itertools.product((0,8),(.2,-1.2),(0,2,5)):
            actual_delta=base.bits(1.) if record_reg==20 else base.add(base.bits(delta/2),base.bits(delta/2)) if record_reg==16 else base.bits(delta)
            memory,args=fixture(changed(DEFAULT,delta=actual_delta,ticks=ticks))
            expected,result,trace,calls=reference(memory,args);sp=STACK+phase
            for w in (self.words,self.fixed):
                connected=dict(zip(range(source.ENTRY,source.ENTRY+848,4),w))
                connected.update({exit_pc:0x8FBF03F0,exit_pc+4:0x03E00008,exit_pc+8:0})
                m=LapOracle(window,memory,args,self.helper,phase,entry,connected=connected)
                m.r[record_reg]=m.before[record_reg]=args[0]
                m.f[8]=base.bits(delta);m.f[18]=0x3F123456;m.f[20]=base.bits(1.);m.saved_f[0]=m.f[20]
                put(m.memory,sp+0x1D0,base.bits(delta/2));put(m.memory,sp+0x3F0,m.r[31]);m.run()
                self.assertEqual(m.forwarded,[args]);self.assertEqual((public(m.memory),m.r[2],m.calls),(public(expected),result,calls))
                if record_reg==17:self.assertEqual((m.f[18],read(m.memory,sp+0x15A,1)),(0x3F123456,result&255))
            count+=1
    self.receipt('caller',paired_bounded_windows=count,all_three_JAL_sites=True,actual_float_word_delivery=True,
        first_window_F18_and_low_step_byte=True,whole_parent_gameplay_not_claimed=True)

if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as folder:
        verify(Path(folder))
