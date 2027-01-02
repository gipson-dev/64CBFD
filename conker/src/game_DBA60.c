#include <ultra64.h>
s32 func_1509BE40(s32, ...);

#include "functions.h"
#include "variables.h"

/* Generated placeholder declarations. */
void func_150AEB9C(u8 *);
/* End generated placeholder declarations. */

void func_150AE5B0(struct108 *arg0) {
    if ((D_800D2E4C->unk4 & 0x80) == 0) {
        if (func_1509BE40(0, 0x2000, 0xBB) != -1) {
            if (func_15123934(arg0, arg0->unk2C, 0, arg0->unk134, 8) != 0) {
                arg0->unk84 |= 0x1000000;
                func_151254F4(arg0, D_800CC335 - 1);
            }
        } else if (func_151239CC(arg0, 8) != 0) {
            func_151254F4(arg0, 0);
        }
    }
    arg0->unk84 &= -0x4001;
    if ((D_800D2E4C->unk1 & 4) == 0) {
        if (func_1509BE40(1, 0x2000, 0x95, func_1509BE40(0, 0x2014, 0xB7) | 0x2000) != 0) {
            arg0->unk84 |= 0x1000000;
            if (((arg0->unk2C & 1) != 0) && (func_15123934(arg0, arg0->unk2C, 0, arg0->unk134, 0) != 0)) {
                arg0->unk1B4 = 3;
                arg0->unk84 &= -5;
                func_15124B18(arg0);
            }
        } else if (func_151239CC(arg0, 0) != 0) {
            func_15124B18(arg0);
            arg0->unk84 &= 0xFEFFFFFF;
        }
    }
    if (func_1509BE40(1, 0x4082, 6, 0x9000) != 0) {
        arg0->unk84 |= 0x10000;
    } else {
        arg0->unk84 &= 0xFFFEFFFF;
    }
}


typedef struct {
    vertex position;
    s16 lifetime, field0E;
    s32 active;
    u8 reserved14, count, reserved16[6];
} BurstRequest;

typedef struct {
    f32 field00;
    vertex velocity;
    f32 field10, field14;
    u8 field18, kind, alpha, field1B;
    u8 reserved1C[4];
} BurstPayload;

typedef struct {
    s32 field00, field04, field08, field0C, field10, field14, field18;
    u8 field1C, field1D, reserved1E[2];
} BurstRender;

u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32,
                    s32, s32, s32, void *, s32, u8, s32);

typedef struct {
    u8 *texture;
    u32 renderSettings;
    s32 orientation;
    s16 phase, speed;
    s16 x, y, z;
    s16 velocityX, velocityZ;
    s16 retained1A;
    u8 fractionX, fractionZ, fractionY;
    s8 callbackIndex;
    s16 velocityY, accelerationY;
    s16 width, height, remaining;
    s8 fadeStep;
    u8 retained2B;
    u8 red, green, blue, alpha;
    u8 environmentRed, environmentGreen, environmentBlue;
    u8 unidentified33;
    u16 flags;
    u8 unidentified36[2];
} BurstPacket;

typedef struct {
    struct127 *actor;
    u8 identity, joint;
} BurstAttachment;

extern u8 *D_8008CB14;
void func_15142314(void *, s32, vertex *);
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

