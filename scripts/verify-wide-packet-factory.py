"""Verify the installed wide packet emitter."""
from verify_effect_packets import GAME, SOURCE, guest, native
from tools.tests import game_wide_packet_factory_oracle as oracle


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


if __name__ == "__main__":
    guest(oracle, 13, [0x150B2AD0, 0x15156A14], 5,
          lambda i: oracle.Case(i % 8, i, (i // 8) % 4, (i % 2) * 8))
    text = (GAME / SOURCE).read_text()
    begin = text.index("typedef struct { f32 x, y, z; } WideOrigin;")
    end = text.index("\n}", text.index("void func_151539B4(")) + 2
    source = "#include <ultra64.h>\nf32 func_151423D8(u8);\n" + text[begin:end]
    native(source, HARNESS, [("input->kind", "7"), ("* firstQuarter", "* (firstQuarter + 1)")])
