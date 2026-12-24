#ifndef GAME_EVENT_PAYLOAD_H
#define GAME_EVENT_PAYLOAD_H

#include <ultra64.h>

typedef struct EventPayload113D60 {
    f32 field00;
    f32 field04;
    f32 field08;
} EventPayload113D60;

typedef struct WorldPosition113D60 {
    f32 x;
    f32 y;
    f32 z;
} WorldPosition113D60;

typedef struct EventPositionPayload113D60 {
    WorldPosition113D60 position;
    EventPayload113D60 parameters;
} EventPositionPayload113D60;

#endif
