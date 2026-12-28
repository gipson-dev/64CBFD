"""Check radial sprite emission against the US body and both burst argument shapes."""
import csv
import math
import random
import runpy
import shlex
import struct
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace

from verify_ido_slots import GAME, payload
from tools.experiments.game_actor_state_tick_integration import elf_slot_offset
from tools.experiments.game_path_heading_turn_roles import bound_blob
from tools.tests.game_animation_timeline_oracle import bits, floating
from tools.tests.game_owner_float_payload_oracle import FactoryOracle, data
from tools.tests.game_view_render_pass_oracle import STACK
from tools.tests.test_game_point_transform_match import put
from tools.tests.test_game_projected_packet_draw import native_command
from tools.tests.test_game_row_destination_fill import START

ENTRY = 0x151B9690
NAME = "func_151B9690"
OWNER = "build/src/game/generated_1E6B40.c.o"
RNG, SIN, COS, FACTORY = 0x150ADA20, 0x15047D60, 0x15047C00, 0x15167D84
DEFINED = sorted(set(range(56)) - {28, 29, 30, 48, 49, 50, 51, 54, 55})


class Emitter(FactoryOracle):
    def __init__(self, words, inputs, constants, seed, replacement=None):
        memory = {STACK+i: (17*i + seed*13 + 165) & 255 for i in range(-512, 256)}
        memory.update(constants)
        self.draw = 0
        case = SimpleNamespace(phase=8*(seed % 2), replacement=replacement)
        super().__init__(words, memory, case, entry=ENTRY,
                         arguments=tuple(x & 0xffffffff for x in inputs))
        self.saved = self.r[16:24], self.f[20:], self.r[29]

    def execute(self, word):
        if word >> 26 == 17 and (word >> 21 & 31) == 16 and word & 63 == 13:
            self.f[word >> 6 & 31] = math.trunc(floating(self.f[word >> 11 & 31])) & 0xffffffff
            return
        super().execute(word)

    def record_call(self, target):
        args = (self.f[12],) if target in (SIN, COS) else tuple(self.arguments({RNG: 0, FACTORY: 6}[target]))
        self.calls.append((target, args))
        if target == FACTORY:
            packet = data(self.memory, args[0], 56)
            self.packet = bytes(packet[i] for i in DEFINED)

    def hook(self, target):
        value = 0
        if target == RNG:
            if self.draw == 1 and self.case.replacement is not None:
                put(self.memory, self.target_home + 42, self.case.replacement, 2)
            value = (180, 5, 5, 171)[self.draw]
            self.draw += 1
        for i in range(4):
            self.put(self.r[29]+4*i, 0xb5000000+i, 4)
        for i in (1, 2, 3, *range(4, 16), 24, 25):
            self.r[i] = 0xa5000000+i
        self.f[:20] = [0xa5000000+i for i in range(20)]
        self.hi, self.lo = 0xa5000010, 0xa5000011
        self.r[2] = value
        if target in (SIN, COS):
            self.f[0] = bits(.5 if target == SIN else .25)

    def observe(self):
        self.run()
        assert self.saved == (self.r[16:24], self.f[20:], self.r[29])
        assert [t for t, _ in self.calls] == [RNG, SIN, COS, RNG, RNG, RNG, FACTORY]
        return self.calls, self.packet


def native(tmp, source, vectors, textures):
    body = source[:source.index("\n}", source.index("void " + NAME)) + 2]
    text = body + "\nu8 *D_8008CA4C[]={" + ",".join("(u8*)%dU" % t for t in textures) + "};\n"
    text += "static const struct {int args[17]; u8 packet[47];} cases[] = {\n"
    for args, packet in vectors:
        text += "{{" + ",".join(map(str, args)) + "},{" + ",".join(map(str, packet)) + "}},\n"
    text += r"""
};
static int i, draw, error;
s32 func_150ADA20(void) {
    static const s32 values[] = {180,5,5,171};
    return values[draw++];
}
f32 sinf(f32 a) { if(draw != 1) error=1; return .5f; }
f32 cosf(f32 a) { if(draw != 1) error=1; return .25f; }
u8 *func_15167D84(void *packet, s32 a, s32 b, s8 mode, u8 view, s32 owner) {
    u8 *p = packet;
    int j, n=0;
    if(draw++ != 4 || a || b || mode != -1 || view != cases[i].args[15] ||
       owner != cases[i].args[16] || sizeof(RadialSpritePacket1E6B40)!=56) error=1;
    for(j=0; j<56; j++) {
        if((j>=28 && j<=30) || (j>=48 && j<=51) || j>=54) continue;
        int offset = j<12 ? (j^3) : (j<28 || (j>=32 && j<42) || j>=52) ? (j^1) : j;
        if(p[offset] != cases[i].packet[n++]) error=1;
    }
    return NULL;
}
static int run(void) {
    for(i=0; i<(int)(sizeof(cases)/sizeof(cases[0])); i++) {
        const int *p=cases[i].args;
        draw=0;
        func_151B9690(p[0],p[1],p[2],p[3],p[4],p[5],0.f,p[7],p[8],p[9],
                      p[10],p[11],p[12],p[13],p[14],p[15],p[16]);
        if(error || draw!=5) return 71;
    }
    return 0;
}
""" + START
    path, exe = tmp / "sprite.c", tmp / "sprite"
    for opt in ("-O0", "-O2", "-O3"):
        variants = [text]
        if opt == "-O2":
            variants += [text.replace(a, b) for a, b in [
                ("red = 104", "red = 105"), ("y++;", "y--;"),
                ("initialY &", "y &"), ("speed * sine", "speed * cosine")]]
        for i, variant in enumerate(variants):
            path.write_text(variant)
            subprocess.run(native_command(opt) + ["-mstackrealign", "-Wno-unused-but-set-variable",
                           str(path), "-o", str(exe)], cwd=GAME.parent, check=True)
            assert subprocess.run([str(exe)]).returncode == (71 if i else 0)
        print(opt, len(vectors), "cases", len(variants)-1, "negative controls", flush=True)


