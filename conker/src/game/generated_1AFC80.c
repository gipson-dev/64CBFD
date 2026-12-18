#include <ultra64.h>

typedef struct {
    f32 coefficient;
    u8 pad4[0x14];
} struct1AFC80Coefficient;

extern struct1AFC80Coefficient D_8008D058[];
extern u8 D_800DDE54[];

/* Vertex callbacks and remaining placeholders for asm/1AFC80.s. */

s32 func_151827D0() {
    return 0;
}

typedef struct {
    u8 pad00[0x10];
    s16 x, y, z;
    u16 vertexCount;
    u8 pad18[8];
    Vtx *buffers[2];
    Vtx *source;
    u8 pad2C[0x10];
    s32 channel;
    u8 pad40[0x60];
} HeightMesh15182C5C;

typedef struct {
    f32 unused[2], height;
} HeightSample15182C5C;

extern u8 D_800BE9C0;
/* Y rotation and vertex-count record index use adjacent fields with a 24-byte stride. */
extern s16 D_8008D060[][12], D_8008D062[][12];
extern HeightMesh15182C5C *D_800DBEF4;
extern HeightSample15182C5C *D_800DDE60[];
void func_150A8050(f32 mtx[4][4], f32, f32, f32);
void func_150A7960(f32 mtx[4][4], f32, f32, f32, f32 *, f32 *, f32 *);
f32 func_15182F58(s32, s32);

/* Interpolate a vertical offset for each source vertex and transform it into the active buffer. */
void func_15182C5C(HeightMesh15182C5C *mesh) {
    f32 sample, fraction;
    s32 height;
    s32 channel;
    f32 weights[2];
    s32 index, next;
    f32 matrix[4][4];
    f32 x, y, z;
    Vtx *dest;
    s32 i;

    channel = mesh->channel;
    dest = mesh->buffers[D_800BE9C0];
    func_150A8050(matrix, 0.0f, -D_8008D060[D_800DDE54[channel]][0], 0.0f);
    for (i = 0; i < D_800DBEF4[D_8008D062[D_800DDE54[channel]][0]].vertexCount; i++) {
        sample = func_15182F58(mesh->source[i].v.ob[2], channel);
        index = (s32)sample;
        next = index + 1;
        if (next >= 40) {
            next = 39;
        }
        fraction = sample - index;
        weights[0] = D_800DDE60[channel][index].height * (1.0f - fraction);
        weights[1] = D_800DDE60[channel][next].height * fraction;
        /* Truncate before the signed shift, including for negative offsets. */
        height = (s32)(weights[0] + weights[1]);
        height >>= 4;
        func_150A7960(matrix, mesh->source[i].v.ob[0],
                      mesh->source[i].v.ob[1] + height,
                      mesh->source[i].v.ob[2], &x, &y, &z);
        dest[i].v.ob[0] = (s16)(mesh->x + x);
        dest[i].v.ob[1] = (s16)(mesh->y + y);
        dest[i].v.ob[2] = (s16)(mesh->z + z);
    }
}

f32 func_15182F58(s32 arg0, s32 arg1) {
    f32 value;

    value = D_8008D058[D_800DDE54[arg1]].coefficient * (f32) (arg0 * 40);
    if (value < 0.0f) {
        value = 0.0f;
    } else if (value > 39.0f) {
        value = 39.0f;
    }
    return value;
}

typedef struct {
    u8 pad00[0x14];
    f32 x, y, z;
    u8 pad20[8];
    f32 speed;
} HeightProbe15182FDC;

typedef struct {
    u8 pad00[12];
    s16 minZ, maxX, yaw, mesh;
    u8 pad14[4];
} HeightBounds15182FDC;

extern HeightBounds15182FDC D_8008D050[];
extern s8 D_8008D066[][24];

/* Return full strength at the projected sample and four sevenths at either neighbor. */
s32 func_15182FDC(HeightProbe15182FDC *probe, s32 index, s32 channel) {
    f32 dx, unusedY, dz;
    f32 x, y, z;
    f32 baseX, baseY, baseZ;
    f32 matrix[4][4];
    s32 mesh;
    s32 sample;
    s32 strength;

    if (probe->speed > 3.0f) {
        return 0;
    }
    mesh = D_8008D050[D_800DDE54[channel]].mesh;
    baseX = D_800DBEF4[mesh].x;
    baseY = D_800DBEF4[mesh].y;
    baseZ = D_800DBEF4[mesh].z;
    if (probe->y < D_800DDE60[channel][index].height * 0.0625f + baseY - 300.0f ||
        probe->y > D_800DDE60[channel][index].height * 0.0625f + baseY + 300.0f) {
        return 0;
    }
    dx = probe->x - baseX;
    dz = probe->z - baseZ;
    func_150A8050(matrix, 0.0f, D_8008D050[D_800DDE54[channel]].yaw, 0.0f);
    func_150A7960(matrix, dx, 0.0f, dz, &x, &y, &z);
    if (z > 0.0f || z < D_8008D050[D_800DDE54[channel]].minZ ||
        x < 0.0f || x > D_8008D050[D_800DDE54[channel]].maxX) {
        return 0;
    }
    sample = func_15182F58((s32)z, channel);
    strength = D_8008D066[D_800DDE54[channel]][0];
    if (index == sample) {
        return strength;
    }
    if (sample == index - 1 || index + 1 == sample) {
        return strength * 4 / 7;
    }
    return 0;
}
