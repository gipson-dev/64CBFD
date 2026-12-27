"""Verify the installed short packet emitter and its signed fractional position bytes."""
from verify_effect_packets import GAME, SOURCE, guest, native
from tools.tests import game_short_packet_factory_oracle as oracle


HARNESS = """
static ShortPacketInput input;
static int draws, samples, angles, packets, error, channel;
s32 func_150ADA20(void) {
    if (!draws++) {
        input.x = 0;
        input.color = 0;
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
u8 *func_15167D84(void *ptr, s32 kind, s32 offset, s8 marker, u8 mode, s32 owner) {
    ShortPacket *p = ptr;
    int n = packets++;
    int a = 4*n, speed = n+1+10*n;
    if (kind || offset || marker != -1 || mode != channel || owner != 1 ||
        draws != 8+7*n || samples != n+1 || angles != a+4 ||
        p->positionX != -13 || p->positionY != 20 || p->positionZ != 1 ||
        p->scaledX != -64 || p->scaledY != -128 || p->scaledZ != 127 ||
        p->owner != 42 || p->color0 != 255 || p->color1 != 255 || p->color2 != 255 ||
        p->alpha != 190 || p->fixed1F != -1 || p->fixed34 != 18 || p->zero0C ||
        p->zero30 || p->zero31 || p->zero32 || p->directionX != speed*(a+1)*(a+4) ||
        p->directionY != -speed*(a+2) || p->directionZ != speed*(a+1)*(a+3)) error = 1;
    input.speedBase = 10;
    return 0;
}
static int run(void) {
    if (sizeof(input) != 64 || sizeof(ShortPacket) != 56) return 1;
    for (channel = 0; channel < 256; ++channel) {
        draws = samples = angles = packets = 0;
        input.countBase = 0;
        input.x = -13.251f; input.y = 20.5f; input.z = 1.499f;
        input.firstAngleBase = 4; input.secondAngleBase = 13;
        input.speedBase = 0; input.speedRange = 1;
        input.owner = 42; input.color = 255; input.alpha = 190;
        input.fixed1F = -1; input.fixed34 = 18;
        func_15153298(&input, channel, 1);
        if (error || packets != 2) return 1;
    }
    return 0;
}
"""


if __name__ == "__main__":
    guest(oracle, 14, [0x150DBC30], 8,
          lambda i: oracle.Case(i % 8, i, i % 4, (i % 2) * 8, oracle.u32(oracle.OWNER + i * 0x10203)))
    text = (GAME / SOURCE).read_text()
    begin = text.rindex("typedef struct {", 0, text.index("} ShortPacketInput;"))
    end = text.index("\n}", text.index("void func_15153298(")) + 2
    source = "#include <ultra64.h>\nf32 func_151423D8(u8);\n" + text[begin:end]
    native(source, HARNESS, [("256.0f", "128.0f"), ("input->speedBase", "0")])
