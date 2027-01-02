
/* SDK32 fixture appended to the actual emitter translation unit. */
f32 D_800BE9A4, D_800A1368 = .25f, D_800A136C = .5f, D_800A1370 = 2;
static struct {
    u8 header[0x28];
    PointParticleEmitter113D60 payload;
} record;
static struct {
    u8 header[0xA8];
    PointParticleExtra113D60 extra;
} output;
static int success, spawned, copied, bad, integers, samples;
#define CHECK(c) do { if (!(c)) bad = 42; } while (0)

s32 func_150ADA20(void) { integers++; return 1; }
f32 func_150ADA68(void) { samples++; return .5f; }

void *memcpy(void *dest, const void *src, size_t size) {
    CHECK(dest == &output.extra && size == 12);
    for (u32 i = 0; i < size; i++) ((u8 *)dest)[i] = ((const u8 *)src)[i];
    copied++;
    return dest;
}

void *func_15130280(void *packet, u8 kind, void *owner, s32 bytes, u8 slot, s32 context) {
    PointParticleDefinition113D60 *p = packet;
    CHECK(kind == 1 && owner == NULL && bytes == 12 && slot == 7 && context == 12);
    CHECK(p->position.x == 3 && p->position.y == -5 && p->position.z == 7);
    CHECK(!p->velocity.x && !p->velocity.y && !p->velocity.z);
    CHECK(!p->acceleration.x && !p->acceleration.y && !p->acceleration.z);
    CHECK(p->extentX == 115.5f && p->extentY == 115.5f && p->lifetime == 142);
    CHECK(p->parameter == 88.0f * .001f && p->flags58 == 0x80DEC7);
    spawned++;
    return success ? &output : NULL;
}

__attribute__((force_align_arg_pointer)) void _start(void) {
    record.header[12] = 7;
    record.header[1] = 12;
    record.payload.position = (ParticlePoint113D60){3, -5, 7};
    for (int i = 0; i < 128; i++) {
        success = i & 1;
        D_800BE9A4 = (i >> 1) & 3;
        record.payload.accumulator = (i >> 3) * .25f;
        f32 value = record.payload.accumulator + .5f * D_800BE9A4;
        int expected = 0;
        while (value > 1) { expected++; value--; }
        spawned = copied = integers = samples = 0;
        func_150E8470((struct260 *)&record);
        CHECK(record.payload.accumulator == value && spawned == expected && copied == expected * success);
        CHECK(integers == expected * 6 && samples == expected * 4 + 1);
        if (copied) {
            CHECK(output.extra.width == 5 && output.extra.height == 5);
            CHECK(output.extra.offsetX == 6.5f && output.extra.offsetY == 6.5f);
        }
    }
    __asm__ volatile("int $0x80" : : "a"(1), "b"(bad) : "memory");
    __builtin_unreachable();
}
