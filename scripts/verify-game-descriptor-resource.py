"""Check the direct descriptor constructor against the US image and Note 2785 fixtures."""
import ast
from pathlib import Path
import struct
import subprocess
import tempfile
from unittest.mock import patch

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments import game_resource_constructor_15157010_packet as packet
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob

# The historical guest model reads its symbol table from a baseline at import.
# Use the live build in this standalone process without editing that snapshot.
with tempfile.TemporaryDirectory(dir='/tmp') as folder:
    root = Path(folder)
    (root / 'baseline').symlink_to(GAME.parent, target_is_directory=True)
    with patch.object(packet, 'OUT', root):
        from tools.tests import game_resource_constructor_15157010_guest as guest
        from tools.tests import game_resource_constructor_15157010_native as native
        from tools.tests.game_resource_constructor_15157010_caller import Caller


def check_guest(words, rom):
    cases = guest.cases()
    assert len(cases) == 2186
    seen = set()
    for case in cases:
        seen.update(guest.check(words, case).visits)
    call = struct.pack('>I', 0x0C000000 | (guest.ENTRY >> 2))
    sites = [i for i in range(0, len(rom)-3, 4) if rom[i:i+4] == call]
    assert sites == [0x128438, 0x184D88, 0x1EBF5C, 0x1ECA88, 0x204200], sites
    for site in sites:
        for case in (guest.Case(), guest.Case(success=0), guest.Case(records=0, mutation=1, phase=8)):
            Caller(words, case, site).finish()
    for case in (guest.Case(), guest.Case(success=0), guest.Case(records=0),
                 guest.Case(mutation=1, private=1, phase=8), guest.Case(mutation=3, failure=1)):
        Caller(words, case, 0, whole=True).finish()
    print('Guest cases', len(cases), 'words reached', len(seen & set(range(guest.ENTRY, guest.ENTRY+436, 4))))


def native_row(case, words):
    initial = guest.Machine(words, case).initial
    mem, calls, _, result = guest.reference(initial, case)
    inputs = (case.flags, case.success, case.records, case.limit, case.selector, case.scale,
              case.value, case.extra, case.mode, case.owner, case.mutation, case.failure, case.seed)
    matrix = (0x3E0, 0x3E4)
    hashes = (native.digest(mem, guest.NODE, 512, native.WORDS if case.success else ()),
              native.digest(mem, guest.CHILD, 1024, matrix if case.success and case.mutation != 3 else ()),
              native.digest(mem, guest.ALT, 1024, matrix if case.success and case.mutation == 3 else ()),
              native.digest(mem, guest.DESC, 256, (8, 12)))

    def array(values):
        return '{' + ','.join(map(str, values)) + '}'

    def unsigned(values):
        return array(hex(guest.u32(value)) + 'u' for value in values)

    events = [array([list(guest.COUNTS).index(target), unsigned(args)]) for target, args in calls]
    assert len(events) <= 12
    return array([unsigned(inputs), unsigned(hashes), hex(result)+'u', len(calls), array(events)])


def check_native(words, source):
    # Reuse the embedded SDK32 harness without executing its pinned adoption workflow.
    tree = ast.parse(Path(native.__file__).read_text())
    harness, = [n.value for n in ast.walk(tree) if isinstance(n, ast.Constant)
                and isinstance(n.value, str) and n.value.startswith('SOURCE\n') and 'ROWS' in n.value]
    harness = harness.replace('s32 func_1503F5B8(', 'void func_1503F5B8(').replace('return 0xabcd1234;', 'return;')
    cases = [c for c in guest.cases() if not (c.alias or c.private or c.desc)
             and -2 <= c.limit <= 3 and c.extra <= 0x100 and c.scale & 0x7F800000 != 0x7F800000]
    for records in (-3, 0x7FFFFFFF):
        case = guest.Case(records=records, limit=0)
        guest.check(words, case)
        cases.append(case)
    assert len(cases) == 2059
    harness = harness.replace('ROWS', ',\n'.join(native_row(c, words) for c in cases))
    start = source.rindex('void *func_15167A68(', 0, source.index('s32 func_15157010('))
    end = source.index('\n}', source.index('s32 func_15157010(', start)) + 2
    body = '#include <ultra64.h>\n#include <string.h>\nextern s32 D_80082FA0;\n'
    body += source[start:end].replace('func_15157010(', 'subject(')
    variants = [(body, opt, 0) for opt in ('-O0', '-O2', '-O3')]
    for before, after in [('index < 4', 'index < 3'), ('index <= D_80082FA0', 'index < D_80082FA0'),
                          ('bufferRecords != 0', 'bufferRecords == 0'), ('kind = 0x36', 'kind = 0x35'),
                          ('flags & 0x80', 'flags & 0x40'), ('0x58);', '0x54);'),
                          ('node + 0x118', 'node + 0x11C'), ('+ 0x3E4)', '+ 0x3DC)')]:
        assert body.count(before) == 1, before
        variants.append((body.replace(before, after), '-O2', 1))
    with tempfile.TemporaryDirectory(dir='/tmp') as folder:
        src, exe = Path(folder)/'unit.c', Path(folder)/'test'
        for variant, opt, expected in variants:
            src.write_text(harness.replace('SOURCE', variant))
            subprocess.run(native.native_command(opt) + ['-fno-inline', '-fstrict-aliasing',
                           src, '-o', exe], cwd=GAME.parent, check=True)
            run = subprocess.run([exe], capture_output=True, timeout=20)
            assert (run.returncode, run.stderr) == (expected, b''), (opt, expected, run.stderr)
    print('Native cases per profile', len(cases), 'negative controls', len(variants)-3)


def main():
    obj = 'build/src/game/generated_183640.c.o'
    name = 'func_15157010'
    check_compiler({obj: [(name, 436, 10)]})
    elf = (GAME/'build/conker.us.elf').read_bytes()
    symbols = {n: row[1] for _, n, row, _ in symbol_rows(elf) if n}
    words = bound_blob(*payload(GAME/obj, name), symbols)
    rom = (GAME/'conker.us.bin').read_bytes()
    at = elf_slot_offset(elf, guest.ENTRY, 436)
    assert struct.pack('>109I', *words) == rom[0x1844C0:0x184674] == elf[at:at+436]
    check_guest(words, rom)
    check_native(words, (GAME/'src/game/generated_183640.c').read_text())


if __name__ == '__main__':
    main()
