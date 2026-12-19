#include <ultra64.h>
typedef struct {
    f32 x, y, z;
} SpawnPoint;
extern SpawnPoint D_80096450[];
extern u8 D_80096498[];
void func_150E8854(void);
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
s32 func_150ADA20(void);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);
s32 func_1513B5E0(void *, u8, s32, u8, s32);
u8 *func_151602C0(void *, void *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
void *memcpy(void *, const void *, unsigned int);
/* Keep the clock read before the PRNG draw on native hosts. */
#if defined(__GNUC__)
static f32 nextSample(void) {
    u32 ticks = osGetCount();
    return (u16)(ticks * (u32)func_150ADA20()) * (1.0f / 65535.0f);
}
#define SAMPLE() nextSample()
#else
#define SAMPLE() ((u16)(osGetCount() * (u32)func_150ADA20()) * (1.0f / 65535.0f))
#endif

/* Spawn six effects. Flagged positions also receive a companion and an owner link. */
void func_15010A60(void) {

    struct {
        f32 size[4], zero[3], scale[3];
        SpawnPoint pos;
        f32 motion[7];
        s32 flags;
        s16 life, kind;
        u8 mode, pad[3];
        void *leaf;
        u8 color[8], type, pad1, variant, pad2;
        s32 user;
        u8 tag, pad3;
        s16 state, blend;
        s32 reserved;
    } actor;
    s32 i;

    struct {
        u8 mode, kind, variant, pad;
        s16 life;
        u8 pad6[42];
        s32 group, id;
        u8 flags, pad39[3];
    } effect;
    struct {
        f32 values[6];
        SpawnPoint source;
        f32 zeros[2];
    } extra;
    f32 data[6];
    u8 *primary, *secondary;
    struct {
        u8 mode, kind;
        s16 life;
        u8 flags, pad[3];
    } header;
    s32 coords[3];
    void *owner;
    SpawnPoint position;

    func_150E8854();
    effect.mode = 0;
    effect.kind = 3;
    effect.variant = 6;
    effect.life = 300;
    effect.group = 9;
    effect.id = 431;
    effect.flags = 0;
    actor.flags = 3328;
    actor.life = 300;
    actor.kind = 86;
    actor.mode = 0;
    actor.color[0] = 255;
    actor.color[1] = 16;
    actor.color[2] = 0;
    actor.color[3] = 0;
    actor.color[4] = 0;
    actor.color[5] = 0;
    actor.color[6] = 0;
    actor.color[7] = 0;
    actor.type = 2;
    actor.variant = 2;
    actor.user = 0;
    actor.tag = 0;
    actor.state = 1;
    actor.blend = 255;
    actor.zero[0] = 0.0f;
    actor.zero[1] = 0.0f;
    actor.zero[2] = 0.0f;
    actor.motion[0] = 0.0f;
    actor.motion[1] = 0.0f;
    actor.motion[2] = 0.0f;
    actor.motion[3] = 0.0f;
    actor.motion[4] = 0.0f;
    actor.motion[5] = 0.0f;
    actor.motion[6] = 0.0f;
    extra.zeros[0] = 0.0f;
    extra.zeros[1] = 0.0f;
    actor.size[0] = 1.0f;
    actor.size[1] = 1.0f;
    actor.size[3] = 1.0f;
    actor.size[2] = 1.0f;
    actor.scale[0] = 1.0f;
    actor.scale[1] = 1.0f;
    actor.scale[2] = 1.0f;
    for (i = 0; i < 6; i++) {
        position = D_80096450[i];
        actor.pos = position;
        extra.source = position;
        func_1510F800(0);
        actor.leaf = func_1510FD20(actor.pos.x, actor.pos.z);
        /* The companion uses the same draws and carries the source position. */
        data[0] = extra.values[0] = (SAMPLE() * 2.0f) * 3.1415927f;
        data[1] = extra.values[1] = (SAMPLE() * 2.0f) * 3.1415927f;
        data[4] = extra.values[4] = SAMPLE() * 3.8000002f + 2.0f;
        data[5] = extra.values[5] = SAMPLE() * 3.8000002f + 2.0f;
        data[2] = extra.values[2] = SAMPLE() * 0.110000007f + 0.05f;
        data[3] = extra.values[3] = SAMPLE() * 0.110000007f + 0.05f;
        primary = func_15132A4C(&actor, 3, 255, 24, 255, 1);
        if (primary)
            memcpy(primary + 0x170, data, 24);
        if (D_80096498[i]) {
            secondary = (u8 *)func_1513B5E0(&effect, 0, 44, 255, 1);
            if (secondary)
                memcpy(&secondary[*(s32 *)(secondary + 0x50) + 248], &extra, 44);
            coords[0] = D_80096450[i].x;
            coords[1] = D_80096450[i].y;
            coords[2] = D_80096450[i].z;
            /* The link is created even if the primary allocation failed. */
            owner = primary;
            header.mode = 2;
            header.kind = 22;
            header.life = 300;
            header.flags = 0;
            secondary = func_151602C0(&header, coords, 12, 255, 255, 255, 255, 0, 4, 255, 1);
            if (secondary)
                memcpy(secondary + 0x18, &owner, 4);
        }
    }
}

#undef SAMPLE