def verify(tmp):
    plan = subprocess.check_output(["make", "-Bn", OWNER], cwd=GAME, text=True)
    args, = [shlex.split(line) for line in plan.splitlines()
             if "/cc -c " in line and " -o " + OWNER + ".compact " in line]
    obj = tmp / (Path(OWNER).name + ".compact")
    subprocess.run(args[:-2] + [obj, args[-1]], cwd=GAME, check=True)
    pools = runpy.run_path(str(Path(__file__).with_name("verify-game-math-pools.py")))
    pools["check_bindings"](str(obj), [])
    code, refs = payload(obj, NAME)
    refs = {i: [(kind, "D_800AA580" if label == ".rodata" else label)
                for kind, label in rows] for i, rows in refs.items()}
    fitted, bindings = payload(GAME / OWNER, NAME)
    assert len(code) == len(fitted) == 724 and refs == bindings and len(refs) == 11
    with (GAME / "retail_word_patches.us.csv").open(newline="") as stream:
        rows = [r for r in csv.DictReader(stream) if r["function"] == NAME]
    assert [int(r["offset"], 0) for r in rows] == [0xAC, 0xE8]
    patched = bytearray(code)
    for offset, opcode in [(0xAC, 0xE7A20000), (0xE8, 0xC7A20000)]:
        assert struct.unpack_from(">I", code, offset)[0] == opcode + 0x38
        struct.pack_into(">I", patched, offset, opcode + 0x24)
    assert patched == fitted

    elf = (GAME / "build/conker.us.elf").read_bytes()
    rom = (GAME / "conker.us.bin").read_bytes()
    constants = {}
    for address, offset, size in [(ENTRY, 0x1E6B40, 724), (0x800AA580, 0x24F040, 4),
                                  (0x8008CA4C, 0x23150C, 280)]:
        pos = elf_slot_offset(elf, address, size)
        assert elf[pos:pos+size] == rom[offset:offset+size]
        if address != ENTRY:
            constants.update({address+i: b for i, b in enumerate(rom[offset:offset+size])})
    assert rom[0x24F040:0x24F044].hex() == "3c8efa35"
    symbols = dict(sinf=SIN, cosf=COS, func_150ADA20=RNG, func_15167D84=FACTORY,
                   D_800AA580=0x800AA580, D_8008CA4C=0x8008CA4C)
    truth = list(struct.unpack_from(">181I", rom, 0x1E6B40))
    assert truth == bound_blob(fitted, bindings, symbols)
    raw = bound_blob(code, refs, symbols)
    caller, links = payload(GAME / OWNER, "func_151B9CB0")
    assert sum(("R_MIPS_26", NAME) in row for row in links.values()) == 2
    start = elf_slot_offset(elf, 0x151B9CB0, len(caller))
    assert elf[start:start+len(caller)] == rom[0x1E7160:0x1E7160+len(caller)]

    rng = random.Random(717)
    vectors = []
    for i in range(1024):
        inputs = [i % 70, i % 5, *(rng.randint(-30000, 30000) for _ in range(3)), -80,
                  0, 360, rng.randint(-32768, 32767), rng.choice([1, 2, 3, 7, 39, 32767]),
                  rng.randint(-1000, 1000), rng.randint(0, 400), 15,
                  rng.randint(-32768, 32767), 32, rng.randrange(256), 0x12345678]
        if i % 4 >= 2:
            inputs[8] = int(inputs[8]*3/2)
            inputs[9] *= 2
        if i < 8:
            inputs[11] = 0
        expected = Emitter(truth, inputs, constants, i).observe()
        assert Emitter(raw, inputs, constants, i).observe() == expected
        if i < 8:
            replacement = (1000, -1000, 32767, -32768)[i // 2]
            for words in (truth, raw):
                assert Emitter(words, inputs, constants, i, replacement).observe() == expected
        vectors.append((inputs, expected[1]))
    print("guest", len(vectors), "speed mutations", 8, flush=True)
    native(tmp, (GAME / args[-1]).read_text(), vectors, struct.unpack_from(">70I", rom, 0x23150C))


if __name__ == "__main__":
    if not __debug__:
        raise RuntimeError("Checks require assertions")
    with tempfile.TemporaryDirectory(dir="/tmp") as directory:
        verify(Path(directory))
