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

typedef struct { u8 pad[0x2F8]; vertex eye; u8 rest[0x9A0 - 0x304]; } ViewE28DC;
extern ViewE28DC *D_800DBFF0;
extern u8 D_800BE9C0;
extern u32 D_800D2C9C;
Gfx *func_15094F70(Gfx *, QuadTextureE1AB0 *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);

/* Draw the camera-facing quad for descriptor 11 in the active vertex bank. */
Gfx *func_150E28DC(Gfx *dl, QuadFactoryRecordE1AB0 *q, s16 view) {
    vertex ends[2]; vertex eye[1]; vertex normal[1]; vertex delta[1];
    f32 length, factor;
    vertex corners[4];
    f32 width;
    s32 i;
    f32 swap;

    f32 dist[2];
    u8 texturePacket[24];
    u8 state;

    s32 j;
    if (q->countD6 > 0) {
        ends[0].x = q->x;
        ends[0].y = q->y;
        ends[0].z = q->z;
        ends[1].x = q->x + q->radiusC0 * q->zeroC4;
        ends[1].y = q->y + q->radiusC0 * q->zeroC8;
        ends[1].z = q->z + q->radiusC0 * q->zeroCC;
        eye[0].x = D_800DBFF0[view].eye.x;
        eye[0].y = D_800DBFF0[view].eye.y;
        eye[0].z = D_800DBFF0[view].eye.z;
        width = q->radiusBC;
        /* Retail computes both squared distances but always reverses the endpoints. */
        for (i = 0; &ends[i] < ends+2; i++) {
            length = ends[i].z - eye[0].z;
            factor = ends[i].x - eye[0].x;
            swap = ends[i].y - eye[0].y;
            dist[i] = length*length+(factor*factor+swap*swap);
        }
        swap = ends[1].x;
        ends[1].x = ends[0].x;
        ends[0].x = swap;
        swap = ends[1].y;
        ends[1].y = ends[0].y;
        ends[0].y = swap;
        swap = ends[1].z;
        ends[1].z = ends[0].z;
        ends[0].z = swap;
        delta[0].x = eye[0].x - q->x;
        delta[0].y = eye[0].y - q->y;
        delta[0].z = eye[0].z - q->z;
        normal[0].x = delta[0].y*q->zeroCC - delta[0].z*q->zeroC8;
        normal[0].y = delta[0].z*q->zeroC4 - delta[0].x*q->zeroCC;
        normal[0].z = delta[0].x*q->zeroC8 - delta[0].y*q->zeroC4;
        for (i = 0; i < 2; i++) {
            delta[0].x = ends[i].x - eye[0].x;
            delta[0].y = ends[i].y - eye[0].y;
            delta[0].z = ends[i].z - eye[0].z;
            normal[0].x = delta[0].y*q->zeroCC - delta[0].z*q->zeroC8;
            normal[0].y = delta[0].z*q->zeroC4 - delta[0].x*q->zeroCC;
            normal[0].z = delta[0].x*q->zeroC8 - delta[0].y*q->zeroC4;
            length = sqrtf(normal[0].x*normal[0].x+normal[0].y*normal[0].y+normal[0].z*normal[0].z);
            if (length == 0.0f) return dl;
            factor = width / length;
            normal[0].x *= factor;
            normal[0].y *= factor;
            normal[0].z *= factor;
            corners[i*2].x = ends[i].x + normal[0].x;
            corners[i*2].y = ends[i].y + normal[0].y;
            corners[i*2].z = ends[i].z + normal[0].z;
            corners[i*2+1].x = ends[i].x - normal[0].x;
            corners[i*2+1].y = ends[i].y - normal[0].y;
            corners[i*2+1].z = ends[i].z - normal[0].z;
        }
        for (i = 0; i < 4; i++)
            for (j = 0; j < 3; j++)
                q->vertices[D_800BE9C0 * 4 + i].v.ob[j] = ((f32 *)&corners[i])[j];
        dl = func_15094F70(dl, D_8008CA4C[q->textureIndex], 0, texturePacket, 0, 0, 0, 2, 3);
        state = 0;
        dl = func_15142FBC(dl, (D_800D2C9C | 0x80000) | 0x2CA0, 0x504A50, &state);
        gSPVertex(dl++, &q->vertices[D_800BE9C0 * 4], 4, 0);
        gSP1Triangle(dl++, 0, 1, 3, 0);
        gSP1Triangle(dl++, 0, 3, 2, 0);
    }
    q->phaseDB = 1;
    return dl;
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
