#include <ultra64.h>

#include "functions.h"
/* Original setup storage: four player slots and two direct pointer slots. */
extern struct108 *D_800DBFF0;
extern u8 D_800DBFF4[4];
extern void *D_800BE2B0[4];
extern void *D_800DC020;
extern void *D_800DC2B0;
extern void *D_800DC2A0[2];
extern void *D_800DC010;
extern s32 D_80082FA0, D_800BE620, D_800894B0;
extern s16 D_80089550;

void *func_1502B5C8(s32 *byteSize, u32 depth, ...);
s32 allocate_memory(s32 size, s32 region, s32 policy, s32 flag);
void func_1512ABF8(void);
void func_1512D238(void);

extern struct127 D_800CC2D0[26];
extern struct104 *D_800B0DF0;
extern s32 D_800BE624, D_80089520, D_80089524[], D_80089534[];
extern u8 D_800C3671;
extern f32 D_800959E0, D_800959E4, D_800959E8, D_800959EC;
void func_1512D66C(u8 *record);
void func_1512D6F0(u8 *record);
void func_15125924(struct108 *record);
void func_151298C0(struct108 *record, s32 resourceKey);
s32 func_15085430(struct127 *object, s32 setupMode, s32 flag);

/* Retail setup uses float fields and two complete three-word vector copies.
 * Keep this narrow view local while shared struct108 types remain provisional. */
typedef struct { f32 x, y, z; } PlayerSetupVector;
/* The linked secondary record exposes its retail float at offset 0x18C.
 * struct127's provisional unk31C pointer still names struct126 in shared headers. */
typedef struct {
    u8 pad0[0x18C];
    f32 unk18C;
} PlayerSetupActorView;
typedef struct {
    u8 pad000[0x2C];
    /* 0x02C */ s32 unk2C;
    u8 pad030[0x54];
    /* 0x084 */ s32 unk84;
    u8 pad088[0x54];
    /* 0x0DC */ s32 unkDC;
    u8 pad0E0[0x54];
    /* 0x134 */ s32 unk134;
    u8 pad138[0x7C];
    /* 0x1B4 */ s16 unk1B4;
    /* 0x1B6 */ u16 unk1B6[21];
    /* 0x1E0 */ s16 unk1E0;
    u8 pad1E2[0x56];
    /* 0x238 */ s32 unk238;
    /* 0x23C */ u8 unk23C;
    /* 0x23D */ u8 unk23D;
    u8 pad23E[0x2];
    /* 0x240 */ s32 unk240;
    u8 pad244[0x8];
    /* 0x24C */ f32 unk24C;
    /* 0x250 */ f32 unk250;
    u8 pad254[0x18];
    /* 0x26C */ f32 unk26C;
    u8 pad270[0x2];
    /* 0x272 */ s16 unk272;
    u8 pad274[0x30];
    /* 0x2A4 */ f32 unk2A4;
    /* 0x2A8 */ f32 unk2A8;
    /* 0x2AC */ f32 unk2AC;
    /* 0x2B0 */ f32 unk2B0;
    /* 0x2B4 */ f32 unk2B4;
    /* 0x2B8 */ f32 unk2B8;
    /* 0x2BC */ PlayerSetupVector unk2BC;
    u8 pad2C8[0x18];
    /* 0x2E0 */ PlayerSetupVector unk2E0;
    /* 0x2EC */ PlayerSetupVector unk2EC;
    /* 0x2F8 */ PlayerSetupVector unk2F8;
    u8 pad304[0x60];
    /* 0x364 */ f32 unk364;
    /* 0x368 */ s16 unk368;
    u8 pad36A[0x1A];
    /* 0x384 */ f32 unk384;
    u8 pad388[0x18];
    /* 0x3A0 */ f32 unk3A0;
    u8 pad3A4[0x4];
    /* 0x3A8 */ f32 unk3A8;
    u8 pad3AC[0x20];
    /* 0x3CC */ s16 unk3CC;
    u8 pad3CE[0x2];
    /* 0x3D0 */ struct127 * unk3D0;
    /* 0x3D4 */ PlayerSetupActorView * unk3D4;
    u8 pad3D8[0x8];
    /* 0x3E0 */ f32 unk3E0;
    u8 pad3E4[0x4];
    /* 0x3E8 */ u8 unk3E8;
    u8 pad3E9[0xB];
    /* 0x3F4 */ f32 unk3F4;
    /* 0x3F8 */ f32 unk3F8;
    u8 pad3FC[0x1D0];
    /* 0x5CC */ f32 unk5CC;
    u8 pad5D0[0x4];
    /* 0x5D4 */ f32 unk5D4;
    /* 0x5D8 */ f32 unk5D8;
    u8 pad5DC[0x14];
    /* 0x5F0 */ s32 unk5F0;
    u8 pad5F4[0x6];
    /* 0x5FA */ s16 unk5FA;
    /* 0x5FC */ u16 unk5FC;
    /* 0x5FE */ s16 unk5FE;
    u8 pad600[0x74];
    /* 0x674 */ f32 unk674;
    u8 pad678[0x4];
    /* 0x67C */ f32 unk67C;
    u8 pad680[0x13C];
    /* 0x7BC */ f32 unk7BC;
    u8 pad7C0[0xC];
    /* 0x7CC */ s32 unk7CC;
    u8 pad7D0[0x18];
    /* 0x7E8 */ f32 unk7E8;
    u8 pad7EC[0x80];
    /* 0x86C */ f32 unk86C;
    u8 pad870[0x4C];
    /* 0x8BC */ s32 unk8BC;
    u8 pad8C0[0xE0];
} PlayerSetupView;

