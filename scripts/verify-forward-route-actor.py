"""Verify the direct forward route selector against retail and the original assembly."""
import json
from unittest.mock import patch
import csv
import itertools
import shlex
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.tests import test_game_record_forward_selector as oracle
from tools.tests.test_game_record_forward_selector import (
    RECORDS, addr, base, fixture, put, source,
)
from tools.pad_generated_object import parse_object

GAME = ROOT / "conker"
UNIT = "src/game/generated_B3020.c"


def payload(path):
    text, functions, refs = parse_object(path)
    fn = functions[source.FUNCTION]
    start = fn["value"]
    end = start + fn["size"]
    return text[start:end], {i-start: v for i, v in refs.items() if start <= i < end}


def guest(self):
    self.assertEqual(self.fixed,list(self.truth));seen=set();count=0
    for n,d in itertools.product(range(256),(-1,0)):
        memory,args=fixture(n,direction=d);models=self.compare(memory,args);seen.update(models[0].visits);count+=1
    for index,d,p,active,phase in itertools.product((0,3,127),(-2147483648,0,2147483647),range(10),(False,True),(0,8)):
        memory,args=fixture(3,index,d,p,active);models=self.compare(memory,args,phase);seen.update(models[0].visits);count+=1
    for alias,n,d,phase in itertools.product(range(1,9),(2,3,16),(0,-1),(0,8)):
        memory,args=fixture(n,direction=d,alias=alias);self.compare(memory,args,phase);count+=1
    for own_id,candidate_id,slot,value in itertools.product((-128,-1,0,127),(-128,-1,127),(0,128,255),(0x80000000,0x7FC12345)):
        memory,args=fixture(2)
        origin=addr(source.ACTORS+own_id*0x32C);candidate=addr(source.ACTORS+candidate_id*0x32C)
        put(memory,RECORDS+0x31,own_id,1);put(memory,RECORDS+0x84+0x31,candidate_id,1)
        put(memory,candidate+0x14,base.bits(-2.));put(memory,candidate+0x1C,0)
        put(memory,origin+0x14,0);put(memory,origin+0x1C,0);put(memory,origin+0x124,slot,1)
        put(memory,RECORDS+0x84,value);self.compare(memory,args);count+=1
    self.assertTrue(set(range(source.ENTRY,source.ENTRY+428,4))<=seen)
    self.receipt('guest',three_way_cases=count,all256_count_bytes=True,all107_words=True,
        alias_patterns=8,signed_actor_ID_and_exclusion_wrap_boundaries=72,
        ordered_reads_and_writes=True,complete_public_memory=True,saved_F20_F21_F22_F23=True)

def verify(out):
    obj = "build/" + UNIT + ".o"
    plan = subprocess.check_output(["make", "-Bn", obj], cwd=GAME, text=True).splitlines()
    pre = next(line for line in plan if line.endswith(" > build/" + UNIT))
    unit = out / "owner.c"
    with unit.open("wb") as stream:
        subprocess.run(shlex.split(pre.split(" > ")[0]), cwd=GAME, stdout=stream, check=True)
    fitted = payload(GAME / obj)
    cmd = next(shlex.split(line) for line in plan
               if "/cc -c " in line and obj + ".compact " in line)
    test = oracle.ForwardSelectorTests()
    test.root, test.out, test.installed = ROOT, out, True
    test.obj = out / "raw.o"
    subprocess.run(cmd[:-2] + [test.obj.relative_to(GAME), unit.relative_to(GAME)], cwd=GAME, check=True)
    test.raw, test.bindings = payload(test.obj)
    assert len(test.raw) == 428 and len(test.bindings) == 10
    assert (test.raw, test.bindings) == fitted
    with (GAME / "retail_word_patches.us.csv").open() as f:
        assert not any(row["function"] == source.FUNCTION for row in csv.DictReader(f))
    test.padded = GAME / obj
    test.rom = (GAME / "conker.us.bin").read_bytes()
    test.truth = struct.unpack_from(">107I", test.rom, source.ROM)
    image = (GAME / "build/conker.us.elf").read_bytes()
    (out / "before-01").write_bytes(image)
    offset = source.elf_slot_offset(image, source.ENTRY, 428)
    test.fixed = list(struct.unpack_from(">107I", image, offset))
    data, functions = source.link_owner(ROOT, out, test.obj, source.OWNER)
    test.words = list(struct.unpack_from(">107I", data, functions[source.FUNCTION]["value"]))
    assert test.words == test.fixed == list(test.truth)
    text = (GAME / UNIT).read_text()
    start = text.index("u8 *" + source.FUNCTION + "(")
    body = text[start:text.index("\n}", start)+2] + "\n"
    with patch.object(source, "SELECTED", body):
        controls = oracle.controls()
        controls["cached-id"] = controls["cached-id"].replace(
            "selected = ROUTE_ACTOR(record);", "selected = D_800CC2D0 + candidateId * 0x32C;")
        controls["cached-table"] = controls["cached-table"].replace(
            "    u8 *record;", "    u8 *table = D_800872A0;\n    u8 *record;")
        assert all(candidate != body for candidate in controls.values())
        with patch.object(oracle, "controls", return_value=controls):
            test.test_02_native32_O2_O0_UBSan_and_result_controls()
            test.test_03_guest_controls_change_results_not_only_private_scratch()
    # Disable the historical guard transform for all three link layouts.
    with patch.object(source, "normalized", list):
        test.test_04_independent_original_raw_padded_relocations()
    test.test_05_access_fault_prefixes()
    test.test_06_retained_assembly_caller_window()
    guest(test)
    for path in sorted(out.glob("*.json")):
        print(path.stem, json.loads(path.read_text()))


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir=GAME / "build") as folder:
        verify(Path(folder))
