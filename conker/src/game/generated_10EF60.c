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
    s32 i;
    u32 width, height;

    created = func_15167A68(11, 0, 256, 1, 255, 1);
    if (created == NULL) return;
    created->lifetime = lifetime;
    created->x = x;
    created->y = y;
    created->z = z;
    created->yaw = func_150484A0(-(targetX - x), -(targetZ - z));
    created->pitch = func_150484A0(targetY - y,
        sqrtf((targetX - x) * (targetX - x) + (targetZ - z) * (targetZ - z)));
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
    /* Use the last texel on each axis. Narrow after conversion to 5 fractional bits. */
    for (i = 0; i != 2; i++) {
        width = (u32)D_8008CA4C[created->textureIndex]->width - 1U;
        height = (u32)D_8008CA4C[created->textureIndex]->height - 1U;
        created->vertices[i * 4 + 2].v.tc[0] = 0x2000;
        created->vertices[i * 4 + 2].v.tc[1] = 0x2000;
        created->vertices[i * 4 + 2].v.flag = 0;
        created->vertices[i * 4 + 0].v.tc[0] = (u16)(width << 5) + 0x2000;
        created->vertices[i * 4 + 0].v.tc[1] = 0x2000;
        created->vertices[i * 4 + 0].v.flag = 0;
        created->vertices[i * 4 + 3].v.tc[0] = 0x2000;
        created->vertices[i * 4 + 3].v.tc[1] = (u16)(height << 5) + 0x2000;
        created->vertices[i * 4 + 3].v.flag = 0;
        created->vertices[i * 4 + 1].v.tc[0] = (u16)(width << 5) + 0x2000;
        created->vertices[i * 4 + 1].v.tc[1] = (u16)(height << 5) + 0x2000;
        created->vertices[i * 4 + 1].v.flag = 0;
    }
    created->phaseDB = 0;
}

typedef struct {
    s16 heading;
    s8 elevation;
    u8 chance;
    vertex target;
    struct17 normal;
} QuadAimE1D14;
extern QuadAimE1D14 D_800D9960[];
extern struct127 D_800CC2D0[];
extern u8 D_800BE616;
extern s32 D_800BE9E4, D_800DBE4C;
extern u8 *D_800DBE3C;
extern u32 *D_800DBE5C;
void func_1516972C(struct102 *);
void func_150A7960(f32 *, f32, f32, f32, f32 *, f32 *, f32 *);
s32 func_151EF610(void);
f32 func_150AD900(f32 *, f32 *);
void func_15049148(struct17 *, f32, struct17 *);
void func_15048F58(struct17 *, struct17 *, struct17 *);
u16 func_10010F88(s32, u16, s16, u8, s32, s16, s16, s16, s16, s16);
void func_1505A184(u16, f32, f32, f32 *, f32 *, f32 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, u8 **, void *, f32 *, f32 *, f32 *, f32 *, s32 *,
                  s32, f32);
u32 func_1510F8CC(u32);
f32 func_150AD78C(f32);
f32 func_150AD780(f32);
s32 func_150E1570(struct127 *, f32, f32, f32, f32, f32, f32, s32, s32);
void func_150E4550(f32, f32, f32, s32, u32, u8 *, s32);

