#include <ultra64.h>
#include <string.h>
#include "structs.h"
#include "game/oscillation.h"

extern f32 D_800BE9A4;
s32 func_150ADA20(void);
f32 func_150ADA68(void);
void *func_15130280(void *, u8, void *, s32, u8, s32);

typedef struct {
    f32 accumulator;
    OscillationVector15159890 position;
    f32 heightLimit, baseRate, randomRate;
    f32 centerBase, centerRange, scalarBase, scalarRange;
    f32 maximumHeight, heightScale;
    u8 minimumChannel, channelRange, color[3];
} PairedEmitter1515AB88;

/* Drain the accumulated rate into randomized paired oscillation records. */
void func_1515AB88(struct260 *record) {
    PairedEmitter1515AB88 *emitter = (PairedEmitter1515AB88 *)((u8 *)record + 0x28);

    emitter->accumulator += (emitter->baseRate + func_150ADA68() * emitter->randomRate) * D_800BE9A4;
    if (emitter->accumulator > 1.0f) {
        struct {
            OscillationPayload151596BC payload;
            PairedEmitterRequest1515AB88 request;
        } workspace;
        u8 *created;
        u32 firstOption, secondOption;

        workspace.payload.firstPhase = 0;
        workspace.payload.secondPhase = 0;
        workspace.payload.firstOffsetPhase = 0;
        workspace.payload.secondOffsetPhase = 0;
        workspace.payload.maximumHeight = emitter->maximumHeight;
        workspace.payload.heightScale = emitter->heightScale;
        workspace.payload.heightLimit = emitter->heightLimit;
        workspace.request.style = 0x2F;
        workspace.request.kind = 0x4403;
        workspace.request.flags = 0x200005;
        workspace.request.secondaryFlags = 0x9F0600;
        workspace.request.randomSize = 300;
        workspace.request.zero0C = 0;
        workspace.request.zero10 = 0;
        workspace.request.channel[4] = 255;
        workspace.request.channel[5] = 255;
        workspace.request.channel[6] = 255;
        workspace.request.channel[3] = 255;
        workspace.request.channel[0] = emitter->color[0];
        workspace.request.channel[1] = emitter->color[1];
        workspace.request.channel[2] = emitter->color[2];
        workspace.request.alpha = 255;
        workspace.request.position = emitter->position;
        workspace.request.velocity.x = 0.0f;
        workspace.request.velocity.y = 0.0f;
        workspace.request.velocity.z = 0.0f;
        workspace.request.duration = 1;
        workspace.request.count = 255;
        workspace.request.control22 = 1;
        workspace.request.intensity = 1.0f;
        workspace.request.variant0 = 6;
        workspace.request.variant1 = 9;
        workspace.request.variant2 = 4;
        workspace.request.variant3 = -1;
        workspace.request.variant4 = -1;
        workspace.request.variant5 = 0;
        workspace.request.zeroVector.x = 0.0f;
        workspace.request.zeroVector.y = 0.0f;
        workspace.request.zeroVector.z = 0.0f;
        do {
            workspace.payload.firstVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.secondVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.center = workspace.request.scale0 = workspace.request.scale1 = func_150ADA68() * emitter->centerRange + emitter->centerBase;
            workspace.payload.firstRadius = (func_150ADA68() * 0.25f + 0.150000006f) * workspace.payload.center;
            workspace.payload.secondRadius = (func_150ADA68() * 0.25f + 0.150000006f) * workspace.payload.center;
            workspace.payload.firstOffsetVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.secondOffsetVelocity = (u32)func_150ADA20() % 5U + 4;
            workspace.payload.firstOffsetRadius = (func_150ADA68() * 0.1000000015f + 0.07999999821f) * workspace.payload.center;
            workspace.payload.secondOffsetRadius = (func_150ADA68() * 0.1000000015f + 0.07999999821f) * workspace.payload.center;
            workspace.request.scalar = func_150ADA68() * emitter->scalarRange + emitter->scalarBase;
            workspace.request.channel[7] = (u32)func_150ADA20() % (emitter->channelRange + 1U) + emitter->minimumChannel;
            firstOption = (func_150ADA20() & 1) ? 0x40 : 0;
            secondOption = (func_150ADA20() & 1) ? 0x80 : 0;
            /* Keep the fixed option bits separate from the two random choices. */
            workspace.request.options = secondOption | 6 | firstOption | 0x1000 | 0x2000 | 0x4000 | 0x8000;
            created = func_15130280(&workspace.request, 2, 0, sizeof(workspace.payload), ((u8 *)record)[0xC], ((u8 *)record)[1]);
            if (created != 0) memcpy(created + 0xA8, &workspace.payload, sizeof(workspace.payload));
            emitter->accumulator -= 1.0f;
        } while (emitter->accumulator > 1.0f);
    }
}