/* Remaining unmatched neighbors. */
void func_150054C4(struct108 *record, u32 index, s16 resourceKey, s32 setupMode);
s32 func_15005818();

/* Load the player resource and initialize each allocated player record.
 * Allocation counts are captured once; the loop bound and final size stay live.
 * setupMode retains its incoming argument home across initialization calls.
 */
void func_15005290(s32 resourceKey, volatile s32 setupMode) {
    /* The four-byte size output occupies its original eight-byte-aligned home. */
    union {
        s32 bytes;
        u64 alignment;
    } resourceSize;
    u32 count;
    u32 index;
    u32 byteOffset;
    struct108 *record;

    D_800DC020 = func_1502B5C8(&resourceSize.bytes, 3, (s32)12, resourceKey, (s32)8);
    D_80089550 = (s16)((u32)resourceSize.bytes / 24U);
    count = (u32)D_80082FA0 + 1U;
    D_800DBFF0 = (struct108 *)allocate_memory((s32)(count * 0x9A0U), 1, 1, 0);
    D_800DC2B0 = (void *)allocate_memory((s32)(count * 0xB0U), 1, 0, 0);
    D_800DC2A0[0] = (void *)allocate_memory((s32)(count << 6), 1, 1, 0);
    D_800DC2A0[1] = (void *)allocate_memory((s32)(count << 6), 1, 1, 0);

    index = 0;
    byteOffset = 0;
    do {
        record = (struct108 *)((u8 *)D_800DBFF0 + byteOffset);
        D_800BE2B0[index] = (void *)allocate_memory(
            (s32)((u32)D_800BE620 << 1), 1, 2, 0);
        func_150054C4(record, index, (s16)resourceKey, setupMode);
        D_800DBFF4[index] = 0;
        ++index;
        byteOffset += 0x9A0U;
    } while ((u32)D_80082FA0 >= index);

    func_1512ABF8();
    func_1512D238();
    D_800894B0 = 0;
    D_800DC010 = (void *)allocate_memory(
        (s32)((u32)D_80082FA0 * 0x9A0U + 0x9A0U), 1, 2, 0);
}
/* Clear one player record and initialize its state, camera and resource links. */
void func_150054C4(struct108 *base, u32 index, s16 resourceKey, s32 setupMode) {
    PlayerSetupView *record = (PlayerSetupView *)base;
    f32 value;
    u8 slot;
    struct127 *object;
    u16 state;

    bzero(base, 0x9A0);
    record->unk23C = 1;
    record->unk23D = index;
    for (state = 0; state < 21; ++state) {
        func_151239CC(base, state);
        record->unk1B6[state] = 999;
    }
    record->unk5D4 = ((f32)D_800BE624 * 60.0f) / 216.0f;
    slot = record->unk23D;
    object = &D_800CC2D0[slot];
    record->unk2C = 1;
    record->unkDC = 0;
    record->unk3D0 = object;
    record->unk24C = 1.0f;
    record->unk250 = 1.0f;
    record->unk3CC = slot;
    record->unk5D8 = ((f32)D_800BE624 * 40.0f) / 216.0f;
    object->camera = base;
    record->unk134 = 1;
    record->unk84 = 14;
    record->unk240 = 0;
    record->unk1E0 = 13;
    record->unk1B4 = 3;
    record->unk5CC = 1.0f;
    record->unk3A8 = 0.0f;
    func_15124B18(base);
    record->unk272 = -1;
    record->unk5FA = 1;
    record->unk3E8 = 1;
    record->unk67C = (f32)(u32)D_800B0DF0->unk2;
    record->unk2B0 = record->unk2A4;
    record->unk2B4 = record->unk2A8;
    record->unk2B8 = record->unk2AC;
    record->unk5F0 = (s32)((u32)record->unk5F0 | 0x80000000U);
    record->unk384 = D_800959E0;
    func_15124AB4(base);
    func_15125394(base);
    record->unk5FC = 10;
    record->unk26C = 1.0f;
    func_1512D66C((u8 *)base);
    slot = record->unk23D;
    record->unk238 = -1;
    record->unk3CC = slot;
    record->unk368 = slot;
    object = &D_800CC2D0[slot];
    record->unk3D0 = object;
    record->unk3D4 = (PlayerSetupActorView *)object->unk31C;
    func_151298C0(base, resourceKey);
    record->unk7CC = 2;
    record->unk3F4 = -1.0f;
    record->unk3F8 = -1.0f;
    value = D_800959E4;
    record->unk7BC = value;
    record->unk3E0 = record->unk3A0;
    record->unk3D4->unk18C = value;
    func_1512D6F0((u8 *)base);
    func_15125924(base);
    record->unk674 = 1.0f;
    func_15085430(record->unk3D0, setupMode, 0);
    func_15005A60(base, resourceKey);
    record->unk364 = D_800959E8;
    record->unk2E0 = record->unk2BC;
    record->unk2EC = record->unk2F8;
    record->unk7E8 = 50.0f;
    record->unk86C = D_800959EC;
    record->unk8BC = (s32)D_800BE2B0[record->unk23D];
    D_80089520 = 0;
    D_800C3671 = 0;
    D_80089524[record->unk23D] = 0;
    D_80089534[record->unk23D] = 0;
    record->unk5FE = 60;
    record->unk23C = 1;
}

