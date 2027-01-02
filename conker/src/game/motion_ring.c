#include <ultra64.h>

extern f32 D_800BE9A4;
typedef struct { s32 a, b, c; } ThreeWord1FA770;
extern f32 D_800AAFC0, D_800AAFC4;
typedef struct { f32 retained00, position, retained08, velocity; u8 retained10[12]; } MotionRingEntry151CD674;
typedef struct { u8 retained00[0x44]; f32 threshold; } MotionRingLimit151CD674;
typedef struct {
    u8 retained00[0x10]; ThreeWord1FA770 source; u8 retained1C[2]; u16 flags;
    u8 retained20[5]; u8 capacity; u8 retained26[6]; s8 count, current, end;
    u8 retained2F[0x25]; ThreeWord1FA770 output; u8 retained60[0x34];
    MotionRingEntry151CD674 *entries; MotionRingLimit151CD674 *limit;
} MotionRingOwner151CD674;

/* IDO places this literal pair at 0x800AAFC0. Native builds use the mapped data. */
#if defined(__sgi) && !defined(__GNUC__)
#define MOTION_ACCEL (-0.255000025f)
#define MOTION_HALF_ACCEL (-0.1275000125f)
#else
#define MOTION_ACCEL D_800AAFC0
#define MOTION_HALF_ACCEL D_800AAFC4
#endif

/* Integrate ring entries, retire those below the limit, and publish position. */
s32 func_151CD674(MotionRingOwner151CD674 *owner) {
    MotionRingLimit151CD674 *limit = owner->limit;
    MotionRingEntry151CD674 *entries = owner->entries, *entry;
    s32 index;
    if (owner->count < 2 && (owner->flags & 8)) return 0;
    index = owner->end;
    while (index != owner->current) {
        index--;
        if (index < 0) index = owner->capacity - 1;
        entry = &entries[index];
        entry->position += entry->velocity * D_800BE9A4 + MOTION_HALF_ACCEL * (D_800BE9A4 * D_800BE9A4);
        entry->velocity += MOTION_ACCEL * D_800BE9A4;
        if (entry->position < limit->threshold) {
            while (index != owner->current) {
                owner->current++;
                if (owner->current == owner->capacity) {
                    owner->current = 0;
                }
                owner->count--;
            }
            entries[owner->current].position = limit->threshold;
        }
    }
    owner->output = owner->source;
    return 1;
}
#undef MOTION_ACCEL
#undef MOTION_HALF_ACCEL
