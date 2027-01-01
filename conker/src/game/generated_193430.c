#include <ultra64.h>
typedef struct {
    u32 unk0;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u8 unkA;
    u8 unkB;
} structC1D70Source;
extern s16 D_800DCE40;
extern s32 D_800DD220, D_800DD224;
extern u8 *D_800DD228;
extern u8 D_800DD230[], D_800903F4[];
extern u32 D_800D2C9C, D_800A4AC8[];
s32 func_15094F70(s32, structC1D70Source *, s32, u8 *, s32, s32, s32, s32, s32);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);


extern s32 D_800BE9E4;
extern void func_1516972C(void *arg0);

/* Recovered routines and a remaining placeholder for asm/193430.s. */

extern f32 D_800A6C94;
void *func_15167A68(s32, s32, s32, s32, u8, u8);
void func_1517E05C(s32, s32, s32);

/* Initialize a flat or angle-oriented pair of quads and publish its origin. */
void func_15165F80(s32 angle, s32 x, s32 y, s32 z, s32 step,
                   s32 lifetime, s32 mode, u8 selector, s32 category) {
    s32 quad;
    u8 *created;
    f32 radians;
    u8 *vertices;

    created = (u8 *)func_15167A68(4, category, 0xA8, 1, selector, 1);
    if (created != NULL) {
        if (angle == -1) {
            vertices = created;
            quad = 0;
            do {
                quad += 0x40;
                vertices += 0x40;
                *(s16 *)(vertices - 0x2E) = y;
                *(s16 *)(vertices - 0x1E) = y;
                *(s16 *)(vertices - 0x0E) = y;
                *(s16 *)(vertices + 0x02) = y;
                *(s16 *)(vertices - 0x2A) = 0;
                *(s16 *)(vertices - 0x1A) = 0;
                *(s16 *)(vertices - 0x0A) = 0;
                *(s16 *)(vertices + 0x06) = 0;
            } while (quad != 0x80);
            created[0x95] = 0;
        } else {
            radians = angle * D_800A6C94;
            created[0x91] = (s32)(sinf(radians) * 127.0f);
            created[0x90] = (s32)(-cosf(radians) * 127.0f);
            created[0x95] = 1;
        }
        {
            s32 textureQuad = 0;
            u8 *textureVertices = created;

            do {
                textureQuad++;
                textureVertices += 0x40;
                *(s16 *)(textureVertices - 0x28) = 0x2000;
                *(s16 *)(textureVertices - 0x26) = 0x2000;
                *(s16 *)(textureVertices - 0x18) = 0x2800;
                *(s16 *)(textureVertices - 0x16) = 0x2000;
                *(s16 *)(textureVertices - 0x08) = 0x2800;
                *(s16 *)(textureVertices - 0x06) = 0x2800;
                *(s16 *)(textureVertices + 0x08) = 0x2000;
                *(s16 *)(textureVertices + 0x0A) = 0x2800;
            } while (textureQuad != 2);
            *(s16 *)(created + 0x9A) = y;
            *(s16 *)(created + 0x9E) = 1;
            created[0x92] = lifetime;
            created[0x93] = lifetime;
            *(s16 *)(created + 0x98) = x;
            *(s16 *)(created + 0x9C) = z;
            *(s16 *)(created + 0x96) = step;
            created[0x94] = mode;
            func_1517E05C(x, y, z);
        }
    }
}


void *func_15167A68(s32, s32, s32, s32, u8, u8);
void func_1517E05C(s32, s32, s32);
/* Initialize two quads and publish the effect's world-coordinate origin. */
void func_15166118(s32 first, s32 second, s32 x, s32 y, s32 z,
                   s32 step, s32 lifetime, s32 mode, u8 selector, s32 category) {
    u8 *created;
    u8 *vertices;
    s32 quad;

    created = (u8 *)func_15167A68(4, category, 0xA8, 1, selector, 1);
    if (created != NULL) {
        created[0x95] = 2;
        quad = 0, vertices = created;
        do {
            quad++;
            vertices += 0x40;
            *(s16 *)(vertices - 0x28) = 0x2000;
            *(s16 *)(vertices - 0x26) = 0x2000;
            *(s16 *)(vertices - 0x18) = 0x2800;
            *(s16 *)(vertices - 0x16) = 0x2000;
            *(s16 *)(vertices - 0x8) = 0x2800;
            *(s16 *)(vertices - 0x6) = 0x2800;
            *(s16 *)(vertices + 0x8) = 0x2000;
            *(s16 *)(vertices + 0xA) = 0x2800;
        } while (quad != 2);
        *(s16 *)(created + 0x9E) = 1;
        /* Keep the allocator result live across the vertex loop. */
        goto setLifetime;
setLifetime:
        created[0x92] = lifetime;
        created[0x93] = lifetime;
        *(s16 *)(created + 0x98) = x;
        *(s16 *)(created + 0x9A) = y;
        *(s16 *)(created + 0x9C) = z;
        *(s16 *)(created + 0x96) = step;
        created[0x94] = mode;
        created[0xA0] = first;
        created[0xA1] = second;
        func_1517E05C(x, y, z);
    }
}

void func_15166204(u8 *arg0) {
    s32 timer = arg0[0x92];

    *(s16 *)(arg0 + 0x9E) += *(s16 *)(arg0 + 0x96) * D_800BE9E4;
    timer -= D_800BE9E4;
    if (timer <= 0) {
        func_1516972C(arg0);
    } else {
        arg0[0x92] = timer;
    }
}

typedef struct {
    u8 pad[16];
    Vtx v[2][4];
    s8 dx, dz;
    u8 life, total, mode, plane;
    s16 step, x, y, z, radius;
    u8 pitch, yaw;
    u8 tail[6]; /* Both constructors allocate 0xA8 bytes. */
} Quad193430;

