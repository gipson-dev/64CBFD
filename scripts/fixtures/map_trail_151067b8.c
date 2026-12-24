/* Experimental renderer for scripts/verify-151067b8-trail.py.
 * The first point looks ahead. Later points look back, so the two
 * outer vertices swap signs to keep the strip winding consistent. */
extern u8 D_80090D70[];
extern u32 D_800A4AC8[][2], D_800D2C9C;
extern f32 D_800A2418, D_800A241C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
Gfx *func_15142E24(Gfx *, u8 *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);
f32 sqrtf(f32);

#define TRAIL_SIDE(other, threshold) { \
    tangent.x = (other).x - point->x; \
    tangent.y = (other).y - point->y; \
    tangent.z = (other).z - point->z; \
    sight.x = point->x - eye[0]; \
    sight.y = point->y - eye[1]; \
    sight.z = point->z - eye[2]; \
    side.x = tangent.y * sight.z - sight.y * tangent.z; \
    side.y = tangent.z * sight.x - sight.z * tangent.x; \
    side.z = tangent.x * sight.y - sight.x * tangent.y; \
    lengthSq = side.x * side.x + side.y * side.y + side.z * side.z; \
    if (lengthSq > (threshold)) { \
        lengthSq = record->packet.spread / sqrtf(lengthSq); \
        offset.x = side.x * lengthSq; \
        offset.y = side.y * lengthSq; \
        offset.z = side.z * lengthSq; \
    } else { \
        offset.x = offset.y = offset.z = 0.0f; \
    } \
}

#define TRAIL_VERTEX(x, y, z, u) { \
    cursor->v.ob[0] = (x); \
    cursor->v.ob[1] = (y); \
    cursor->v.ob[2] = (z); \
    cursor->v.tc[0] = (u); \
    cursor->v.tc[1] = 0; \
    cursor++; \
}

/* Join each pair of samples with two camera-facing strips. */
Gfx *func_151067B8(Gfx *dl, u8 *raw, s16 view) {
    MapTrailRecord133190 *record = (MapTrailRecord133190 *)raw;
    f32 *eye;
    Vtx *cursor;
    MapTrailPoint tangent, sight, side;
    f32 lengthSq;
    u8 sync;
    MapTrailPoint *point;
    s32 i;
    MapTrailPoint previous, offset;

    func_151D5D60(record->scratch, view, record->segmentBytes, &cursor, NULL);
    if (cursor == NULL) return dl;
    eye = func_15144B34(view);
    sync = 1;
    point = (MapTrailPoint *)func_151061EC(raw);
    dl = func_15142E24(dl, D_80090D70, 0, 0, 0, 0, 0x2C, 0, NULL, &sync, 3);
    dl = func_15142C10(dl, record->packet.red, record->packet.green, record->packet.blue, record->packet.alpha, &sync);
    dl = func_15142B7C(dl, 0x200005, 0x1F0600);
    dl = func_1513F4E4(dl, 0x44, &sync);
    dl = func_15142FBC(dl, D_800D2C9C | 0x80000 | 0x2CA0, D_800A4AC8[1][1] | D_800A4AC8[1][0], &sync);

    TRAIL_SIDE(point[1], D_800A2418);
    TRAIL_VERTEX(point->x + offset.x, point->y + offset.y, point->z + offset.z, 0);
    TRAIL_VERTEX(point->x, point->y, point->z, 512);
    TRAIL_VERTEX(point->x - offset.x, point->y - offset.y, point->z - offset.z, 1024);
    previous = *point++;
    for (i = 1; i < record->packet.pieces + 2; i++) {
        TRAIL_SIDE(previous, D_800A241C);
        TRAIL_VERTEX(point->x - offset.x, point->y - offset.y, point->z - offset.z, 0);
        TRAIL_VERTEX(point->x, point->y, point->z, 512);
        TRAIL_VERTEX(point->x + offset.x, point->y + offset.y, point->z + offset.z, 1024);
        gSPVertex(dl++, cursor - 6, 6, 0);
        gSP1Triangle(dl++, 0, 1, 3, 0);
        gSP1Triangle(dl++, 1, 4, 3, 0);
        gSP1Triangle(dl++, 1, 2, 5, 0);
        gSP1Triangle(dl++, 1, 5, 4, 0);
        previous = *point++;
    }
    return dl;
}

#undef TRAIL_VERTEX
#undef TRAIL_SIDE