/* Refresh a linked beam or advance an independent quad along its heading. */
void func_150E1D14(QuadFactoryRecordE1AB0 *q) {
    f32 dx, dy, dz;
    /* Preserve the zero X component across the two rotations in IDO. */
    volatile f32 px;
    f32 py, pz;
    f32 sine, cosine;
    f32 stop;
    f32 distance = 0.0f;
    f32 speed;
    f32 *matrix;
    s32 player;
    s32 texture = 35;
    s32 emit;
    s32 impact;
    s32 heading;
    struct17 delta, reflected;
    s16 vertical;
    f32 magnitude;
    f32 x, y, z;
    f32 scale;
    u8 *surface;
    s32 index, count;

    q->lifetime -= D_800BE9E4;
    if (q->lifetime < 0 ||
        (q->owner && q->countE0 != -1 && ((struct127 *)q->owner)->unk84.uh != q->countE0)) {
        func_1516972C((struct102 *)q);
        return;
    }
    if (q->mode) {
        /* Refresh player endpoints every fourth tick, independently of firing. */
        if (!q->zeroE3) {
            if (q->owner && ((struct127 *)q->owner)->unk1D4 &&
                ((struct127 *)q->owner)->unique_id == q->styleDA &&
                (player = ((struct127 *)q->owner)->unk127) != 255) {
                matrix = (f32 *)((u8 *)((struct127 *)q->owner)->unk1D4 + q->styleE2 * 64);
                func_150A7960(matrix, q->valuesE4[0], q->valuesE4[1], q->valuesE4[2], &q->x, &q->y,
                              &q->z);
                func_150A7960(matrix, q->valuesE4[3], q->valuesE4[4], q->valuesE4[5], &q->targetX,
                              &q->targetY, &q->targetZ);
                q->zeroE3 = 3;
            }
        } else
            q->zeroE3--;
        q->countD6 -= D_800BE9E4;
        if ((count = q->countD6) < -q->countD4) {
            q->countD6 = q->countD2;
            if (q->owner && ((struct127 *)q->owner)->unk1D4 &&
                ((struct127 *)q->owner)->unique_id == q->styleDA) {
                matrix = (f32 *)((u8 *)((struct127 *)q->owner)->unk1D4 + q->styleE2 * 64);
                func_150A7960(matrix, q->valuesE4[0], q->valuesE4[1], q->valuesE4[2], &q->x, &q->y,
                              &q->z);
                player = ((struct127 *)q->owner)->unk127;
                func_150A7960(matrix, q->valuesE4[3], q->valuesE4[4], q->valuesE4[5], &q->targetX,
                              &q->targetY, &q->targetZ);
                stop = 0.0f;
                /* The byte counter emits on the first cycle and every third cycle thereafter. */
                if (!q->zeroFD--) {
                    q->zeroFD = 2;
                    emit = 1;
                } else
                    emit = 0;
                speed = q->parameterA8 == 0.0f ? func_151EF610() % 70 + 40.0f : q->parameterA8;
                impact = 0;
                if (player != 255) {
                    heading =
                        ((struct127 *)q->owner)->unk76 - ((struct127 *)q->owner)->unk31C->unk12;
                    if (heading == D_800D9960[player].heading &&
                        ((struct127 *)q->owner)->unk1D1 == D_800D9960[player].elevation) {
                        q->targetX = D_800D9960[player].target.x;
                        q->targetY = D_800D9960[player].target.y;
                        q->targetZ = D_800D9960[player].target.z;
                        if (!D_800BE616 && func_151EF610() % 100 < D_800D9960[player].chance) {
                            /* Reflect the incoming vector around the cached surface normal. */
                            delta.unk0 = q->targetX - q->x;
                            delta.unk4 = q->targetY - q->y;
                            delta.unk8 = q->targetZ - q->z;
                            func_15049148(
                                &D_800D9960[player].normal,
                                2.0f * func_150AD900(&D_800D9960[player].normal.unk0, &delta.unk0),
                                &reflected);
                            func_15048F58(&delta, &reflected, &reflected);
                            reflected.unk0 += q->targetX;
                            reflected.unk4 += q->targetY;
                            reflected.unk8 += q->targetZ;
                            func_150E1AB0(0, q->targetX, q->targetY, q->targetZ, reflected.unk0,
                                          reflected.unk4, reflected.unk8,
                                          func_151EF610() % 35 + 20.0f, 0.0f, 8, 320, 30, 35, 0, 0,
                                          0, NULL, 0, 0, 0, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
                                          0.0f);
                            func_10010F88(func_151EF610() % 6 + 43, 10000, 0, 0, player,
                                          (s32)q->targetX, (s32)q->targetY, (s32)q->targetZ, 500,
                                          2000);
                        }
                        stop = 1.0f;
                    } else {
                        vertical = ((struct127 *)q->owner)->unk1D1 * 200;
                        func_1505A184(heading, 2000.0f, vertical * 0.0054931640625f, &q->targetX,
                                      &q->targetZ, &q->targetY);
                        q->targetX += q->x;
                        q->targetY += q->y;
                        q->targetZ += q->z;
                    }
                    q->radiusC0 = (func_151EF610() % 3) * 80.0f + 80.0f;
                } else {
                    if (emit) {
                        /* Non-player beams trace the displacement over the child lifetime. */
                        x = q->targetX - q->x;
                        y = q->targetY - q->y;
                        z = q->targetZ - q->z;
                        magnitude = sqrtf(x * x + y * y + z * z);
                        scale = 75.0f * speed / magnitude;
                        if (func_150AC9C0(q->x, q->y, q->z, x * scale, y * scale, z * scale,
                                          &surface, NULL, &x, &y, &z, NULL, NULL, 0, 0.0f)) {
                            q->targetX = x;
                            q->targetY = y;
                            q->targetZ = z;
                            stop = 1.0f;
                            index = ((u32)surface - (u32)D_800DBE3C) / 12;
                            if (index >= 0 && index < D_800DBE4C && D_800DBE5C)
                                impact = func_1510F8CC(D_800DBE5C[index]);
                        }
                    }
                    texture = 67;
                }
                q->yaw = func_150484A0(-(q->targetX - q->x), -(q->targetZ - q->z));
                q->pitch = func_150484A0(q->targetY - q->y,
                                         sqrtf((q->targetX - q->x) * (q->targetX - q->x) +
                                               (q->targetZ - q->z) * (q->targetZ - q->z)));
                q->zeroC4 = 0.0f;
                q->zeroC8 = 0.0f;
                q->zeroCC = 0.0f;
                if (emit)
                    func_150E1AB0(0, q->x, q->y, q->z, q->targetX, q->targetY, q->targetZ, speed,
                                  stop, 15, 820, 75, texture, 0, 0, 0, q->owner, 0, 0, 0, impact,
                                  q->flagFE, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);
            } else {
                func_1516972C((struct102 *)q);
                return;
            }
        }
    }
    if ((count = q->countD6) > 0) {
        sine = func_150AD78C(q->pitch);
        cosine = func_150AD780(q->pitch);
        px = 0.0f;
        py = 0.0f - sine * -1.0f;
        pz = px + cosine * -1.0f;
        sine = func_150AD78C(q->yaw);
        cosine = func_150AD780(q->yaw);
        scale = px;
        dx = cosine * scale + sine * pz;

        dz = -sine * scale + cosine * pz;
        if (q->parameterAC != 0.0f) {
            distance = sqrtf((q->targetX - q->x) * (q->targetX - q->x) +
                             (q->targetY - q->y) * (q->targetY - q->y) +
                             (q->targetZ - q->z) * (q->targetZ - q->z));
        }
        /* The initial phase uses half the usual displacement. */
        if (!q->phaseDB) {
            dx *= 0.5f;
            py *= 0.5f;
            dz *= 0.5f;
        }
        dy = py;
        q->zeroC4 = dx;
        q->zeroC8 = dy;
        q->zeroCC = dz;
        scale = q->parameterA8 * D_800BE9E4;
        if (distance < scale && q->parameterAC != 0.0f) {
            q->radiusC0 = distance;
            dx *= distance;
            dy *= distance;
            dz *= distance;
        } else {
            dx *= scale;
            dy *= scale;
            dz *= scale;
        }
        if (q->flagFE == 1) {
            if (q->owner)
                index = (struct127 *)q->owner - D_800CC2D0;
            else
                index = 0;
            func_150E1570(q->owner, q->x, q->y, q->z, q->x + dx, q->y + dy, q->z + dz, index, 0);
        }
        q->x += dx;
        q->y += dy;
        q->z += dz;
        if (q->parameterAC != 0.0f) {
            magnitude = sqrtf((q->targetX - q->x) * (q->targetX - q->x) +
                              (q->targetY - q->y) * (q->targetY - q->y) +
                              (q->targetZ - q->z) * (q->targetZ - q->z));
            if (magnitude < q->parameterAC || distance < magnitude) {
                if (q->flagFC)
                    func_150E4550(q->targetX, q->targetY, q->targetZ, 1, q->flagFC, NULL, 255);
                func_1516972C((struct102 *)q);
                return;
            }
            if (magnitude < q->radiusC0)
                q->radiusC0 = magnitude;
        }
    }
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

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ s32 first, second; u8 firstId, secondId; } OwnerSwapEvent;

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{ u8 pad0[0xDA]; u8 identity; u8 padDB; s32 current; } OwnerSwapLink;

/* Event 0x2D swaps the linked owner and its identity byte. */
void func_150E2FC0(u8 *record, u8 *payload, u8 event) {
    OwnerSwapLink *link = (OwnerSwapLink *)(record);

    if (event == 0x2D) {
        const OwnerSwapEvent *swap = (const OwnerSwapEvent *)payload;
        s32 first = swap->first;

        if (first == link->current) {
            link->current = swap->second;
            link->identity = swap->secondId;
        } else if (link->current == swap->second) {
            link->current = first;
            link->identity = swap->firstId;
        }
    }
}
