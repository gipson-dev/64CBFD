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

typedef struct ExtendedEventPositionPayload113D60 {
    EventPositionPayload113D60 payload;
    f32 field18;
    u8 reserved1C[0x14];
    s32 field30;
    u8 field34;
    u8 field35;
    u8 reserved36[2];
    s32 field38;
} ExtendedEventPositionPayload113D60;

typedef struct EventWeightNode113D60 {
    void *descriptor;
    s32 field04;
    f32 weight;
    struct EventWeightNode113D60 *next;
} EventWeightNode113D60;

#endif
