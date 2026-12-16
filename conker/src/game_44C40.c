#include <ultra64.h>

/* The o32 matrix helpers take float bit patterns in a1 through a3. */
#define func_150A7CB0 func_150A7CB0_legacy_integer_scale
#include "functions.h"
#undef func_150A7CB0
/* The loader writes a pointer to this slot. The shared header still declares an array. */
#define D_800D3098 D_800D3098_legacy_array
#include "variables.h"
#undef D_800D3098

void func_150A00F0(void);
void func_1509BA04(s32);

void func_15017790(void) {
    func_1509C120();
    bzero(D_800D2E4C, 0x1B);
    bzero(&D_800D2E50, 0x10);
    bzero(&D_800D2E60, 9);
    bzero(&D_800D2E70, 0xCC);
    D_800D2E44 = (u8)0;
}

void func_150177F8(void) {
    func_1509BA04(1);
    bzero(&D_800D2F48, 0xC);
    func_150A00F0();
    D_800D2DB0 = D_800968C0;
    D_800D2E41 = 0xA;
    D_800D2E42 = 6;
    D_800D3858 = 0;
    D_800D2E44 = 0;
}

void func_15017868(void) {
    u16 *temp_v0;
    s32 i;

    for (i = 0; i < D_800D2F3C; i++) {
        temp_v0 = func_1509B704((s16)D_800D2F40[i]);
        if ((temp_v0 != 0) && ((temp_v0[0] & 0x1000) != 0)) {
            temp_v0[1] = D_800BE9F0;
        }

    }
    func_1509BA04(0);
    func_1509B4A0(*(((s16*)&D_800BE9F0)+1), 1); // er?
}

typedef struct {
    s16 x, y, z;
    s16 radiusX, height, radiusZ;
    f32 angle0, angle1;
    u8 pad14;
    u8 flags;
    u8 options;
    u8 subtype;
    u8 pad18[8];
    u32 field20;
    u8 pad24[0x10];
} ResourceRecord44C40;

void func_15017B20(ResourceRecord44C40 *, s32);

extern ResourceRecord44C40 *D_800D3098;
extern ResourceRecord44C40 **D_800D3270;
extern s32 D_800D3274;
extern u8 D_800D30F0[0x180];
extern u8 D_800D30D0[0x20];
void *allocate_memory(s32, s32, s32, s32);

/* Read resource records and collect pointers to the selected type-one entries. */
void func_15017930(s32 index) {
    u32 count;
    u32 i;
    s32 type;
    ResourceRecord44C40 *record;
    ResourceRecord44C40 **out;

    D_800D3094 = func_1502B7F0((void **)&D_800D3098, 3, 12, index, 5);
    count = (u32)D_800D3094 / sizeof(ResourceRecord44C40);
    D_800D3094 = count;
    func_15017B20(D_800D3098, count);

    D_800D3274 = 0;
    D_800D3270 = 0;
    for (i = 0; i < D_800D3094; i++) {
        record = (ResourceRecord44C40 *)((unsigned long)D_800D3098 + i * sizeof(ResourceRecord44C40));
        if ((record->flags >> 2) == 1 &&
            (record->subtype == 2 || record->subtype == 0 || record->subtype == 6)) {
            D_800D3274++;
        }
        type = record->flags >> 2;
        if (type == 2 || type == 7) {
            record->field20 = 0;
        }
    }

    if (D_800D3274) {
        D_800D3270 = allocate_memory(D_800D3274 * sizeof(*out), 1, 0, 0);
        if ((out = D_800D3270) != 0) {
            ResourceRecord44C40 **cursor = out;

            for (i = 0; i < D_800D3094; i++) {
                record = (ResourceRecord44C40 *)((unsigned long)D_800D3098 + i * sizeof(ResourceRecord44C40));
                if ((record->flags >> 2) == 1 &&
                    (record->subtype == 2 || record->subtype == 0 || record->subtype == 6)) {
                    *cursor++ = &D_800D3098[i];
                }
            }
        }
    }

    bzero(D_800D30F0, 0x180);
    bzero(D_800D30D0, 0x20);
}

typedef struct {
    u64 overlaps[3];
    u8 count;
    u8 pad19;
    s16 minX, maxX;
    s16 minY, maxY;
    s16 minZ, maxZ;
    u8 pad26[2];
} ResourceBounds44C40;

extern ResourceBounds44C40 *D_800D309C;
extern u64 D_800D30A0[3];
extern u64 D_800D30B8[3];

void func_150A0D14(ResourceRecord44C40 *);
void func_15017FA4(ResourceRecord44C40 *, ResourceBounds44C40 *);

/* Keep the retail endpoint comparisons, including their treatment of equal bounds. */
#define OVERLAP_44C40(lo, hi) \
    ((D_800D309C[j].lo >= D_800D309C[i].lo && D_800D309C[j].lo < D_800D309C[i].hi) || \
     (D_800D309C[j].lo < D_800D309C[i].lo && D_800D309C[i].lo < D_800D309C[j].hi) || \
     (D_800D309C[i].lo < D_800D309C[j].hi && D_800D309C[j].hi < D_800D309C[i].hi))

