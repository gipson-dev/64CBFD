#include <ultra64.h>

/* Script command and query callbacks for 0x34-byte records. */

typedef struct {
    s16 x, y, z;
    u8 pad06[10];
    f32 field10;
    u8 field14, pad15[2], field17;
    s32 field18, field1C, field20;
    u8 pad24[16];
} DispatchRecord150A03B0;
extern DispatchRecord150A03B0 *D_800D3098;
void func_150A2864(u32, s32);
void func_150A2940(u32, s32, s32);
void func_150A3444(s32, s16, s16, s16);
void func_150A3398(s32, u16, s32, s32, s32, s32);
void func_151C970C(s32, s32);
/* Dispatch the record's command while preserving each command's field widths. */
s32 func_150A03B0(u32 identity, u32 command, u32 *record) {
    switch (command) {
        case 0:
            func_150A2864(identity, 0);
            return 1;
        case 1:
            func_150A2864(identity, 1);
            return 1;
        case 2:
            func_150A2940(identity, record[2], record[3]);
            return 1;
        case 3:
            func_150A3444(identity, (s16)record[2], (s16)record[3], (s16)record[4]);
            break;
        case 4:
            func_150A3398(identity, (u16)record[2], record[3], record[4], record[5], record[6]);
            break;
        case 5:
            func_151C970C(record[2] == 999 ? 2 : (record[2] != 0 ? 0 : 1),
                          (s32)&D_800D3098[identity]);
            break;
    }
    return 0;
}

typedef struct {
    u32 id;
    u8 pad04[0x37];
    u8 type;
    u8 pad3C[0x103];
    u8 index;
    u8 pad140[0x1DC];
    u8 *state;
    u8 pad320[12];
} QueryActor;

extern QueryActor D_800CC2D0[];
extern u8 D_800C35EA;
extern s8 D_8008FD90;
extern s32 D_800D3840;
QueryActor *func_1505EEF4(u32);
s32 func_150A29C8(u32, u32);
s32 func_150A2D84(s32, s32);
s32 func_150A2EE4(s32, s32);
s32 func_150A2FA4(s32, s32);
s32 func_150A2CA4(s32);
void func_150A3330(s32, s32 *, s32 *, s32 *, s32 *);

/* D_80088498[3] queries a record, actor or view. Commands 6 and 13 require
 * actor (0x2000) or view (0x9000) tags. Retail leaves result uninitialized
 * for other tags. Command 13 also assumes the actor lookup succeeds. */
s32 func_150A04D8(s32 identity, s32 command, s32 *record) {
    switch (command) {
        case 6: {
            u32 target = record[2] & ~0xF000;
            u32 kind = record[2] & 0xF000;
            s32 result;
            QueryActor *actor;
            s32 unused;
            switch (kind) {
                case 0x2000:
                    actor = func_1505EEF4(target);
                    if (actor == NULL) return 0;
                    result = func_150A29C8(actor - D_800CC2D0, identity);
                    break;
                case 0x9000:
                    result = func_150A2D84(target, identity);
                    break;
            }
            return result == 0 ? 1 : 0;
        }
        case 8: {
            s32 a, b, active, d;
            func_150A3330(identity, &a, &b, &active, &d);
            if (active && D_800C35EA == 0) return 1;
            break;
        }
        case 9: {
            s32 a, b, active, d;
            func_150A3330(identity, &a, &b, &active, &d);
            if (active && D_800C35EA == 1) return 1;
            break;
        }
        case 10: {
            s32 x = D_800D3098[identity].x;
            s32 z = D_800D3098[identity].z;
            return ((u32)x << 16) | (z & 0xFFFF);
        }
        case 11:
        case 12: {
            QueryActor *actor = D_800CC2D0;
            s32 i;
            for (i = 0; i < 25; i++, actor++) {
                if (actor->id == record[2] && !func_150A29C8(i, identity)) {
                    if (command == 11) return actor->index | 0x2000;
                    return actor->type;
                }
            }
            return 0;
        }
        case 7:
            return D_800D3098[identity].field14;
        case 13: {
            u32 target = record[2] & ~0xF000;
            u32 kind = record[2] & 0xF000;
            s32 result;
            switch (kind) {
                case 0x2000:
                    result = func_150A2EE4(func_1505EEF4(target) - D_800CC2D0, identity);
                    break;
                case 0x9000:
                    result = func_150A2FA4(target, identity);
                    break;
            }
            return result;
        }
        case 14:
            return D_800D3098[identity].y;
        case 15:
            if (func_150A2CA4(identity) == -1) return 0;
            return 1;
        case 16: {
            s32 i;
            if (func_150A2CA4(identity) == -1) {
                for (i = 0; i < D_8008FD90; i++) {
                    if (!func_150A2D84(i, identity)) {
                        if (D_800D3840 == 2) return 1;
                        if (record[3]) {
                            if (D_800CC2D0[i].state[0x78] != 3 && !func_150A2D84(i, record[2] & ~0xF000)) return 1;
                        } else {
                            return 1;
                        }
                    }
                }
                return 0;
            }
            return 1;
        }
        case 17: {
            s32 field = record[2];
            if (field == 0) return D_800D3098[identity].field17;
            if (field == 1) return D_800D3098[identity].field18;
            if (field == 2) return D_800D3098[identity].field1C;
            if (field == 3) return D_800D3098[identity].field20;
            break;
        }
        case 18:
            return D_800D3098[identity].field10;
    }
    return 0;
}
