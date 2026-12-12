#include <ultra64.h>
#include "structs.h"

/* Recovered functions and remaining placeholders for asm/10EF60.s. */

typedef struct {
    u8 header[0x10];
    Vtx vertices[8];
    s16 lifetime; u8 retained92[2];
    f32 x, y, z, pitch, yaw, parameterA8, parameterAC;
    f32 targetX, targetY, targetZ, radiusBC, radiusC0;
    f32 zeroC4, zeroC8, zeroCC;
    s8 mode; u8 retainedD1;
    s16 countD2, countD4, countD6, textureIndex;
    u8 styleDA, phaseDB;
    void *owner;
    s16 countE0; u8 styleE2, zeroE3;
    f32 valuesE4[6];
    u8 flagFC, zeroFD, flagFE, retainedFF;
} QuadFactoryRecordE1AB0;
typedef struct { u8 retained0[6]; u16 width, height; } QuadTextureE1AB0;
extern QuadTextureE1AB0 *D_8008CA4C[];
void *func_15167A68(s32, s32, s32, s32, u8, u8);
void func_1516979C(struct102 *);
f32 func_150484A0(f32, f32);
f32 sqrtf(f32);

/* Create two texture-sized quads with directed and optional linked state. */
void func_150E1AB0(s32 unused0, f32 x, f32 y, f32 z,
    f32 targetX, f32 targetY, f32 targetZ, f32 parameterA8, f32 parameterAC,
    f32 radiusBC, f32 radiusC0, s16 lifetime, u16 textureIndex, s8 mode,
    s16 count14, s16 count15, void *owner, u8 style17, u8 style18,
    s32 count19, u8 flag20, u8 flag21, f32 value22, f32 value23,
    f32 value24, f32 value25, f32 value26, f32 value27) {
    QuadFactoryRecordE1AB0 *created;
    f32 dx, dz;
    s32 i;
    u16 width, height;

    created = func_15167A68(11, 0, 256, 1, 255, 1);
    if (created == NULL) return;
    created->lifetime = lifetime;
    created->x = x;
    created->y = y;
    created->z = z;
    dx = targetX - x;
    dz = targetZ - z;
    created->yaw = func_150484A0(-dx, -dz);
    created->pitch = func_150484A0(targetY - y, sqrtf(dx * dx + dz * dz));
    created->zeroC4 = 0.0f;
    created->zeroC8 = 0.0f;
    created->zeroCC = 0.0f;
    created->targetX = targetX;
    created->targetY = targetY;
    created->targetZ = targetZ;
    created->parameterAC = parameterAC;
    created->parameterA8 = parameterA8;
    created->radiusBC = radiusBC;
    created->radiusC0 = radiusC0;
    created->zeroE3 = 0;
    created->flagFC = flag20;
    created->zeroFD = 0;
    created->flagFE = flag21;
    created->owner = owner;
    created->textureIndex = textureIndex;
    created->mode = mode;
    if (created->mode != 0) {
        if (owner == NULL) { func_1516979C((struct102 *)created); return; }
        created->countD2 = count14;
        created->countD6 = -count15;
        created->countD4 = count15;
        created->styleDA = style17;
        created->styleE2 = style18;
        created->countE0 = count19;
        created->valuesE4[0] = value22;
        created->valuesE4[1] = value23;
        created->valuesE4[2] = value24;
        created->valuesE4[3] = value25;
        created->valuesE4[4] = value26;
        created->valuesE4[5] = value27;
    } else {
        created->countD6 = 1;
        created->countE0 = -1;
    }
    for (i = 0; i != 2; i++) {
        width = (u32)D_8008CA4C[created->textureIndex]->width - 1U;
        height = (u32)D_8008CA4C[created->textureIndex]->height - 1U;
        created->vertices[i * 4 + 2].v.tc[0] = 0x2000;
        created->vertices[i * 4 + 2].v.tc[1] = 0x2000;
        created->vertices[i * 4 + 2].v.flag = 0;
        created->vertices[i * 4 + 0].v.tc[0] = ((u32)width << 5) + 0x2000;
        created->vertices[i * 4 + 0].v.tc[1] = 0x2000;
        created->vertices[i * 4 + 0].v.flag = 0;
        created->vertices[i * 4 + 3].v.tc[0] = 0x2000;
        created->vertices[i * 4 + 3].v.tc[1] = ((u32)height << 5) + 0x2000;
        created->vertices[i * 4 + 3].v.flag = 0;
        created->vertices[i * 4 + 1].v.tc[0] = ((u32)width << 5) + 0x2000;
        created->vertices[i * 4 + 1].v.tc[1] = ((u32)height << 5) + 0x2000;
        created->vertices[i * 4 + 1].v.flag = 0;
    }
    created->phaseDB = 0;
}

s32 func_150E1D14() {
    return 0;
}

s32 func_150E28DC() {
    return 0;
}

s32 func_150E2DA4(register s32 arg0, s32 arg1) {
    return arg0;
}

/* Factory forwarders are compiled in translation_units/10EF60_wrappers.c. */

void func_150E2F90(arg0, arg1, arg2)
s32 arg0;
s16 arg1;
s16 arg2;
{
    func_150E2DA4(arg0, arg2);
}

void func_150E2FC0(u8 *arg0, u8 *arg1, u8 arg2) {
    s32 current;
    s32 source;

    if (arg2 == 0x2D) {
        source = *(s32 *)arg1;
        current = *(s32 *)(arg0 + 0xDC);
        if (source == current) {
            *(s32 *)(arg0 + 0xDC) = *(s32 *)(arg1 + 4);
            arg0[0xDA] = arg1[9];
        } else if (current == *(s32 *)(arg1 + 4)) {
            *(s32 *)(arg0 + 0xDC) = source;
            arg0[0xDA] = arg1[8];
        }
    }
}
