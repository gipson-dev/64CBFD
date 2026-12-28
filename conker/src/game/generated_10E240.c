#include <ultra64.h>
#include "structs.h"

extern s32 D_800BE9F0;
s32 func_1509BE40(s32 count, ...);
s32 func_1509BFB0(s32 count, ...);
s32 func_15123934(struct108 *, s32, s32, s32, s32);
s32 func_151239CC(struct108 *, s32);
void func_15124B18(struct108 *);

/* Update state 8 and apply the level-specific script flags for callback slot 12. */
void func_150E0D90(struct108 *actor) {
    if (actor->unk23E == 9) {
        if (D_800BE9F0 == 30) {
            func_1509BFB0(0, 0x4044, 1);
        }
        if (actor->unk2C != 0x100 && !actor->unk6C8) {
            if (func_15123934(actor, 8, 0, 0, 0)) {
                actor->unk84 |= 0x300000;
                actor->unk84 &= ~4;
                actor->unk1B4 = 1;
                actor->unk1E0 = 3;
                func_15124B18(actor);
            }
            actor->unk348 = 125.0f;
            actor->unk34C = 125.0f;
            actor->unk374 = 220.0f;
            actor->unk190 = 30.0f;
        } else {
            actor->unk190 = 0.0f;
        }
    } else {
        if (actor->unk2C == 8 && !actor->unk6C8 && func_151239CC(actor, 0)) {
            actor->unk34C = 110.0f;
            actor->unk348 = 110.0f;
            actor->unk374 = 300.0f;
        }
        if (D_800BE9F0 == 30) {
            func_1509BFB0(0, 0x4044, 0);
        }
    }

    if (D_800BE9F0 == 47) {
        actor->unk84 &= 0x7FFFFFFF;
    } else if (D_800BE9F0 == 30) {
        if (func_1509BE40(1, 0x4042, 6, 0x9000)) {
            actor->unk84 &= 0x7FFFFFFF;
        } else {
            actor->unk84 |= 0x80000000;
        }
        if (func_1509BE40(1, 0x4044, 6, 0x2000)) {
            actor->unk84 |= 0x20001010;
            actor->unk84 &= ~8;
        } else {
            actor->unk84 &= ~0x20001010;
            actor->unk84 |= 8;
        }
    }

    if (D_800BE9F0 == 27) {
        if (func_1509BE40(1, 0x406E, 6, 0x9000)) {
            actor->unk84 |= 0x200;
        } else {
            actor->unk84 &= ~0x200;
        }
        if (func_1509BE40(1, 0x406F, 6, 0x9000)) {
            actor->unk84 |= 0x80000000;
        } else {
            actor->unk84 &= 0x7FFFFFFF;
        }
    }
}

typedef struct {u8 pad0[0x10];s16 x;u8 pad12[2];s16 y;} PresetHeader;
typedef struct {u8 index;u8 retained[3];PresetHeader *resource;s32 handle;f32 zero;} PresetPayload;
extern u8 D_800A0FE0[2];
PresetHeader *func_151149AC(u32);
void func_1510F800(s32);
u8 *func_1510FD20(s32, s32);
void *func_15149130(s16,s8,s8,s8,u8,u8,s32,u8,s32);
void *memcpy(void *,const void *,u32);
/* Build the selected preset's sixteen-byte effect payload. */
void *func_150E1060(u8 index, u8 variant, s32 flags) {
    void *created;
    PresetPayload packet;
    if (index < 0) {
        return NULL;
    }
    if (index >= 2) {
        return NULL;
    }
    packet.index = index;
    packet.resource = func_151149AC(D_800A0FE0[index]);
    if (packet.resource == NULL) {
        return NULL;
    }
    func_1510F800(0);
    packet.handle = (s32)func_1510FD20(packet.resource->x, packet.resource->y);
    packet.zero = 0.0f;
    created = func_15149130(300,-1,31,-1,0,31,16,variant,flags);
    if (created != NULL) {
        memcpy((u8 *)created + 0x28, &packet, 16);
    }
    return created;
}

