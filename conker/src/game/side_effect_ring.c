#include "game/side_effect_ring.h"
#include <math.h>

f32 fabsf(f32);
#pragma intrinsic (fabsf)
extern s32 D_800BE9E4;
extern f32 D_800BE9A4;
s32 func_15045800(f32 *, u16, f32, void *);

/* Advance side-effect ring entries, retire expired spans and publish the head position. */
s32 func_1519F4F0(SideEffect1519F4F0 *effect) {
    SidePayload1519F1C8 *packet = effect->payload;
    SideEntry1519F4F0 *entries = effect->entries;
    SideEntry1519F4F0 *entry;
    s32 cursor;
    s32 expired;
    f32 position[3];

    if (effect->count < 2 && (packet->kind & 1)) return 0;
    cursor = effect->tail;
    if (cursor != effect->head) {
        do {
            cursor--;
            if (cursor < 0) cursor = effect->capacity - 1;
            expired = 0;
            entry = &entries[cursor];
            entry->lifetime = (u32)entry->lifetime - (u32)D_800BE9E4;
            if (entry->lifetime < 0) expired = 1;
            entry->light = 255;
            if (entry->delay > 0) entry->delay = (u32)entry->delay - (u32)D_800BE9E4;
            else entry->alpha = (u32)entry->alpha - (u32)packet->height * (u32)D_800BE9E4;
            entry->phase += packet->limit * D_800BE9A4;
            entry->x += entry->velocityX * D_800BE9A4;
            /* Finish the Z write before sampling X for the floor query. */
            *(volatile f32 *)&entry->z += entry->velocityZ * D_800BE9A4;
            position[0] = *(volatile f32 *)&entry->x;
            position[1] = entry->height + 30.0f;
            position[2] = entry->z;
            if (20000.0f < fabsf(position[0]) || 20000.0f < fabsf(position[2])) expired = 1;
            else if (func_15045800(position, 0, entry->height - 30.0f, &effect->floor)) entry->height = effect->floor.height;
            else expired = 1;
            if (entry->alpha < 0) expired = 1;
            if (expired) {
                while (cursor != effect->head) {
                    effect->head++;
                    if (effect->head == effect->capacity) effect->head = 0;
                    effect->count--;
                }
                entries[effect->head].alpha = 0;
            }
        } while (cursor != effect->head);
    }
    packet->zero46 = (u32)packet->zero46 + (u32)packet->count * (u32)D_800BE9E4;
    if (effect->count > 0) {
        effect->position[0] = entries[effect->head].x;
        effect->position[1] = entries[effect->head].height;
        effect->position[2] = entries[effect->head].z;
    } else {
        effect->position[0] = 0.0f;
        effect->position[1] = 0.0f;
        effect->position[2] = 0.0f;
    }
    return 1;
}
