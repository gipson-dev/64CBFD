#include <ultra64.h>
#include "functions.h"
#include "variables.h"

void func_1512DD50(struct108 *);
void func_1512DEA4(struct108 *);
void func_150495B0(f32 *, f32, f32 *, f32, f32, f32);
extern f32 D_800A3710, D_800A3714;

#ifdef __GNUC__
#define LINE_RECORD_ALIAS __attribute__((__may_alias__))
#else
#define LINE_RECORD_ALIAS
#endif
typedef struct LINE_RECORD_ALIAS { u8 kind; u8 pad01[15]; f32 x,y,z,inverse,first,second,zero28,zero2c,velocityA,velocityB,targetX,targetY,targetZ; } LineRecord1512DD50;
typedef struct LINE_RECORD_ALIAS { u8 pad00[8]; s32 second; u8 pad0c[0x10]; u32 kind; s32 first; } LineSource1512DD50;
/* Build the inline line record from the owner's position and direction. */
void func_1512DD50(struct108 *owner) {
    f32 dx;
    /* The saved coordinate remains live across the endpoint stores. */
    volatile f32 originZ;
    f32 dy, size, originX, originY;
    LineRecord1512DD50 *record;
    struct17 vector;
    originX = owner->unk70C;
    originY = owner->unk70E;
    originZ = owner->unk710;
    size = owner->unk712;
    dx = owner->unk720 * size;
    dy = owner->unk724 * size;
    size = -dx * owner->unk72C;
    dx = owner->unk728 * dx;
    owner->unk874 = originX - dx;
    owner->unk878 = originY - dy;
    owner->unk87C = originZ - size;
    vector.unk0 = dx + dx;
    vector.unk4 = dy + dy;
    vector.unk8 = size + size;
    size = 1.0f / func_150AD930(&vector.unk0);
    record = (LineRecord1512DD50 *)&owner->unk870;
    record->inverse = size;
    record->x = size * vector.unk0;
    record->y = size * vector.unk4;
    record->z = size * vector.unk8;
    dy = (f32)((LineSource1512DD50 *)&owner->unk6FC)->first; /* Match MIPS signed conversion followed by unsigned adjustment. */
    if (((LineSource1512DD50 *)&owner->unk6FC)->first < 0) dy += 4294967296.0f;
    record->first = dy;
    dy = (f32)((LineSource1512DD50 *)&owner->unk6FC)->second;
    if (((LineSource1512DD50 *)&owner->unk6FC)->second < 0) dy += 4294967296.0f;
    record->second = dy;
    record->zero28 = 0.0f;
    record->zero2c = 0.0f;
    record->kind = ((LineSource1512DD50 *)&owner->unk6FC)->kind;
}

typedef struct LINE_RECORD_ALIAS { f32 x, y, z; } LineOffset;

#if !defined(__sgi) || defined(__GNUC__)
/* Native harnesses supply the incoming guest stack for the default path. */
extern f32 lineCameraStackFloat(s32 byteOffset);
#endif

/* Project onto the camera line, then snap or smooth toward the offset target. */
void func_1512DEA4(struct108 *camera) {
#if defined(__sgi) && !defined(__GNUC__)
    u32 frameTop[2];
#else
    LineOffset local;
#endif
    volatile LineOffset *offset;
    f32 ox, oy, oz;
    f32 lateral;
    LineRecord1512DD50 *line;
    f32 distance;
    f32 dx, dy;
    f32 dz;
    ox = camera->unk874;
    dx = ox - camera->unk2BC;
    oy = camera->unk878;
    dy = oy - camera->unk2C0;
    oz = camera->unk87C;
    dz = oz - camera->unk2C4;
    distance = sqrtf(dx*dx + dy*dy + dz*dz);
    line = (LineRecord1512DD50 *)&camera->unk870;
    line->targetX = ox + line->x * distance;
    line->targetY = oy + line->y * distance;
    line->targetZ = oz + line->z * distance;
#if defined(__sgi) && !defined(__GNUC__)
    /* IDO o32 places frameTop at entry SP - 8. The guest slots at
     * SP - 20 and SP - 12 retain their input bits for kinds above 3. */
    offset = (volatile LineOffset *)((u32)frameTop - 12);
#else
    offset = &local;
#endif
    offset->y = *(f32 *)((u8 *)camera+0x894);
    switch (*(u8 *)&camera->unk870) {
        case 0:
            lateral = line->first;
            offset->x = lateral * line->z;
            offset->z = lateral * -line->x;
            break;
        case 1:
            lateral = line->first;
            offset->x = lateral * -line->z;
            offset->z = lateral * line->x;
            break;
        case 2:
            lateral = line->first;
            offset->x = lateral * line->x;
            offset->z = lateral * line->z;
            break;
        case 3:
            lateral = line->first;
            offset->x = lateral * -line->x;
            offset->z = lateral * -line->z;
            break;
#if !defined(__sgi) || defined(__GNUC__)
        default:
            offset->x = lineCameraStackFloat(-20);
            offset->z = lineCameraStackFloat(-12);
            break;
#endif
    }
    line->targetX += offset->x;
    line->targetY += offset->y;
    line->targetZ += offset->z;
    if (camera->unk23C) {
        camera->unk2F8 = line->targetX;
        camera->unk2FC = line->targetY;
        camera->unk300 = line->targetZ;
        line->zero28 = line->zero2c = 40.0f;
    } else {
        func_150495B0(&line->zero28, 10.0f, &line->velocityA, 0.6f, D_800A3710, camera->unk7B4);
        func_150495B0(&line->zero2c, 10.0f, &line->velocityB, 0.6f, D_800A3714, camera->unk7B4);
        func_150495B0(&camera->unk2F8, line->targetX, (f32 *)((u8 *)camera+0x3C0), line->zero28, line->zero2c, camera->unk7B4);
        func_150495B0(&camera->unk2FC, line->targetY, (f32 *)((u8 *)camera+0x3C4), line->zero28, line->zero2c, camera->unk7B4);
        func_150495B0(&camera->unk300, line->targetZ, (f32 *)((u8 *)camera+0x3C8), line->zero28, line->zero2c, camera->unk7B4);
    }
}
