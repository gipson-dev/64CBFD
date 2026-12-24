#include "game/impact.h"

typedef struct { s32 values[9]; } ImpactTable;

/* The hit rotation is nine signed halfwords. The next float is word aligned. */
typedef struct {
    ImpactVector direction;
    ImpactRotation rotation;
    f32 radius;
    s32 kind, count;
    ImpactVector position;
    f32 field38, field3C, field40, field44, field48, field4C;
    s32 field50, field54;
    f32 field58, field5C, field60, field64;
    s16 field68, field6A, field6C, field6E, field70, field72;
    s8 flag;
} ImpactBurst;

typedef struct {
    s32 kind, count;
    ImpactVector position, direction;
    ImpactRotation rotation;
    f32 radius, field38, field3C, field40, field44;
    s16 field48, field4A;
    f32 field4C, field50, field54;
} ImpactSpread;

extern ImpactTable D_800AA718, D_800AA73C;
extern f32 D_800AA7E0, D_800AA7E4, D_800AA7E8, D_800AA7EC, D_800AA7F0;
extern f32 D_800AA7F8, D_800AA7FC, D_800AA800, D_800AA804, D_800AA808;
void func_1514FBFC(ImpactBurst *, u8, s32);
void func_15151D6C(ImpactSpread *, ImpactTable *, ImpactTable *, s32, u8, s32);

/* Submit the start effects, then orient both emitters at the surface hit. */
void func_151BB61C(s32 active, ImpactVector *start, ImpactVector *end, u8 slot, s32 context) {
    ImpactRotation rotation;
    ImpactVector point, delta;
    s32 surface;
    ImpactVector right, up, normal;
    ImpactBurst burst;

    if (active) {
        func_15055A2C(0, start->x, start->y, start->z, 0);
        delta.x = end->x - start->x;
        delta.y = end->y - start->y;
        delta.z = end->z - start->z;
        func_151C05A4(start, slot, context);
        func_151C05F0(start, slot, context);
        func_151C04F8(start, slot, context);
        func_151BBEE4(start, slot, context);
        if (func_150AC9C0(start->x, start->y, start->z, delta.x, delta.y, delta.z,
                          0, &rotation, &point.x, &point.y, &point.z, 0, &surface, 0, 0.0f)) {
            if (func_15145C90(surface)) func_151BBFBC(&rotation, &point, slot, context);
            if (func_15144E80(rotation.m, &right.x, &up.x, &normal.x) && normal.y < 0.0f)
                func_151C0644(&point, slot, context);
            burst.direction.x = -delta.x;
            burst.direction.y = -delta.y;
            burst.direction.z = -delta.z;
            burst.rotation = rotation;
            burst.radius = 494.0f;
            burst.position = point;
            burst.kind = 3;
            burst.count = 4;
            burst.field38 = D_800AA7E0;
            burst.field3C = D_800AA7E4;
            burst.field40 = 45.0f;
            burst.field44 = 53.0f;
            burst.field48 = 203.0f;
            burst.field4C = 414.0f;
            burst.field50 = 7;
            burst.field54 = 3;
            burst.field58 = 15.0f;
            burst.field5C = D_800AA7E8;
            burst.field60 = D_800AA7EC;
            burst.field64 = D_800AA7F0;
            burst.field68 = 25;
            burst.field6A = 15;
            burst.field6C = 100;
            burst.field6E = 100;
            burst.field70 = 12;
            burst.field72 = 20;
            burst.flag = 0;
            func_1514FBFC(&burst, slot, context);

            {
                ImpactTable first = D_800AA718;
                ImpactTable second = D_800AA73C;
                ImpactSpread spread;
                spread.kind = 6;
                spread.count = 6;
                spread.position = point;
                spread.direction.x = -delta.x;
                spread.direction.y = -delta.y;
                spread.direction.z = -delta.z;
                spread.rotation = rotation;
                spread.radius = 456.0f;
                spread.field38 = spread.field3C = 0.0200000014f;
                spread.field40 = D_800AA7F8;
                spread.field44 = D_800AA7FC;
                spread.field48 = 50;
                spread.field4A = 20;
                spread.field4C = D_800AA800;
                spread.field50 = D_800AA804;
                spread.field54 = D_800AA808;
                func_15151D6C(&spread, &first, &second, 9, slot, context);
            }
        }
    }
}
