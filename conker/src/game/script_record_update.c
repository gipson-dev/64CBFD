#include <ultra64.h>

u8 *func_151149AC(u8);

typedef struct {
    s32 primary;
    s32 secondary;
    s32 mode;
} ScriptRecordPreset;
extern ScriptRecordPreset D_80088C90[];
s32 func_15086D48(s32);
s32 func_15086CBC(s32, f32 *, f32 *, f32 *);
/* The retail callee takes the record. Its result is ignored here. */
void func_150E4928(u8 *);
void func_15173C90(s32, s32, s32);

/* Script table D_800884D4, type 3. The return value is command-specific.
 * Integer triples skip INT_MAX. Fixed-point triples compare after conversion. */
s32 func_1509E900(s32 id, s32 command, s32 *args) {
    u8 *record;
    f32 x;
    f32 y;
    f32 z;
    s32 index;
    f32 unchanged;
    f32 scale;

    record = func_151149AC(id);
    if (record == NULL) {
        return 0;
    }
    switch (command) {
        case 0:
            record[0x6E] = 0;
            if (*(s32 *)(record + 0x38) != 0) {
                record[0x6F] |= 0xF;
            }
            return 1;
        case 1:
            record[0x6E] = 1;
            return 1;
        case 2:
            if (args[2] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x10) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x12) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x14) = args[4];
            }
            return 1;
        case 12:
            index = func_15086D48(args[2]);
            if (index != -1) {
                /* A missing key returns 255. Retail can consume the prior
                 * stack values if the coordinate lookup writes nothing.
                 * Native builds leave the coordinates unchanged on failure. */
#ifdef __GNUC__
                if (!func_15086CBC(index, &x, &y, &z)) {
                    return 1;
                }
#else
                func_15086CBC(index, &x, &y, &z);
#endif
                *(s16 *)(record + 0x10) = (s32)x;
                *(s16 *)(record + 0x12) = args[3] + (u32)(s16)y;
                *(s16 *)(record + 0x14) = (s32)z;
            }
            return 1;
        case 3:
            unchanged = (f32)0x78000000;
            scale = 65536.0f;
            if ((f32)args[2] != unchanged) {
#if defined(__sgi) && !defined(__GNUC__)
                /* Keep the scale load in the sentinel branch delay slot. */
writeFixedX:
#endif
                *(f32 *)(record + 0x7C) = (f32)args[2] / scale;
            }
            if ((f32)args[3] != unchanged) {
                *(f32 *)(record + 0x80) = (f32)args[3] / scale;
            }
            if ((f32)args[4] != unchanged) {
                *(f32 *)(record + 0x84) = (f32)args[4] / scale;
            }
            return 1;
        case 4:
            if (args[2] != 0x7FFFFFFF) {
                *(s32 *)(record + 0x7C) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(s32 *)(record + 0x80) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(s32 *)(record + 0x84) = args[4];
            }
            return 1;
        case 5:
            *(s32 *)(record + 0x3C) = args[2];
            return 1;
        case 6:
            record[0x73] &= ~3;
            record[0x73] |= args[2] & 3;
            return 1;
        case 7:
            if (args[2]) {
                record[0x73] |= 4;
            } else {
                record[0x73] &= ~4;
            }
            return 1;
        case 8:
            *(u32 *)(record + 0x3C) &= 0xFFFF;
            *(u32 *)(record + 0x3C) |= (u32)args[2] << 16;
            *(s32 *)(record + 0x7C) = args[3];
            return 1;
        case 9:
            func_150E4928(record);
            return 0;
        case 10:
            *(s32 *)(record + 0x38) = D_80088C90[args[2]].primary;
            *(s32 *)(record + 0x78) = D_80088C90[args[2]].secondary;
            record[0x92] = D_80088C90[args[2]].mode;
            break;
        case 11:
            func_15173C90(args[2], args[3], record[0x72]);
            return 0;
        case 13:
            record[0x4F] = (record[0x4F] & ~args[3]) | args[2];
            break;
        case 14:
            if (args[2] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x5A) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x5C) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(s16 *)(record + 0x5E) = args[4];
            }
            break;
        case 15:
            if (args[2] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x60) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x64) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x68) = args[4];
            }
            break;
        case 16:
            if (args[2] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x00) = args[2];
            }
            if (args[3] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x04) = args[3];
            }
            if (args[4] != 0x7FFFFFFF) {
                *(f32 *)(record + 0x08) = args[4];
            }
            break;
        case 17:
            *(s16 *)(record + 0x88) = args[2];
            break;
        case 18:
            record[0x8A] = args[2];
            break;
    }
    return 0;
}