typedef struct {
    u32 flags, field04;
    s16 mode, lifetime;
    s32 field0C, field10;
    u8 color[9], style;
    s16 field1E, field20, field22;
    f32 scale, width, height;
    struct17 position, velocity, acceleration;
    f32 field54;
    u32 renderFlags, field5C;
    s8 callbacks[6];
    u8 reserved66[10];
} PresetParticle;
extern s32 D_80082FA0;
extern f32 D_800BE9A4;
extern struct17 D_800A0FE4[], D_800A0FFC[];
f32 func_150ADA68(void);
s32 func_150ADA20(void);
void func_15145CD0(u8 *, struct17 **, struct17 **, s32);
void *func_15130374(void *, u8, s32, u8, s32);

/* Hidden presets still consume the accumulated emissions. */
void func_150E114C(u8 *record) {
    PresetPayload *state;
    s32 view;
    s16 visible;

    state = (PresetPayload *)(record + 0x28);
    /* The factory initializes the emission accumulator to zero. */
    state->zero += (204.0f + func_150ADA68() * 159.0f) * 0.001f * D_800BE9A4;
    if (state->zero > 1.0f) {
        for (view = 0, visible = 0; view <= D_80082FA0; view++) {
            visible |= 1U << view;
        }
        if (!(*(s16 *)(state->handle + 2) & visible)) {
            do {
                state->zero -= 1.0f;
            } while (state->zero > 1.0f);
        } else {
            PresetParticle p;
            f32 payload;
            struct17 delta;
            struct17 *inputs[2];
            struct17 *outputs[2];

            p.style = 41;
            p.mode = 0x4403;
            p.flags = 0x200005;
            p.field1E = 33;
            p.field20 = 7;
            p.renderFlags = 0x1CE05;
            p.callbacks[0] = 6;
            p.callbacks[1] = 8;
            p.callbacks[2] = 16;
            p.callbacks[3] = -1;
            p.field04 = 0;
            p.field0C = 0;
            p.field10 = 0;
            p.field54 = 0.0f;
            p.callbacks[4] = -1;
            p.callbacks[5] = 0;
            p.field22 = 39;
            p.color[0] = 221;
            p.color[1] = 211;
            p.color[2] = 205;
            p.color[3] = 255;
            p.color[4] = 87;
            p.color[5] = 85;
            p.color[6] = 90;
            p.color[8] = 255;
            payload = 0.962338984f;
            p.scale = 1.011461973f;
            /* Transform both endpoints once and reuse their displacement. */
            inputs[0] = &D_800A0FE4[state->index];
            inputs[1] = &D_800A0FFC[state->index];
            outputs[0] = &p.position;
            outputs[1] = &delta;
            func_15145CD0((u8 *)state->resource, inputs, outputs, 2);
            delta.unk0 -= p.position.unk0;
            delta.unk4 -= p.position.unk4;
            delta.unk8 -= p.position.unk8;

            {
                f32 scale;
                u8 *created;
                s32 flag;

                do {
                    p.renderFlags &= ~0xC0;
                    flag = (func_150ADA20() & 1) ? 0x80 : 0;
                    p.renderFlags |= ((func_150ADA20() & 1) ? 0x40 : 0) | flag;
                    p.velocity.unk0 = 0.0f;
                    p.velocity.unk4 = 0.0f;
                    p.velocity.unk8 = 0.0f;
                    p.color[7] = 255;
                    p.lifetime = func_150ADA20() % 17U + 50;
                    p.width = p.height = func_150ADA68() * 165.0f + 357.0f;
                    scale = (func_150ADA68() * 195.0f + 356.0f) * 0.001f;
                    p.acceleration.unk0 = delta.unk0 * scale;
                    p.acceleration.unk4 = delta.unk4 * scale;
                    p.acceleration.unk8 = delta.unk8 * scale;
                    created = func_15130374(&p, 1, 4, record[12], record[1]);
                    if (created != NULL) memcpy(created + 0xA8, &payload, sizeof(payload));
                    state->zero -= 1.0f;
                } while (state->zero > 1.0f);
            }
        }
    }
}