/* Emit a spray from a live actor joint and finish with a white particle. */
void func_150AE790(u8 *owner) {
    BurstAttachment *attachment;
    BurstRequest request;
    BurstPayload payload;
    s32 count;
    BurstRender render;
    u8 yaw, pitch;
    f32 yawSin, yawCos, pitchSin, pitchCos;
    f32 speed;
    BurstPacket packet;
    f32 horizontal, divisor, extent;

    attachment = (BurstAttachment *)(owner + 0x28);
    if (!attachment->actor || !*(u32 *)attachment->actor || !attachment->actor->unk1D4 ||
        attachment->identity != *((u8 *)attachment->actor + 0x3B)) {
        return;
    }
    func_15142314(attachment->actor->unk1D4, attachment->joint, &request.position);
    request.active = 1;
    request.field0E = 1;
    payload.kind = 0;
    /* Bits 5 and 6 select one of four opacity levels. */
    payload.alpha = 255 - ((((u32)attachment->actor->unk184 >> 5) & 3) << 6);
    payload.field14 = attachment->actor->unk180;
    payload.field18 = 8;
    payload.field1B = 255;
    count = (u32)func_150ADA20() % 9U + 12;
    render.field00 = 0;
    render.field04 = 1;
    render.field08 = 0x160600;
    render.field0C = 3;
    render.field10 = 16;
    render.field14 = 128;
    render.field18 = 32;
    render.field1C = 0;
    render.field1D = 9;
    while (count != 0) {
        yaw = func_150ADA20() & 255;
        pitch = (u32)func_150ADA20() % 51U;
        yawSin = func_151423D8(yaw);
        yawCos = func_151423D8(yaw - 64);
        pitchSin = func_151423D8(pitch);
        pitchCos = func_151423D8(pitch - 64);
        speed = func_150ADA68() * 0.5f + 18.8f;
        request.count = 4;
        request.lifetime = (func_150ADA20() & 15) + 35;
        payload.field00 = func_150ADA68() * 2.3f + 2.9f;
        payload.field10 = func_150ADA68() * 0.1f + 0.7f;
        horizontal = speed * pitchSin;
        payload.velocity.x = horizontal * yawCos;
        payload.velocity.y = -speed * pitchCos;
        payload.velocity.z = horizontal * yawSin;
        func_15147DA0(&request, &payload, 0, 1, 2, 0, 0, 0, 0, 0, 0,
                      &render, 0, owner[12], owner[1]);
        count--;
    }

    divisor = func_150ADA68() + 2.5f;
    extent = func_150ADA68() * 200.0f + 600.0f;
    packet.width = packet.height = 0;
    packet.red = 255;
    packet.green = 255;
    packet.blue = 255;
    packet.environmentRed = 0;
    packet.environmentGreen = 0;
    packet.environmentBlue = 0;
    packet.retained1A = (s32)extent;
    packet.remaining = 100;
    packet.alpha = 255;
    packet.fadeStep = 0;
    packet.phase = 0;
    packet.speed = 0;
    packet.fractionX = 0;
    packet.fractionY = 0;
    packet.fractionZ = 0;
    packet.velocityX = 0;
    packet.velocityZ = 0;
    packet.velocityY = packet.accelerationY = 0;
    packet.callbackIndex = 11;
    packet.flags = 0;
    packet.renderSettings = (s32)(extent / divisor);
    packet.retained2B = 0;
    packet.orientation = 0;
    packet.texture = D_8008CB14;
    packet.x = (s32)request.position.x;
    packet.y = (s32)request.position.y;
    packet.z = (s32)request.position.z;
    func_15167D84(&packet, 0, 0, -1, owner[12], owner[1]);
}
typedef struct { u8 kind; u8 pad; s16 lifetime; } ChecksumRecordEntry;
extern s32 D_800886E0;
extern ChecksumRecordEntry *D_800886E4;
extern u32 D_15001B08[];
extern void func_15001A08(void);
/* Check the code window, then create a record for each configured entry. */
void func_150AEB9C(u8 *owner) {
    u32 checksum;
    u32 *cursor;
    s32 i;
    ChecksumRecordEntry *entry;
    u8 *record;
    if (owner != 0) {
        checksum = 0;
        cursor = (u32 *)func_15001A08;
        while ((u32)cursor < (u32)D_15001B08) {
            checksum = (checksum ^ *cursor++) << 1;
        }
        if (checksum != 0xB4E42D60U) {
            *(u32 *)(D_800DCE50 + 0x8C) = 0;
            *(u32 *)(D_800DCE50 + 0x22C) = 0;
        }
        for (i = 0; i < D_800886E0; i++) {
            entry = &D_800886E4[i];
            record = (u8 *)func_151491F4(entry->lifetime, 0, -1, 1, 0x27, 8, 0xff, 0);
            if (record == 0) break;
            *(u8 **)(record + 0x28) = owner;
            record[0x2C] = owner[0x3B];
            record[0x2D] = D_800886E4[i].kind;
        }
    }
}


void func_150AECCC(struct42 *arg0) {
    arg0->unk96 = arg0->unk96 + (arg0->unk94 * D_800BE9E4);
    if (arg0->unk96 >= 0x1401) {
        arg0->unk96 = 0x1400;
    }
    arg0->unk9E = arg0->unk9E - ((s32) arg0->unk96 >> 8);
    arg0->unkA4 = arg0->unkA4 + D_800BE9E4;
    if (arg0->unkA4 >= 0x1A) {
        arg0->unkA4 = 0x19;
    }
}

void func_150AED4C(struct114 *arg0) {
    arg0->unk34 += arg0->unk14 * D_800BE9E4;
    if (arg0->unk2A < arg0->unk34) {
        arg0->unk3A = 70;
        arg0->unk34 = arg0->unk2A;
    }
    arg0->unk36 = arg0->unk34;
}

// NON-MATCHING: ported from ects_proto (ECTS ROM build), not yet byte-verified for us
s32 func_150AED9C(struct202 *arg0) {
    u8 *p;
    s32 val;

    p = (u8 *) arg0->unk98;
    val = arg0->unk1C * 8;
    if (val >= 0x100) {
        val = 0xFF;
    }
    p[0x1B] = val;
    if ((u8) val < 0) {
        return 0;
    }
    return 1;
}

s32 func_150AEDD8(struct202 *arg0) {
    if (arg0->unk1C < 0x20) {
        arg0->unk28 = arg0->unk1C * 8;
    }
    return 1;
}

/* Only the inline link's identity word and saved key are exposed. */
typedef struct {
    s32 value;
    u8 key;
} InlineOwnerIdentityDBA60;

/* Retarget the inline owner link, or release the owner for a matching event. */
void func_150AEDF8(struct260 *record, s32 eventAddress, u8 command) {
    u8 *owner = (u8 *)record;
    InlineOwnerIdentityDBA60 *state = (InlineOwnerIdentityDBA60 *)(owner + 0x28);
    u8 *event = (u8 *)eventAddress;
    /* Reuse the command slot for the first ID and the current ID for the XOR test. */
    s32 commandOrIdentity = command;

    if (command == 0x2D) {
        s32 currentIdentity = state->value;
        commandOrIdentity = *(s32 *)event;
        if (commandOrIdentity == currentIdentity) {
            state->value = *(s32 *)(event + 4);
            state->key = event[9];
        } else if ((currentIdentity = *(s32 *)(event + 4) ^ currentIdentity) == 0) {
            state->value = commandOrIdentity;
            state->key = event[8];
        }
    } else if (commandOrIdentity == 0) {
        commandOrIdentity = *(s32 *)event;
        if (commandOrIdentity == state->value || state->key == event[4]) {
            func_1516972C((struct102 *)owner);
        }
    }
}
