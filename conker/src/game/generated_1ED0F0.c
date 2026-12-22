#include <ultra64.h>
#include "structs.h"

void func_151D5334(u8 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6);
void func_151D5404(u8 *arg0, f32 arg1, f32 arg2, f32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7);

extern u8 D_800AA954[];
extern f32 D_800AA958[][3];

s32 func_150ADA20(void);
void func_150E83AC(u8 *position, s16 id, u8 slot, s32 context);

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151BFC40.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151BFDA0.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151BFE84.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C0098.s")

s32 func_151C02E4(s32 arg0, s32 arg1, s32 arg2, s32 *arg3) {
    u8 i = 0;

    if (arg2 > 0) {
        do {
            if (arg0 == arg3[i]) {
                return 0;
            }
            i++;
        } while (i < arg2);
    }
    if (arg0 == arg1) {
        return 0;
    }
    if (*(s32 *) arg0 == 0) {
        return 0;
    }
    if (*(u8 *) (arg0 + 4) == 0xFF) {
        return 0;
    }
    return 1;
}

f32 func_150ADA68(void);
void func_150E7FEC(f32, u8, s16 *, struct17 *, u32, s32, s32, s32, s32, s32, u8, s32);
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);

/* Retail ignores the incoming context and submits zero for this effect. */
void func_151C0360(s16 *origin, struct17 *direction, u8 slot, s32 context) {
    u32 variation;
    u32 shade;
    f32 sample = func_150ADA68();

    shade = (u32)func_150ADA20();
    variation = (u32)func_150ADA20();
    func_150E7FEC(sample * 75.0f + 75.0f, shade % 56 + 200, origin, direction,
                  variation % 205 + 299, 1, 1, 0, 0, 0, slot, 0);
}

/* Truncate the point between the two random draws. */
void func_151C0418(struct17 *point, u8 slot, s32 context) {
    Header header;
    Header2 position;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 11 + 20;
    header.unk4 = 0;
    position.unk0 = point->unk0;
    position.unk4 = point->unk4;
    position.unk8 = point->unk8;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 121 + 60,
                  255, 255, 255, 255, 0, 0, slot, context);
}

void *func_151541B8(u8 *position, f32 size, f32 scale, f32 intensity, f32 offset, u8 slot, s32 context);

/* Keep the size draw ahead of the unsigned intensity draw. */
void func_151C04F8(u8 *position, u8 slot, s32 context) {
    u32 draw;
    f32 sample = func_150ADA68();

    draw = (u32)func_150ADA20();

    func_151541B8(position, sample * 4.0f + 14.0f, 1.182089925f,
                  (f32)(draw % 56 + 200), 0.0f, slot, context);
}

/* Submit the five-count point effect with the supplied slot and context. */
void func_151C05A4(u8 *position, u8 slot, s32 context) {
    func_151D5334(position, 800.0f, 2000.0f, 0.0005f, 5, slot, context);
}

/* Use the paired 15/20 preset with the same distance parameters. */
void func_151C05F0(u8 *position, u8 slot, s32 context) {
    func_151D5404(position, 800.0f, 2000.0f, 0.0005f, 15, 20, slot, context);
}

