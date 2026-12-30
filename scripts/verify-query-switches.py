"""Verify the scene, selector and camera switch tables against the US image and guest models."""
import csv
import shlex
import struct
import subprocess
import tempfile
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from tools.experiments.game_actor_classifier_candidates import sections
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_paired_ground_constructor_match import payload
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_selector_status_1509c7c8_oracle as selector
from tools.tests import game_camera_query_1509759c_guest as camera


C = ROOT / 'conker'
UNITS = [('C98F0', 0x1509C7C8, 77, 'jtbl_8009E440', 0x18, 6),
         ('C3E20', 0x1509759C, 127, 'jtbl_8009DED0_game', 0x68, 5)]


def scene_cases(code, table):
    """Replay the native test's command matrix in guest memory."""
    import hashlib
    from unicorn import Uc, UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN, UC_MODE_MIPS32, UC_HOOK_CODE
    from unicorn.mips_const import UC_MIPS_REG_A0, UC_MIPS_REG_PC, UC_MIPS_REG_RA, UC_MIPS_REG_SP, UC_MIPS_REG_V0
    from tools.tests.test_game_scene_script_dispatch import cases

    cpu = Uc(UC_ARCH_MIPS, UC_MODE_BIG_ENDIAN | UC_MODE_MIPS32)
    cpu.mem_map(0, 0x100000)
    cpu.mem_map(0x15000000, 0x100000)
    cpu.mem_write(0x1509C440, code)
    cpu.mem_write(0x9E440, table)
    read = cpu.reg_read
    seen = set()
    results = bytearray()

    def word(address):
        return int.from_bytes(cpu.mem_read(address, 4), 'big')

    def observe(cpu, pc, size, data):
        if 0x1509C440 <= pc < 0x1509C7C8:
            seen.add((pc - 0x1509C440) // 4)
            return
        if pc-4 in (0x15022190, 0x150221E8, 0x1509C8FC, 0x1501D348):
            return  # jr ra delay slot in the helper stub
        assert pc in (0x15022190, 0x150221E8, 0x1509C8FC, 0x1501D348), (hex(pc), values)
        events.extend((pc, word(0xBE9F0)))
        cpu.mem_write(0xBE9F0, bytes.fromhex('deadbeef'))
        args = [read(UC_MIPS_REG_A0+i) for i in range(4)]
        if pc == 0x1501D348:
            args.append(word(read(UC_MIPS_REG_SP)+16))
        events.extend(args[:2] if pc == 0x1509C8FC else args)

    for target in (0x15022190, 0x150221E8, 0x1509C8FC, 0x1501D348):
        cpu.mem_write(target, bytes.fromhex('03e0000800000000'))
    cpu.hook_add(UC_HOOK_CODE, observe)
    flags = (0xC35C2, 0xC35C3, 0xC3C99, 0xC3C9C)
    for values in cases():
        seq, cmd, length, lock, scene, *fields = values
        events = []
        cpu.mem_write(0x60000, struct.pack('>8I', seq, cmd, *fields))
        cpu.mem_write(0xBE9F0, struct.pack('>I', scene))
        cpu.mem_write(0xD3840, struct.pack('>I', length))
        cpu.mem_write(0xC35EA, bytes([lock]))
        for addr in flags:
            cpu.mem_write(addr, b'\xa5')
        for i, arg in enumerate((seq, cmd, 0x60000)):
            cpu.reg_write(UC_MIPS_REG_A0+i, arg)
        cpu.reg_write(UC_MIPS_REG_SP, 0x50000)
        cpu.reg_write(UC_MIPS_REG_RA, 0x15000000)
        cpu.emu_start(0x1509C440, 0x15000000, count=512)
        assert read(UC_MIPS_REG_PC) == 0x15000000
        assert len(events) <= 13 and read(UC_MIPS_REG_SP) == 0x50000
        row = events + [0]*(13-len(events)) + [word(0xBE9F0)]
        row.extend(cpu.mem_read(addr, 1)[0] for addr in flags)
        row.append(read(UC_MIPS_REG_V0) if cmd in (1, 3, 4) else 0)
        results.extend(struct.pack('<19I', *row))
    assert len(results) == 82080 and set(range(226)) - seen == {51, 176, 188}
    assert hashlib.sha256(results).hexdigest() == 'f6ac930d8a62f120c22df4e83b55f00faf27f8eefef872160e274a7fe89efd89'


def verify_scene(raw, obj, ledger, elf, rom, syms, table):
    name = 'func_1509C440'
    code, refs = payload(raw, name)
    fitted, sites = payload(obj, name)
    refs = {i: [(kind, 'jtbl_8009E440' if sym == '.rodata' else sym)
                for kind, sym in pairs] for i, pairs in refs.items()}
    assert len(code) == len(fitted) == 904 and len(refs) == len(sites) == 50
    changes = [i for i in range(0, 904, 4)
               if (code[i:i+4], refs.get(i)) != (fitted[i:i+4], sites.get(i))]
    assert changes == [0x240, 0x24C, 0x250, 0x254, 0x258, 0x25C]
    rows = [row for row in ledger if row['function'] == name]
    assert [int(r['offset'], 0) for r in rows] == changes
    for i, row in zip(changes, rows):
        assert row['omit'] == 'false' and not row['insert_after'] and not row['insert_after_relocations']
        for key, body, bindings in [('expected', code, refs), ('replacement', fitted, sites)]:
            assert int(row[key], 0) == struct.unpack_from('>I', body, i)[0]
            assert row[key+'_relocations'] == (','.join(':'.join(x) for x in bindings.get(i, [])) or '-')
    start = elf_slot_offset(elf, 0x1509C440, 904)
    target = elf[start:start+904]
    offset = 0x9C440 + 0x2D4B0
    assert target == rom[offset:offset+904]
    assert struct.pack('>226I', *bound_blob(fitted, sites, syms, elf_order=True)) == target
    for addr, op in ((0x800884D4, 0x1509C440), (0x150AE180, 0x0060F809)):
        pos = elf_slot_offset(elf, addr, 4)
        loc = addr - (0x7FE5B540 if addr >= 0x80000000 else 0x15000000-0x2D4B0)
        assert elf[pos:pos+4] == rom[loc:loc+4] == struct.pack('>I', op)
    scene_cases(target, table)
    scene_cases(struct.pack('>226I', *bound_blob(code, refs, syms, elf_order=True)), table)
    print(name, '1080 cases each for raw and linked code, 223 reachable words')


def verify(private=None):
    with tempfile.TemporaryDirectory(dir=C/'build', prefix='query-') as scratch:
        check_objects(private, Path(scratch))


def check_objects(private, scratch):
    elf = (private/'test.elf' if private else C/'build/conker.us.elf').read_bytes()
    rom = (C/'conker.us.bin').read_bytes()
    syms = {n: r[1] for _, n, r, _ in symbol_rows(elf) if n}
    with (private/'guards.csv' if private else C/'retail_word_patches.us.csv').open() as ledger:
        rows = list(csv.DictReader(ledger))
        guards = {row['function'] for row in rows}
    for unit, entry, count, base, offset, size in UNITS:
        obj = private/f'generated_{unit}.o' if private else C/f'build/src/game/generated_{unit}.c.o'
        name = f'func_{entry:08X}'
        address = int(base[5:13], 16)
        assert name not in guards and syms[name] == entry and syms[base] == address
        data, refs = payload(obj, name)
        assert len(data) == 4*count
        start = elf_slot_offset(elf, entry, len(data))
        off = entry - 0x15000000 + 0x2D4B0
        words = bound_blob(data, refs, syms, elf_order=True)
        assert struct.pack(f'>{count}I', *words) == elf[start:start+len(data)] == rom[off:off+len(data)]
        table = address + offset
        pos = elf_slot_offset(elf, table, size*4)
        literals = elf[pos:pos+size*4]
        orig = table - 0x7FE5B540
        assert literals == rom[orig:orig+size*4]
        raw = Path(str(obj)+'.compact')
        if not private:
            # Make discards the compact object. Replay only the IDO compile,
            # keeping the output path relative because IDO splits on spaces.
            target = obj.relative_to(C).as_posix()
            dry = subprocess.check_output(['make', '-nB', target], cwd=C, text=True)
            command, = [shlex.split(line) for line in dry.splitlines()
                        if line.startswith('../ido/') and target+'.compact' in line]
            raw = scratch/raw.name
            out = command.index('-o') + 1
            assert command[out] == target+'.compact'
            command[out] = raw.relative_to(C).as_posix()
            subprocess.run(command, cwd=C, check=True)
        from tools.pad_generated_object import parse_object
        start = parse_object(raw)[1][name]['value']
        body, original = payload(raw, name)
        translated = {i: [(k, base if s == '.rodata' else s) for k, s in rows]
                      for i, rows in original.items()}
        assert body == data and list(translated.items()) == list(refs.items())
        pool = sections(raw)
        rel = list(struct.iter_unpack('>II', pool['.rel.rodata'][1]))
        assert rel == [(i, 0x102) for i in range(0, offset+size*4, 4)]
        # Both preceding dispatchers now emit the full table layout.
        if unit == 'C3E20':
            assert 'func_15096D78' not in guards
        previous = 0x1509C440 if unit == 'C98F0' else 0x15096D78
        prior = parse_object(raw)[1][f'func_{previous:08X}']
        before = elf_slot_offset(elf, address, offset)
        assert elf[before:before+offset] == rom[orig-offset:orig]
        for i in range(0, offset, 4):
            dest = struct.unpack_from('>I', pool['.rodata'][1], i)[0] - prior['value']
            assert dest % 4 == 0 and 0 <= dest < prior['size']
            assert previous + dest == struct.unpack_from('>I', elf, before+i)[0]
        if unit == 'C98F0':
            verify_scene(raw, obj, rows, elf, rom, syms, elf[before:before+offset])
        for i in range(0, size*4, 4):
            dest = struct.unpack_from('>I', pool['.rodata'][1], offset+i)[0] - start
            assert dest % 4 == 0 and 0 <= dest < len(data)
            assert entry + dest == struct.unpack_from('>I', literals, i)[0]
        pairs = [i for i, rows in refs.items() if rows[0][1] == base]
        assert len(pairs) == 2
        assert int.from_bytes(data[pairs[1]+2:pairs[1]+4], 'big') == offset
        for address in range(0x80408000-offset-4, 0x80408004, 4):
            moved = bound_blob(data, refs, {**syms, base: address}, elf_order=True)
            for hi, lo in zip(pairs[::2], pairs[1::2]):
                assert refs[hi] == [('R_MIPS_HI16', base)] and refs[lo] == [('R_MIPS_LO16', base)]
                actual = ((moved[hi//4] & 65535) << 16) + ((moved[lo//4] & 65535) ^ 32768) - 32768
                assert actual == address + int.from_bytes(data[lo+2:lo+4], 'big')
        print(name, 'and switch bindings verified')
        seen = set()
        if entry == selector.ENTRY:
            for number, c in enumerate(selector.cases(), 1):
                initial = selector.fixture(c)
                expected = selector.reference(initial, c)
                m = selector.Oracle(words, initial, c).run()
                assert (m.memory, m.r[2], m.reads) == expected
                seen.update(m.visits)
        else:
            for number, c in enumerate(camera.corpus(), 1):
                initial = camera.fixture(c)
                expected = camera.reference(initial, c)
                m = camera.Machine(words, c, dict(initial), False).run()
                assert (camera.public(m.memory), m.calls, m.r[2]) == expected
                seen.update(m.visits)
        assert set(range(entry, entry+len(data), 4)) <= seen
        print(number, 'guest cases')


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Assertions required')
    verify()
