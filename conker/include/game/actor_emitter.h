#ifndef GAME_ACTOR_EMITTER_H
#define GAME_ACTOR_EMITTER_H

#include <ultra64.h>

/* The factory consumes all 124 bytes, including the untouched reserved bytes. */
typedef struct {
    f32 field00, field04, field08, field0C;
    f32 rotation[3], scale[3], position[3], velocity[3];
    f32 field40, field44, field48, field4C;
    u32 flags;
    s16 duration;
    u16 resource;
    u8 field58, retained59[3];
    u32 field5C;
    u8 field60, field61, field62, field63, field64, field65, field66, field67, field68;
    s8 field69;
    u8 field6A, retained6B;
    void *owner;
    u8 field70, retained71;
    s16 field72, field74;
    u8 retained76[2];
    u32 field78;
} ActorEmitterDescriptorE8C10;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
f32 func_151423D8(u8);
void *func_15132A4C(void *, s32, s32, s32, u8, s32);

#endif
