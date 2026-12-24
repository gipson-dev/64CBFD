/* Build four positions on the supplied basis or project each corner onto the slope. */
s32 func_1513E2AC(s32 record, s32 indirect, s32 packed, f32 x, f32 y, f32 z,
                  f32 width, f32 depth, s32 angle) {
    Vtx *cursor;
    f32 square, *point;
    f32 reserved[2]; /* Preserve the 0x110 frame and the two basis output slots. */
    f32 sine, cosine;
    f32 a, b;
    struct17 first, second;
    struct17 along;
    f32 acrossX;
    f32 slopeX, slopeZ;
    s16 i;
    f32 corner[4][2];
    f32 dx, dz, riseX, riseZ, factorX, factorZ;

    f32 acrossY, acrossZ;
    Vtx *vertices;

    cursor = vertices = (Vtx *)((u8 *)record + 0x40);
    sine = func_151423D8(angle - 64);
    cosine = func_151423D8(angle);
    if (packed) {
        if (!func_15144E80((s16 *)packed, &first, &second, NULL)) return 0;
        /* Retail normalizes in place and ignores both return values. */
        func_15145128(&first, &first, NULL, NULL);
        func_15145128(&second, &second, NULL, NULL);
        a = width * cosine;
        b = width * sine;
        along.unk0 = a * first.unk0 + b * second.unk0;
        along.unk4 = a * first.unk4 + b * second.unk4;
        along.unk8 = a * first.unk8 + b * second.unk8;
        a = -depth * sine;
        b = depth * cosine;
        acrossX = a * first.unk0 + b * second.unk0;
        acrossY = a * first.unk4 + b * second.unk4;
        acrossZ = a * first.unk8 + b * second.unk8;
        vertices[0].v.ob[0] = (s32)(x - along.unk0 + acrossX);
        vertices[0].v.ob[1] = (s32)(y - along.unk4 + acrossY);
        vertices[0].v.ob[2] = (s32)(z - along.unk8 + acrossZ);
        vertices[1].v.ob[0] = (s32)(x + along.unk0 + acrossX);
        vertices[1].v.ob[1] = (s32)(y + along.unk4 + acrossY);
        vertices[1].v.ob[2] = (s32)(z + along.unk8 + acrossZ);
        vertices[2].v.ob[0] = (s32)(x + along.unk0 - acrossX);
        vertices[2].v.ob[1] = (s32)(y + along.unk4 - acrossY);
        vertices[2].v.ob[2] = (s32)(z + along.unk8 - acrossZ);
        vertices[3].v.ob[0] = (s32)(x - along.unk0 - acrossX);
        vertices[3].v.ob[1] = (s32)(y - along.unk4 - acrossY);
        vertices[3].v.ob[2] = (s32)(z - along.unk8 - acrossZ);
        return 1;
    } else {
        /* All three known wrappers pass zero for indirect. Preserve the slope path. */
        if (!func_1510E388((void *)indirect, (void *)packed, &slopeX, &slopeZ)) return 0;
        corner[0][0] = width * cosine - depth * sine;
        corner[0][1] = depth * cosine + width * sine;
        corner[1][0] = -(width * cosine) - depth * sine;
        corner[1][1] = depth * cosine - width * sine;
        corner[2][0] = -(width * cosine) + depth * sine;
        corner[2][1] = -(depth * cosine) - width * sine;
        corner[3][0] = width * cosine + depth * sine;
        corner[3][1] = -(depth * cosine) + width * sine;
        for (i = 0; i < 4; cursor++) {
            point = corner[i++];
            dx = point[0];
            dz = point[1];
            riseZ = dz * slopeZ;
            square = dz * dz;
            if (dx) {
                riseX = dx * slopeX;
                factorX = fabsf(dx) / sqrtf(dx * dx + riseX * riseX);
            } else {
                riseX = 0.0f;
                factorX = 0.0f;
            }
            if (dz) {
                factorZ = fabsf(dz) / sqrtf(square + riseZ * riseZ);
            } else {
                riseZ = 0.0f;
                factorZ = 0.0f;
            }
            cursor->v.ob[0] = (s32)(dx * factorX + x);
            cursor->v.ob[1] = (s32)(factorX * riseX + y + factorZ * riseZ + 0.5f);
            cursor->v.ob[2] = (s32)(point[1] * factorZ + z);
        }
    }
    return 1;
}
