"""Check the installed wide packet emitter against IDO, the US image and live input fixtures."""
import struct
import subprocess
import tempfile
from pathlib import Path

from verify_ido_slots import GAME, check_compiler, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset, symbol_rows
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests import game_wide_packet_factory_oracle as oracle
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

SOURCE = "src/game/generated_17CAF0.c"
OBJ = "build/" + SOURCE + ".o"
NAME = "func_151539B4"


def guest():
    check_compiler({OBJ: [(NAME, oracle.SIZE, 13)]})
    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    symbols = {name: fields[1] for _, name, fields, _ in symbol_rows(elf)}
    words = bound_blob(*payload(GAME / OBJ, NAME), symbols)
    start = elf_slot_offset(elf, oracle.ENTRY, oracle.SIZE)
    assert struct.pack(">180I", *words) == elf[start:start+oracle.SIZE] == rom[oracle.ROM:oracle.ROM+oracle.SIZE]
    jal = 0x0C000000 | ((oracle.ENTRY >> 2) & 0x3FFFFFF)
    assert [i + 0x14FD2B50 for i in range(0x2D4B0, 0x230000, 4)
            if struct.unpack_from(">I", rom, i)[0] == jal] == [0x150B2AD0, 0x15156A14]
    seen, counts = set(), set()
    for mode in range(256):
        case = oracle.Case(mode % 8, mode, (mode // 8) % 4, (mode % 2) * 8)
        initial = oracle.fixture(case)
        memory, *expected = oracle.reference(initial, case, symbols)
        model = oracle.Machine(words, initial, case, oracle.ENTRY, symbols).run()
        assert oracle.public(model.memory, case) == oracle.public(memory, case)
        assert [model.calls, model.payloads, model.rng_i, model.rng_f,
                model.trig_i, model.submits] == expected, case
        seen.update(model.visits)
        counts.add(model.submits)
    assert counts == {0, 1, 2}
    assert sum((w & 0xFC00003F) == 13 for w in words) == 5
    assert seen == {oracle.ENTRY + 4*i for i, w in enumerate(words) if (w & 0xFC00003F) != 13}
    print("Two callers, 256 guest cases, 175 non-trap words passed")


HARNESS = """
static WidePacketInput input;
static int draws, samples, angles, packets, error, channel;
s32 func_150ADA20(void) {
    if (!draws++) {
        input.origin.z = 3;
        input.countBase = 2;
    }
    return 0;
}
f32 func_150ADA68(void) { return ++samples; }
f32 func_151423D8(u8 angle) {
    static const u8 expected[] = {13, 205, 4, 196};
    if (angle != expected[angles % 4]) error = 1;
    return ++angles;
}
void *func_15156190(void *ptr, u8 kind, s32 zero, u8 mode, s32 owner) {
    WidePacket *p = ptr;
    int n = packets++;
    int a = 4*n, f = 3*n;
    if (kind != 7+n || mode != channel || zero || owner ||
        draws != a+5 || samples != f+3 || angles != a+4 ||
        p->origin.x != 1 || p->origin.y != 2 || p->origin.z != 3 ||
        p->copiedBytes[8] != 55 || p->directionX != 10*(a+1)*(a+4) ||
        p->directionY != -10*(a+2) || p->directionZ != 10*(a+1)*(a+3) ||
        p->firstValue != f+1+20*n || p->secondValue != f+2 ||
        p->randomFloat != f+3) error = 1;
    input.origin.z = 9;
    input.copiedBytes[8] = 99;
    input.kind++;
    input.firstValueBase = 20;
    return 0;
}
static int run(void) {
    if (sizeof(input) != 72 || sizeof(WidePacket) != 60) return 1;
    for (channel = 0; channel < 256; ++channel) {
        draws = samples = angles = packets = 0;
        input.countBase = 0;
        input.origin.x = 1; input.origin.y = 2; input.origin.z = 0;
        input.firstAngleBase = 4; input.secondAngleBase = 13;
        input.firstValueBase = 0;
        input.firstValueRange = input.secondValueRange = input.floatRange = 1;
        input.kind = 7; input.copiedBytes[8] = 55;
        func_151539B4(&input, channel);
        if (error || packets != 2) return 1;
    }
    return 0;
}
"""


def native(tmp):
    text = (GAME / SOURCE).read_text()
    begin = text.index("typedef struct { f32 x, y, z; } WideOrigin;")
    end = text.index("\n}", text.index("void func_151539B4(")) + 2
    source = "#include <ultra64.h>\nf32 func_151423D8(u8);\n" + text[begin:end]
    path, exe = tmp/"test.c", tmp/"test"
    for opt in ("-O0", "-O2", "-O3"):
        for old, new in [("", ""), ("input->kind", "7"), ("* firstQuarter", "* (firstQuarter + 1)")]:
            assert old in source
            path.write_text(source.replace(old, new) + HARNESS + START)
            subprocess.run(native_command(opt) + ["-mstackrealign", path, "-o", exe], check=True)
            assert subprocess.run([exe], timeout=10).returncode == int(bool(old))
    print("256 native cases and two negative controls per profile passed")


if __name__ == "__main__":
    guest()
    with tempfile.TemporaryDirectory(dir="/tmp") as folder:
        native(Path(folder))