/* Build the two record masks and the overlap lists for the second group. */
void func_15017B20(ResourceRecord44C40 *records, s32 count) {
    s32 i, j;
    u64 *outer, *inner, *out;
    u64 bitI, bitJ;

    D_800D309C = allocate_memory(count * sizeof(ResourceBounds44C40), 1, 1, 0);
    for (i = 0; i < count; i++) {
        func_150A0D14(&records[i]);
        func_15017FA4(&records[i], &D_800D309C[i]);
    }

    bzero(D_800D30A0, sizeof(D_800D30A0));
    for (i = 0; i < count; i++) {
        if (((records[i].flags & 3) == 3 || (records[i].options & 8)) && !(records[i].options & 4)) {
            D_800D30A0[i >> 6] |= (u64)1 << (i & 63);
        }
    }
    bzero(D_800D30B8, sizeof(D_800D30B8));
    for (i = 0; i < count; i++) {
        if ((records[i].flags & 3) != 3 && !(records[i].options & 8) && !(records[i].options & 4)) {
            D_800D30B8[i >> 6] |= (u64)1 << (i & 63);
        }
    }

    outer = D_800D30B8;
    bitI = 1;
    for (i = 0; i < count; i++) {
        D_800D309C[i].count = 0;
        if (*outer & bitI) {
            inner = D_800D30B8;
            bitJ = 1;
            out = (u64 *)&D_800D309C[i];
            bzero(D_800D309C[i].overlaps, sizeof(D_800D30B8));
            for (j = 0; j < count; j++) {
                if ((*inner & bitJ) && OVERLAP_44C40(minX, maxX) &&
                    OVERLAP_44C40(minY, maxY) && OVERLAP_44C40(minZ, maxZ)) {
                    *out |= bitJ;
                    D_800D309C[i].count++;
                }
                bitJ <<= 1;
                if (!bitJ) {
                    inner++;
                    out++;
                    bitJ = 1;
                }
            }
        }
        bitI <<= 1;
        if (!bitI) {
            outer++;
            bitI = 1;
        }
    }
}
#undef OVERLAP_44C40

void func_150A7CB0(f32 [4][4], f32, f32, f32);
void func_150A7DA0(f32 [4][4], f32, f32, f32);
void func_150A7A48(f32 [4][4], f32 [4][4], f32 [4][4]);
void func_150A8050(f32 [4][4], f32, f32, f32);
void func_150A7960(f32 [4][4], f32, f32, f32, f32 *, f32 *, f32 *);

/* Transform the eight corners of the record volume to get its signed axis limits. */
void func_15017FA4(ResourceRecord44C40 *record, ResourceBounds44C40 *bounds) {
    s32 i;
    s32 shape;
    s32 skip;
    s32 minX, maxX, minY, maxY, minZ, maxZ;
    f32 matrix[4][4];
    f32 temp[4][4];
    f32 x, y, z;
    f32 tx, ty, tz;

    skip = 0;
    shape = record->flags & 3;
    switch (shape) {
        case 0:
            func_150A7DA0(temp, 0.0f, 1.0f, 0.0f);
            func_150A7CB0(matrix, record->radiusX, record->height * 0.5f, record->radiusX);
            func_150A7A48(temp, matrix, matrix);
            func_150A8050(temp, record->angle0, record->angle1, 0.0f);
            func_150A7A48(matrix, temp, matrix);
            break;
        case 1:
            func_150A7CB0(matrix, record->radiusX, record->radiusX, record->radiusX);
            break;
        case 2:
            func_150A7DA0(temp, 0.0f, 1.0f, 0.0f);
            func_150A7CB0(matrix, record->radiusX, record->height * 0.5f, record->radiusZ);
            func_150A7A48(temp, matrix, matrix);
            func_150A8050(temp, record->angle0, record->angle1, 0.0f);
            func_150A7A48(matrix, temp, matrix);
            break;
        default:
            skip = 1;
            break;
    }
    minX = minY = minZ = 0;
    maxX = maxY = maxZ = 0;
    if (!skip) {
        for (i = 0; i < 8; i++) {
            x = i & 1 ? 1.0f : -1.0f;
            y = i & 2 ? 1.0f : -1.0f;
            z = i & 4 ? 1.0f : -1.0f;
            func_150A7960(matrix, x, y, z, &tx, &ty, &tz);
            if (tx < minX) {
                minX = tx;
            } else if (tx > maxX) {
                maxX = tx;
            }
            if (ty < minY) {
                minY = ty;
            } else if (ty > maxY) {
                maxY = ty;
            }
            if (tz < minZ) {
                minZ = tz;
            } else if (tz > maxZ) {
                maxZ = tz;
            }
        }
    }
    bounds->minX = record->x + minX;
    bounds->maxX = record->x + maxX;
    bounds->minY = record->y + minY;
    bounds->maxY = record->y + maxY;
    bounds->minZ = record->z + minZ;
    bounds->maxZ = record->z + maxZ;
}
