#include <ultra64.h>
#include "structs.h"

extern struct127 D_800CC2D0[];
extern u8 D_800BE616;

void func_15190518(u8 *);
void *func_1518F51C(void *, u8, s16, s8, s8, s8, u8, s32, u8, s32);
void *memcpy(void *, const void *, u32);

typedef struct {
    s32 value;
    s32 count;
    struct127 *source;
} PresetPayload1C1150;

/* Notify the target before selecting its preset and optional source payload. */
void func_15194FF4(struct127 *source, struct127 *target, u8 attach) {
    u8 *created;
    PresetPayload1C1150 payload;

    func_15190518((u8 *)target);
    switch (target->id) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 17:
        case 20:
        case 22:
        case 59:
        case 80:
        case 83:
        case 88:
        case 90:
        case 95:
        case 112:
        case 116:
        case 117:
        case 122:
        case 128:
        case 135:
        case 136:
        case 144:
        case 150:
        case 152:
        case 153:
        case 156:
        case 157:
        case 159:
        case 160:
        case 176:
        case 177:
        case 178:
        case 180:
            if (D_800BE616 != 0) {
                payload.value = 125;
                payload.count = 5;
                if (source->id == 255 && source->unk124 != 0) {
                    payload.source = &D_800CC2D0[source->unk124 - 1];
                } else {
                    payload.source = source;
                }
                created = func_1518F51C(target, 0, 250, attach ? 0 : -1,
                                        attach ? 0 : -1, 8, attach ? 1 : 0,
                                        attach ? sizeof(payload) : 0, 255, 1);
                if (created != NULL && attach) {
                    memcpy(created + 0x90, &payload, sizeof(payload));
                    if (target->unk31C != NULL) {
                        ((u8 *)target->unk31C)[0x1AC] = 1;
                        /* IDO reloads ra in the exit branch delay slot. */
                        goto attached;
attached:
                        return;
                    }
                }
            } else {
                func_1518F51C(target, 0, 300, -1, -1, 8, 0, 0, 255, 1);
            }
            break;
    }
}
