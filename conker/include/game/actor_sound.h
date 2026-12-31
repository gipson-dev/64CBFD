#ifndef CONKER_GAME_ACTOR_SOUND_H
#define CONKER_GAME_ACTOR_SOUND_H

#include <ultra64.h>

/* Camera actors use the direct sound path. Other actors supply a world position. */
u16 func_10010FFC(u16 handle, s32 soundId, u16 volume, s16 pitch, u8 effect, void *object);

#endif