/* Use the unsigned draw to select an ID in the inclusive range 120..181. */
void func_151C0644(u8 *position, u8 slot, s32 context) {
    func_150E83AC(position, (s16)((u32)func_150ADA20() % 62 + 120), slot, context);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C0698.s")

/* Track the source coordinates while the positional sound is active. */
s32 func_151C110C(struct15 *record, s32 *value, s32 *volume, s32 *pan,
                 s32 *cents, s32 *fx, u16 *soundId) {
    u8 *source = (u8 *)record->unk18;

    if (source != NULL && *volume != 0) {
        *(s16 *)((u8 *)record + 2) = (s32)*(f32 *)(source + 0x38);
        *(s16 *)((u8 *)record + 4) = (s32)*(f32 *)(source + 0x3C);
        *(s16 *)((u8 *)record + 6) = (s32)*(f32 *)(source + 0x40);
        return 0;
    }
    *soundId = 0;
    return 0;
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C1180.s")

typedef struct {
    u8 pad0[0x80];
    struct102 *first;
    struct102 *second;
    u8 *link;
    struct102 *last;
} EffectLinks151C1570;

void func_1516972C(struct102 *);
void func_1000FD38(s32, s32, s32);

/* A cleanup call can change the next link. Read each just before use. */
void func_151C1570(u8 *actor) {
    EffectLinks151C1570 *links = (EffectLinks151C1570 *)(actor + 0x170);
    s32 *field;

    if (links->first != NULL) {
        func_1516972C(links->first);
    }
    if (links->second != NULL) {
        func_1516972C(links->second);
    }
    if (links->link != NULL) {
        field = (s32 *)(links->link + 0x110);
        *field = 0;
    }
    if (links->last != NULL) {
        func_1516972C(links->last);
    }
    func_1000FD38((s32)func_151C110C, (s32)actor, 0);
}

s32 func_151C15FC(s32 arg0) {
    func_151C1570((u8 *)arg0);
    func_15132570(arg0);
}

s32 func_151C1628(s32 arg0) {
    func_151C1570((u8 *)arg0);
    func_1513259C(arg0);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C1654.s")

void func_15143134(f32 *point, f32 *output, u8 *matrix);

/* Transform the local point with the matrix selected for this actor ID. */
void func_151C1798(struct127 *actor, f32 *output) {
    s32 index;

    switch (actor->id) {
        case 0x77:
            index = 1;
            break;
        case 0x28:
            index = 2;
            break;
        default:
            index = 0;
            break;
    }
    func_15143134(D_800AA958[index], output, (u8 *)actor->unk1D4 + D_800AA954[index] * 64);
}

void func_151C1814(u8 *arg0, s32 *arg1, u8 arg2) {
    u8 *temp_v0 = arg0 + 0x170;

    if (arg2 == 0x2D) {
        s32 temp_v1 = arg1[0];
        s32 temp_a2 = *(s32 *) (temp_v0 + 0x6C);

        if (temp_v1 == temp_a2) {
            *(s32 *) (temp_v0 + 0x6C) = arg1[1];
        } else if ((u32) arg1[1] - (u32) temp_a2 == 0) {
            *(s32 *) (temp_v0 + 0x6C) = temp_v1;
        }
    }
}

/* Shorter preset with independent header and submission draws. */
void func_151C1860(struct17 *point, u8 slot, s32 context) {
    Header header;
    Header2 position;

    header.unk0 = 3;
    header.unk1 = -1;
    header.unk2 = (u32)func_150ADA20() % 5 + 5;
    header.unk4 = 0;
    position.unk0 = point->unk0;
    position.unk4 = point->unk4;
    position.unk8 = point->unk8;
    func_151602C0(&header, &position, (u32)func_150ADA20() % 11 + 5,
                  255, 255, 255, 255, 0, 0, slot, context);
}

void func_151C1940(s32 arg0, s32 arg1, s32 *arg2) {
    func_151C02E4(arg0, arg1, arg2[0], &arg2[1]);
}

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C196C.s")

#pragma GLOBAL_ASM("asm/nonmatchings/generated_1ED0F0/func_151C1D5C.s")

typedef struct {
    u8 kind;
    u8 pad1;
    s16 duration;
    u8 count;
    u8 playerMask;
    s8 index;
    u8 pad7;
} CameraPacket151C1FB8;

u8 *func_151D8868(u8 *owner, s32 payloadBytes, u8 slot, s32 context);

/* Address the event to the player associated with the actor's camera. */
void func_151C1FB8(struct127 *actor) {
    CameraPacket151C1FB8 packet;

    if (actor->camera != NULL) {
        packet.kind = 1;
        packet.duration = (u32)func_150ADA20() % 8 + 13;
#if defined(__sgi) && !defined(__GNUC__)
        packet.playerMask = 1U << actor->camera->unk23D;
#else
        /* MIPS sllv masks the shift count. The receiver copies all eight bytes. */
        packet.playerMask = 1U << (actor->camera->unk23D & 31);
        packet.pad1 = packet.pad7 = 0;
#endif
        packet.count = (u32)func_150ADA20() % 3 + 6;
        packet.index = -1;
        func_151D8868((u8 *)&packet, 0, 255, 1);
    }
}
