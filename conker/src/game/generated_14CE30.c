#include <ultra64.h>

/* Frame-local record-mode registry and propagation. */

extern s32 D_800DBFC0;

void func_1511F980(void) {
    D_800DBFC0 = 0;
}

typedef struct {
    u8 *record;
    s32 category;
} RecordModeRegistration1511F990;

extern RecordModeRegistration1511F990 D_800DBFC8[];
extern u8 *D_800CC5EC;

/* Register this record once, then propagate its staged transition to peers. */
void func_1511F990(u8 *record, s32 action) {
    s32 category;
    s32 flags;
    s32 mode;
    s32 shared;
    s32 inserted;
    s32 index;
    s32 count;
    s32 other;
    s32 otherMode;
    u8 *peer;

    category = (s8)(*(s32 *)(record + 0x3C) >> 16);
    flags = record[0x73];
    count = D_800DBFC0;
    inserted = 0;
    mode = flags & 3;
    shared = flags & 4;
    for (index = 0; index < count; index++) {
        if (D_800DBFC8[index].record == record) {
            break;
        }
    }
    if (index == count) {
        if (index >= 4) {
            return;
        }
        D_800DBFC8[index].record = record;
        D_800DBFC8[index].category = category;
        D_800DBFC0 = (s32)((u32)count + 1);
        inserted = 1;
    }
    if (category >= 0) {
        if (inserted != 0) {
            if (category == D_800CC5EC[0x11B]) {
                if (action == 0) {
                    if (mode != 0 && mode != 1) {
                        mode = 1;
                    }
                    *(f32 *)(record + 4) = (f32)((s32)((u32)*(s32 *)(record + 0x3C) << 22) >> 22);
                } else if (action == 1) {
                    mode = 3;
                } else if (action == 2) {
                    mode = 2;
                } else if (action == 3) {
                    /* Action 3 promotes unshared low modes and demotes shared high modes. */
                    if (mode != 0 && mode != 1) {
                        if (shared != 0) {
                            mode = 1;
                        }
                    } else if (shared == 0) {
                        mode = 3;
                    }
                    *(f32 *)(record + 4) = (f32)((s32)((u32)*(s32 *)(record + 0x3C) << 22) >> 22);
                }
            } else if (action == 0 || action == 2 || action == 3) {
                if (action != 3 || shared != 0) {
                    mode = 0;
                } else {
                    mode = 3;
                }
            }
        } else if (mode == 1 || mode == 2) {
            /* The read-only lookup leaves the captured count valid here. */
            for (other = 0; other < count; other++) {
                if (other != index && D_800DBFC8[other].category == category) {
                    if (shared != 0 || (D_800DBFC8[other].record[0x73] & 4) == 0) {
                        peer = D_800DBFC8[other].record;
                        flags = peer[0x73];
                        otherMode = flags & 3;
                        if (otherMode == 3 && mode == 2) {
                            continue;
                        }
                        if (otherMode == 0 && mode == 1) {
                            continue;
                        }
                        peer[0x73] &= 0xFC;
                        /* A peer write can change the table or count through an alias. */
                        D_800DBFC8[other].record[0x73] |= mode;
                        count = D_800DBFC0;
                    }
                }
            }
        }
    }
    record[0x73] &= 0xFC;
    record[0x73] |= mode;
}