/* Non-matching C placeholders for asm/nonmatchings/game_32740/func_15005818.s. */
s32 func_15005818() {
    return 0;
}
// void func_15005818(struct108 *arg0, void *arg1, void *arg2) {
//     void *sp48;
//     f32 temp_f0;
//     f32 temp_f12;
//     f32 temp_f14;
//     f32 temp_f2;
//     f32 temp_f2_2;
//     void *temp_a1;
//     void *temp_v0;
//     void *temp_v1;
//
//     arg0->unk23C = (u8)1;
//     temp_v1 = arg0->unk2F8;
//     arg0->unk2F8 = (f32) arg2->unk0;
//     arg0->unk2FC = (f32) arg2->unk4;
//     arg0->unk300 = (f32) arg2->unk8;
//     arg0->unk27C = (s32) temp_v1->unk0;
//     arg0->unk280 = (s32) temp_v1->unk4;
//     arg0->unk284 = (s32) temp_v1->unk8;
//     arg0->unk304 = (s32) temp_v1->unk0;
//     arg0->unk308 = (s32) temp_v1->unk4;
//     arg0->unk30C = (s32) temp_v1->unk8;
//     temp_f0 = arg0->unk2FC;
//     sp48 = temp_v1;
//     func_1510E7A4(arg0->unk644, arg0->unk648, arg0->unk354, arg0->unk360, arg0->unk640, 0, arg0->unk2F8, temp_f0, arg0->unk300, temp_f0, 0, 0, D_800959F0, temp_f0);
//     temp_f2 = arg0->unk354;
//     arg0->unk358 = temp_f2;
//     arg0->unk35C = temp_f2;
//     temp_v0 = arg0->unk2A4;
//     temp_a1 = arg0->unk2BC;
//     arg0->unk2A4 = (f32) arg1->unk14;
//     arg0->unk2A8 = (f32) arg1->unk18;
//     arg0->unk2AC = (f32) arg1->unk1C;
//     temp_a1->unk0 = (s32) temp_v0->unk0;
//     temp_a1->unk4 = (s32) temp_v0->unk4;
//     temp_a1->unk8 = (s32) temp_v0->unk8;
//     temp_f12 = arg0->unk2A4 - arg0->unk2F8;
//     temp_f14 = arg0->unk2AC - arg0->unk300;
//     arg0->unk2B0 = (s32) temp_v0->unk0;
//     arg0->unk2B4 = (s32) temp_v0->unk4;
//     temp_f2_2 = arg0->unk2FC - arg0->unk354;
//     arg0->unk2B8 = (s32) temp_v0->unk8;
//     arg0->unk34C = temp_f2_2;
//     arg0->unk348 = temp_f2_2;
//     arg0->unk374 = sqrtf((temp_f12 * temp_f12) + (temp_f14 * temp_f14));
//     arg0->unk2E0 = (s32) temp_a1->unk0;
//     arg0->unk2E4 = (s32) temp_a1->unk4;
//     arg0->unk2E8 = (s32) temp_a1->unk8;
//     arg0->unk2EC = (s32) temp_v1->unk0;
//     arg0->unk2F0 = (s32) temp_v1->unk4;
//     arg0->unk2F4 = (s32) temp_v1->unk8;
//     func_15124B18(temp_f12, temp_f14, arg0, temp_a1);
//     func_15125330(arg0);
//     func_1512523C(arg0);
//     func_15123070(arg0);
//     arg0->unk5F0 = (s32) (arg0->unk5F0 | 4);
//     if ((D_800BE9F0 != 0x21) && (D_800C35EA != 1)) {
//         func_1512D560(arg0, 5, 0);
//         D_800C3600->unkC = (f32) arg0->unk37C;
//         func_1512D560(arg0, 8, D_800C3600);
//         func_1512D560(arg0, 6, 0);
//     }
// }
