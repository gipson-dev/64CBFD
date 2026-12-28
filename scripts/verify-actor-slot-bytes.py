"""Check current IDO, fitted, linked and native actor slot updates against retail."""
import csv
from pathlib import Path
import runpy
import shlex
import struct
import subprocess
import tempfile

from verify_ido_slots import GAME, payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START
from tools.tests import test_game_slot_byte_update_match as checks

NAME = 'func_1502EEF4'
STUBS = """typedef unsigned char u8; typedef unsigned int u32; typedef int s32;
static u8 D_800CC2D0[26*0x32C+16];
static s32 results[2],mutations[2],wantedSlot; static int calls[2],finalCalls,error;
s32 func_1502EE8C(s32 slot,s32 index) {
    if(slot!=wantedSlot || index<0 || index>1) {error=1; return 0;}
    calls[index]++;
    if(mutations[index]>=0) D_800CC2D0[slot*0x32C+0x6C+index]=mutations[index];
    return results[index];
}
void func_1507E3C0(u8 *actor) {
    if(actor!=D_800CC2D0+wantedSlot*0x32C) error=2;
    finalCalls++; actor[0x94]^=0x5A;
}
"""


class LiveChecks(checks.GameSlotByteUpdateMatchTests):
    # Reuse behavioral cases without the historical placeholder and guard setup.
    def receipt(self, name, **values):
        print(name, values, flush=True)

    def run_host(self, body):
        source = (GAME / 'src/game/generated_58F80.c').read_text()
        start = source.index('void func_1502EEF4(s32 actorSlot) {')
        routine = source[start:source.index('\n}', start) + 2]
        path = self.path / 'actor.c'
        exe = self.path / 'actor'

        def run(code, opt, expected):
            path.write_text(STUBS + code + '\nint run(void) {\n' + body + '\nreturn 0;\n}\n' + START)
            subprocess.run(native_command(opt) + ['-mstackrealign', path, '-o', exe],
                           cwd=self.root, check=True)
            self.assertEqual(subprocess.run([exe], timeout=15).returncode, expected)

        for profile in ('-O0', '-O2', '-O3'):
            run(routine, profile, 0)
        run(routine.replace('actor[0x6C] < 10', 'actor[0x6C] < 9'), '-O2', 1)
        run(routine.replace('state == 1', 'state == 3'), '-O2', 1)


def verify(tmp):
    obj = 'build/src/game/generated_58F80.c.o'
    plan = subprocess.check_output(['make', '-Bn', obj], cwd=GAME, text=True)
    cmd, = [shlex.split(line) for line in plan.splitlines() if f' -o {obj}.paired.compact ' in line]
    assert '-Wo,-nordstore' in cmd and f'--function-object {NAME}={obj}.paired.compact' in plan
    subprocess.run(cmd[:-2] + [tmp / 'owner.o', cmd[-1]], cwd=GAME, check=True)
    raw, refs = payload(tmp / 'owner.o', NAME)
    fitted, bindings = payload(GAME / obj, NAME)
    assert raw == fitted and len(raw) == 296 and refs == bindings and len(refs) == 6
    with (GAME / 'retail_word_patches.us.csv').open() as stream:
        assert not any(row['function'] == NAME for row in csv.DictReader(stream))

    case = LiveChecks()
    case.path, case.root = tmp, GAME.parent
    case.paths = {'elf': 'conker/build/conker.us.elf'}
    case.elf = (case.root / case.paths['elf']).read_bytes()
    case.rom = (GAME / 'conker.us.bin').read_bytes()
    reader = runpy.run_path(str(Path(__file__).with_name('verify-assembly-inventory.py')))
    game = reader['read_elf'](case.elf)[0]['.game'][1]
    assert game == case.rom[0x2D4B0:0x2275E0]

    def slot(entry, count):
        return list(struct.unpack_from(f'>{count}I', game, entry - 0x15000000))

    symbols = {'D_800CC2D0': checks.ACTORS, 'func_1502EE8C': checks.CLASSIFIER,
               'func_1507E3C0': checks.FINAL}
    case.retail = slot(0x1502EEF4, 74)
    case.raw = list(bound_blob(raw, refs, symbols))
    case.linked = list(bound_blob(fitted, bindings, symbols))
    assert case.retail == case.raw == case.linked
    case.classifier = slot(checks.CLASSIFIER, 26)
    case.final = slot(checks.FINAL, 80)
    case.dispatcher = slot(checks.dispatch.ENTRY, 88)
    case.assert_callees = ((case.classifier, 0x5C33C, 26), (case.final, 0xAB870, 80),
                           (case.dispatcher, 0x59234, 88))
    case.test_02_byte_gates_wide_returns_mutations_and_order()
    case.test_03_all_verified_fault_prefixes_and_reserved_hole()
    case.test_07_actual_native32_complete_C()
    case.test_09_actual_banked_classifier_and_final_actor_flags()
    case.test_11_actual_dispatcher_slot_forwarding_and_call_gates()


if __name__ == '__main__':
    with tempfile.TemporaryDirectory() as directory:
        verify(Path(directory))