typedef struct { f32 x, y, z; } Point193430;
extern u8 D_800BE9C0;
f32 func_15048A40(u8);
f32 func_150489B0(u8);

/* Emit a double-buffered quad in the horizontal, directed or rotated plane. */
Gfx *func_15166268(Gfx *dl, Quad193430 *q, s16 unused) {
    s32 life, x, y, z, r, alpha, half, fade, dx, dz, i;
    Point193430 p[4];
    f32 sx;
    enum { SIN_YAW, COS_PITCH };
    f32 trig[2];
    f32 cy, temp, tz;

    life = q->life;
    if (life) {
        /* Keep this load group together for IDO -g3 scheduling. */
        x = q->x; y = q->y; r = q->radius; z = q->z;
        half = q->total >> 1;
        fade = q->total * 3 / 4;
        if (life < half) {
            q->step = q->step * 14 / 15;
            if (q->step <= 0) q->step = 1;
        }
        life = q->life;
        if (life < fade) alpha = life * 255 / fade;
        else alpha = 255;

        if (q->plane == 0) {
            q->v[D_800BE9C0][0].v.ob[0] = x - r;
            q->v[D_800BE9C0][0].v.ob[2] = z - r;
            q->v[D_800BE9C0][1].v.ob[0] = x + r;
            q->v[D_800BE9C0][1].v.ob[2] = z - r;
            q->v[D_800BE9C0][2].v.ob[0] = x + r;
            q->v[D_800BE9C0][2].v.ob[2] = z + r;
            q->v[D_800BE9C0][3].v.ob[0] = x - r;
            q->v[D_800BE9C0][3].v.ob[2] = z + r;
        } else if (q->plane == 1) {
            dx = q->dx * r / 127;
            dz = q->dz * r / 127;
            q->v[D_800BE9C0][0].v.ob[0] = x - dx;
            q->v[D_800BE9C0][0].v.ob[1] = y + r;
            q->v[D_800BE9C0][0].v.ob[2] = z - dz;
            q->v[D_800BE9C0][1].v.ob[0] = x + dx;
            q->v[D_800BE9C0][1].v.ob[1] = y + r;
            q->v[D_800BE9C0][1].v.ob[2] = z + dz;
            q->v[D_800BE9C0][2].v.ob[0] = x + dx;
            q->v[D_800BE9C0][2].v.ob[1] = y - r;
            q->v[D_800BE9C0][2].v.ob[2] = z + dz;
            q->v[D_800BE9C0][3].v.ob[0] = x - dx;
            q->v[D_800BE9C0][3].v.ob[1] = y - r;
            q->v[D_800BE9C0][3].v.ob[2] = z - dz;
        } else {
            p[0].x = -r; p[0].y = r;  p[0].z = 0;
            p[1].x = r;  p[1].y = r;  p[1].z = 0;
            p[2].x = r;  p[2].y = -r; p[2].z = 0;
            p[3].x = -r; p[3].y = -r; p[3].z = 0;
#if defined(__sgi) && !defined(__GNUC__)
            /* Finish the four local corners before computing rotation coefficients. */
rotateQuadCorners: ;
#endif
            sx = func_15048A40(q->pitch);
            /* Stage the next angle before spilling the preceding result.
             * The scratch integer becomes the vertex index after the calls. */
            temp = func_15048A40(q->yaw);
            i = q->pitch;
            trig[SIN_YAW] = temp;
            tz = func_150489B0(i);
            i = q->yaw;
            trig[COS_PITCH] = tz;
            cy = func_150489B0(i);
            {
                Point193430 *pt;
                for (i = 0, pt = p; pt < p + 4; i++, pt++) {
                    /* Carry the pitched depth into both yaw expressions. */
                    temp = trig[COS_PITCH];
                    tz = temp * pt->z + sx * pt->y;
                    pt->y = temp * pt->y - sx * pt->z;
                    temp = trig[SIN_YAW];
                    pt->z = cy * tz + temp * pt->x;
                    pt->x = cy * pt->x - temp * tz;
                    /* Retail truncates to a word before storing the low half. */
                    q->v[D_800BE9C0][i].v.ob[0] = (s16)(s32)(pt->x + x);
                    q->v[D_800BE9C0][i].v.ob[1] = (s16)(s32)(pt->y + y);
                    q->v[D_800BE9C0][i].v.ob[2] = (s16)(s32)(pt->z + z);
                }
            }
        }
        gDPPipeSync(dl++);
        gDPSetPrimColor(dl++, 0, 0, 255, 255, 255, alpha);
        gSPVertex(dl++, q->v[D_800BE9C0], 4, 0);
        gSP1Triangle(dl++, 0, 1, 2, 0);
        gSP1Triangle(dl++, 0, 2, 3, 0);
    }
    return dl;
}

/* Advance the signed ring offset and submit its display-list packet. */
Gfx *func_151668B8(Gfx *commands, s32 unusedIndex, s32 unusedPacked, s32 unusedHighHalf) {
    u8 sync;

    D_800DD228 = D_800903F4;
    D_800DD220 = D_800DCE40;
    D_800DCE40 += 0x80;
    sync = 1;
    if (D_800DCE40 >= 0x500) {
        D_800DCE40 = 0;
    }
    D_800DD224 = 1;
    commands = (Gfx *)func_15094F70((s32)commands, (structC1D70Source *)D_800DD228,
                                  D_800DD220, D_800DD230, 0, 0, 0, D_800DD224, 3);
    return func_15142FBC(commands, D_800D2C9C | 0x80000 | 0x20 | 0x80 | 0x400 | 0x2800,
                         D_800A4AC8[6] | D_800A4AC8[7], &sync);
}
