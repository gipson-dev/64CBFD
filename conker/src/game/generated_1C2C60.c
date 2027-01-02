#include <ultra64.h>
#include "structs.h"
#include <string.h>
extern s32 D_800B0E58[7762];
typedef struct {
    u8 retained00[0x08];
    s16 key;
    s16 width;
    s16 height;
    u16 scaledX;
    u16 scaledY;
    u8 retained12[0x02];
    u8 active;
    u8 retained15[0x03];
    s32 link;
    s16 primary[5];
    s16 secondary[5];
    u8 retained30[0x0C];
} PackedLayoutRecord15195984;


typedef struct {
    u8 pad0[0x1C];
    s16 timer;
    u8 pad1E[0xE];
    f32 value2C;
    f32 value30;
    u8 pad34[0x28];
    u8 value5C;
    u8 pad5D[0x107];
    f32 factor;
    s16 limit;
    s16 scale;
} Generated1C2C60Record;

typedef struct {
    u8 pad0[0x24];
    f32 factor;
    s16 limit;
    s16 scale;
} Generated1C2C60Params;

typedef struct {
    u8 retained00[0x34];
    f32 position[3];
    f32 endPoint[3];
    u8 retained4C[0xF4];
    f32 velocity[3];
    f32 endVelocity[3];
    f32 verticalAcceleration;
    f32 damping;
    f32 endDamping;
} DualDampedMotion15197AB4;
extern f32 D_800BE9A4;

/* Recovered C and remaining placeholders for assembly slice asm/1C2C60.s. */

void func_1519CDB0(u8 *actor, f32 spacingScale, s32 effect);

s32 func_15199980();
void func_100111C8(u16 arg0);
void func_1519C258();

extern f32 D_800A8AA4;
extern f32 D_800A8AAC;
extern f32 D_800A8AA8;
extern s32 D_800A8A40;
extern s32 D_800A8A48;
extern s32 D_800E08E0;
extern s32 D_800E08E4;
extern s32 D_800E08E8;
extern s32 D_800E08EC;
extern s32 D_800E08F0;
extern u8 D_800A8A9C[];
extern u8 *D_800E0900[];
extern s32 D_800BE9E4;
extern void (*D_8008F898[])(u8 *arg0);
extern void (*D_8008F88C[])(u8 *arg0);
extern s32 (*D_8008F8C0[])(u8 *arg0);
extern s32 (*D_8008F8B4[])(u8 *arg0);

s32 func_151957B0(s32 arg0, u8 *arg1, u8 *arg2) {
    u8 *temp_v0 = (u8 *) allocate_memory(arg0, 1, 0, 0);
    s32 temp_v1;

    if (temp_v0 != NULL) {
        *(s32 *) (temp_v0 + 4) = 0;
        temp_v1 = *(s32 *) (arg2);
        if (temp_v1 != 0) {
            *(s32 *) (temp_v0) = temp_v1;
            *(s32 *) (*(s32 *) arg2 + 4) = (s32) temp_v0;
            *(s32 *) (arg2) = (s32) temp_v0;
        } else {
            *(s32 *) (temp_v0) = 0;
            *(s32 *) (arg2) = (s32) temp_v0;
            *(s32 *) (arg1) = (s32) temp_v0;
        }
    }
    return (s32) temp_v0;
}

void func_15195824(void) {
}

/* Clear both texture list head/tail pairs and restart generated asset IDs at -2. */
void func_1519582C(void) {
    D_800E08E0 = D_800E08E4 = 0;
    D_800E08E8 = D_800E08EC = 0;
    D_800E08F0 = -2;
}

/* Find a texture occurrence and count its paired tile-size commands. */
s32 func_15195868(u8 *displayList, s32 assetId, s32 occurrence, s32 *tileCount) {
    s32 index;
    s32 command;
    s32 stopOpcode, imageKey;
    s32 second;
    s8 setTextureImage;
    s8 endList;

    setTextureImage = (s8)G_SETTIMG;
    *tileCount = 0;
    index = -1;
    endList = (s8)G_ENDDL;
    /* Keep the search key while assetId later holds a signed command byte. */
    imageKey = assetId;
    for (;;) {
        index++;
        command = *(s8 *)(displayList + (index << 3));
        /* Capture the stop opcode here for the retail branch operand order. */
        while (command != setTextureImage && command != (stopOpcode = endList)) {
            index++;
            command = *(s8 *)(displayList + (index << 3));
        }
        if (command == endList) {
            return -1;
        }
        /* Read the image address even for wildcard asset zero. */
        if (*(s32 *)(displayList + index * 8 + 4) == D_800B0E58[imageKey] || assetId == 0) {
            if (occurrence-- <= 0) {
                break;
            }
        }
    }
    /* Check the current command before advancing to the first tile size. */
    second = (s8)command;
    if ((s8)G_SETTILESIZE != second) {
        do {
            index++;
            assetId = *(s8 *)(displayList + (index << 3));
        } while (assetId != (s8)G_SETTILESIZE);
    }
    /* Reuse the command temporary as a cursor over tile pairs. */
    command = index;
    do {
        *tileCount += 1;
        command++;
        assetId = *(s8 *)(displayList + (command << 3));
        command++;
        second = *(s8 *)(displayList + (command << 3));
    } while (assetId == (s8)G_SETTILE && second == (s8)G_SETTILESIZE);
    return index;
}

/* Allocate and initialize a record from two packed 12-bit pairs. */
PackedLayoutRecord15195984 *func_15195984(s32 key, s32 packedSize,
                                          s32 packedScale, s32 doubleSize) {
    PackedLayoutRecord15195984 *record;
    s32 index;
    s32 width;
    s32 height;

    record = (PackedLayoutRecord15195984 *)func_151957B0(
        0x3C, (u8 *)&D_800E08E8, (u8 *)&D_800E08EC);
    if (record != NULL) {
        record->link = 0;
        for (index = 0; index < 5; index++) {
            record->primary[index] = -1;
        }
        for (index = 0; index < 5; index++) {
            record->secondary[index] = -1;
        }
        record->key = key;
        width = ((packedSize >> 12) & 0xFFF) + 2;
        height = (packedSize & 0xFFF) + 2;
        if (doubleSize != 0) {
            width *= 2;
            height *= 2;
        }
        record->scaledX = (packedScale >> 12) & 0xFFF;
        record->scaledY = packedScale & 0xFFF;
        record->width = width;
        record->height = height;
        record->scaledX *= 8;
        record->scaledY *= 8;
        record->active = 1;
    }
    return record;
}

s32 func_15195A84(s16 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return arg0;
}


/* Register texture command indices in one of the record's five-slot arrays. */
void *func_15195AA8(s32 displayList, s32 assetId, s32 doubleSize,
                  s32 occurrence, s32 state, s32 secondary,
                  s32 field12, s32 field13) {
    s32 packedSize;
    s32 index;
    s32 searchOccurrence;
    s32 tileCount;
    s32 slot;
    s32 packedScale;
    u8 *record = NULL;

    searchOccurrence = occurrence;
    if (displayList == 0) {
        return 0;
    }
    if (occurrence == -1) {
        searchOccurrence = 0;
    }
    do {
        index = func_15195868((u8 *)displayList, assetId, searchOccurrence, &tileCount);
        if (index == -1) {
            occurrence = 0;
        } else {
            if (assetId == 0) {
                assetId = D_800E08F0;
            }
            record = (u8 *)D_800E08E8;
            packedSize = *(s32 *)((u8 *)displayList + (index << 3) + 4);
            packedScale = *(s32 *)((u8 *)displayList + (index << 3));
            while (record != NULL && *(s16 *)(record + 8) != 0) {
                record = *(u8 **)(record + 4);
            }
            if (record == NULL) {
                record = (u8 *)func_15195984(assetId, packedSize, packedScale, doubleSize);
                if (record != NULL) {
                    record[0x12] = field12;
                    record[0x13] = field13;
                    state = 0;
                } else {
                    return 0;
                }
            } else {
                index = func_15195A84(index, (s32)record, packedSize, doubleSize);
                state = 0;
            }
            if (record[0x14] < tileCount) {
                record[0x14] = tileCount;
            }
            searchOccurrence++;
            if (secondary == 0) {
                slot = state;
                while (slot < 5 && ((s16 *)(record + 0x1C))[slot] != -1) {
                    slot++;
                }
                if (slot < 5) {
                    ((s16 *)(record + 0x1C))[slot] = index;
                    record[0x30 + slot] = tileCount;
                }
            } else {
                slot = state;
                while (slot < 5 && ((s16 *)(record + 0x26))[slot] != -1) {
                    slot++;
                }
                if (slot < 5) {
                    ((s16 *)(record + 0x26))[slot] = index;
                    record[0x35 + slot] = tileCount;
                }
            }
        }
    } while (occurrence == -1);
    if (assetId == D_800E08F0) {
        D_800E08F0--;
    }
    return record;
}


/* Preserve the retail key-chain cursor and append a missing association. */
void func_15195D00(u8 *owner, s32 key, s32 index, s32 mode) {
    u8 *record;
    u8 *cursor = *(u8 **)(owner + 0x18);

    if (cursor != NULL) {
        record = cursor;
        do {
            if (*(s32 *)(record + 8) == key && *(u16 *)(record + 0xC) == index) {
                return;
            }
            /* The look-ahead cursor exits before testing the final record. */
            cursor = *(u8 **)(record + 0x10);
            if (cursor != NULL) {
                record = cursor;
                cursor = *(u8 **)(cursor + 0x10);
            }
        } while (cursor != NULL);
        cursor = (u8 *)func_151957B0(0x14, (u8 *)&D_800E08E0, (u8 *)&D_800E08E4);
        *(u8 **)(record + 0x10) = cursor;
    } else {
        cursor = (u8 *)func_151957B0(0x14, (u8 *)&D_800E08E0, (u8 *)&D_800E08E4);
        *(u8 **)(owner + 0x18) = cursor;
    }
    *(s32 *)(cursor + 8) = key;
    *(u16 *)(cursor + 0xC) = index;
    cursor[0xE] = mode;
    *(u8 **)(cursor + 0x10) = NULL;
    return;
}

extern u8 D_800BEAC0;

/* Register matching texture occurrences and return the final layout record. */
s32 func_15195DD4(s32 displayList, s32 assetId, s32 doubleSize,
                  s32 occurrence, s32 separate, s32 field12, s32 field13) {
    s32 packedSize;
    s32 index;
    s32 searchOccurrence;
    s32 tileCount;
    s32 key;
    s32 packedScale;
    /* Retail leaves this uninitialized when the first search has no match. */
    u8 *record;

    searchOccurrence = occurrence;
    if (displayList == 0) {
        return 0;
    }
    if (D_800BEAC0 != 0) {
        return 0;
    }
    if (occurrence == -1) {
        searchOccurrence = 0;
    }
    do {
        index = func_15195868((u8 *)displayList, assetId, searchOccurrence, &tileCount);
        if (index == -1) {
            occurrence = 0;
        } else {
            if (assetId == 0) {
                assetId = D_800E08F0;
            }
            key = separate ? -1 : assetId;
            record = (u8 *)D_800E08E8;
            while (record != NULL && *(s16 *)(record + 8) != key) {
                record = *(u8 **)(record + 4);
            }
            packedSize = *(s32 *)((u8 *)displayList + (index << 3) + 4);
            packedScale = *(s32 *)((u8 *)displayList + (index << 3));
            if (record == NULL) {
                record = (u8 *)func_15195984(assetId, packedSize, packedScale, doubleSize);
                if (record != NULL) {
                    record[0x12] = field12;
                    record[0x13] = field13;
                    separate = 0;
                } else {
                    return 0;
                }
            } else {
                index = func_15195A84(index, (s32)record, packedSize, doubleSize);
                separate = 0;
            }
            if (record[0x14] < tileCount) {
                record[0x14] = tileCount;
            }
            func_15195D00((u8 *)record, displayList, index, tileCount);
            searchOccurrence++;
        }
    } while (occurrence == -1);
    if (assetId == D_800E08F0) {
        D_800E08F0--;
    }
    return (s32)record;
}


/* Return the complete handle produced by the bank request helper. */
s32 func_15195FB0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6) {
    return func_15195DD4(*(s32 *) (arg0 + 0x1C), arg1, arg2, arg3, arg4, arg5, arg6);
}

/* Emit the current texture offsets, then advance and wrap the next phase. */
void func_15195FF0(s32 primaryList, s32 secondaryList) {
    s32 slot;
    u32 tileWords[8];
    u8 *record;
    u8 *association;
    u8 *nextAssociation;
    s32 u;
    s32 v;
    s32 width;
    s32 height;
    s32 initialV;
    s32 tileU;
    s32 tileV;
    s32 level;
    s32 commandIndex;
    u32 *output;
    u8 *indices;
    u8 *counts;

    record = (u8 *)D_800E08E8;
    while (record != NULL) {
        u = *(u16 *)(record + 0x0E);
        v = *(u16 *)(record + 0x10);
        width = *(s16 *)(record + 0x0A);
        height = *(s16 *)(record + 0x0C);
        tileU = u / 8 + 2;
        initialV = v / 8 + 2;
        tileV = initialV;
        level = 0;
        slot = 0;
        if (tileU >= width) {
            tileU -= width;
        }
        if (initialV >= height) {
            tileV = initialV - height;
        }
        while (level < 8 && level < record[0x14]) {
            tileWords[level] = ((u32)G_SETTILESIZE << 24) |
                ((tileU & 0xFFF) << 12) | (tileV & 0xFFF);
            level++;
            tileU /= 2;
            tileV /= 2;
        }
        width *= 8;
        height *= 8;
        if (D_800BEAC0 == 0) {
            u = (s32)((u32)u + (u32)*(s8 *)(record + 0x12) * (u32)D_800BE9E4);
            v = (s32)((u32)v + (u32)*(s8 *)(record + 0x13) * (u32)D_800BE9E4);
        }
        if (u < 0) {
            u = (s32)((u32)u + (u32)width);
        } else if (u >= width) {
            u = (s32)((u32)u - (u32)width);
        }
        if (v < 0) {
            v = (s32)((u32)v + (u32)height);
        } else if (v >= height) {
            v = (s32)((u32)v - (u32)height);
        }
        commandIndex = *(s16 *)(record + 0x1C);
        *(u16 *)(record + 0x0E) = u;
        *(u16 *)(record + 0x10) = v;
        if (commandIndex != -1) {
            indices = record;
            counts = record;
            do {
                commandIndex = *(s16 *)(indices + 0x1C);
                level = 0;
                output = (u32 *)primaryList + commandIndex * 2;
                while (level < counts[0x30]) {
                    *output = tileWords[level];
                    level++;
                    output += 4;
                }
                slot += 2;
                indices += 2;
                counts++;
            } while (slot < 10 && *(s16 *)(indices + 0x1C) != -1);
        }
        slot = 0;
        indices = record;
        counts = record;
        if (*(s16 *)(record + 0x26) != -1) {
            do {
                commandIndex = *(s16 *)(indices + 0x26);
                level = 0;
                output = (u32 *)secondaryList + commandIndex * 2;
                while (level < counts[0x35]) {
                    *output = tileWords[level];
                    level++;
                    output += 4;
                }
                slot += 2;
                indices += 2;
                counts++;
            } while (slot < 10 && *(s16 *)(indices + 0x26) != -1);
        }
        association = *(u8 **)(record + 0x18);
        while (association != NULL) {
            commandIndex = *(u16 *)(association + 0x0C);
            level = 0;
            slot = commandIndex * 8;
            while (level < association[0x0E]) {
                *(u32 *)(*(s32 *)(association + 8) + slot) = tileWords[level];
                level++;
                slot += 0x10;
            }
            nextAssociation = *(u8 **)(association + 0x10);
            association = NULL;
            if (nextAssociation != NULL) {
                association = nextAssociation;
            }
        }
        record = *(u8 **)(record + 4);
    }
}



void func_15196318(u8 *arg0, s32 arg1, s32 arg2) {
    if (arg0 != NULL) {
        arg0[0x12] = arg1;
        arg0[0x13] = arg2;
    }
}

/* Keep the original record, but read the second selector after the first callback. */
void func_15196330(u8 *owner) {
    s8 *record = (s8 *)*(u8 **)(owner + 0x98);

    if (record[0x65] != -1) {
        D_8008F898[record[0x65]](owner);
    }
    if (record[0x62] != -1) {
        D_8008F88C[record[0x62]](owner);
    }
    func_151478F4(owner);
}

/* Keep the original record, but read the second selector after the first callback. */
void func_151963B4(u8 *owner) {
    s8 *record = (s8 *)*(u8 **)(owner + 0x98);

    if (record[0x65] != -1) {
        D_8008F898[record[0x65]](owner);
    }
    if (record[0x62] != -1) {
        D_8008F88C[record[0x62]](owner);
    }
    func_15147928(owner);
}

typedef struct { f32 axis[3]; } EffectPoint15196438;
typedef struct {
    s16 lifetime;
    u16 pad02;
    f32 firstScale, secondScale;
    u8 mode, pad0D[3];
    s32 count;
    u8 matrixIndex, pad15[3];
    EffectPoint15196438 localPoint, localEnd;
    s8 scaleCallback;
    u8 field31, field32, field33;
    f32 field34, field38;
    s8 setupCallback, tickCallback, finishCallback, soundCallback;
    s8 field40, field41, field42;
    u8 pad43;
    u16 flags;
    u8 field46, field47;
    f32 field48;
    u8 field4C, pad4D[3];
    f32 field50;
    u8 field54, pad55[3];
    f32 field58;
    u8 field5C, field5D, field5E, field5F;
} EffectPreset15196438;
typedef struct {
    struct127 *owner;
    u8 ownerId, matrixIndex, kind;
    s8 scaleCallback;
    EffectPoint15196438 localPoint, localEnd, point, end;
    f32 scale, field3C, firstScale, gap44, secondScale, field4C;
    u8 field50, mode, field52, field53, field54, gap55[3];
    f32 field58, field5C;
    s8 setupCallback, tickCallback, finishCallback, soundCallback;
    s8 field64, field65;
    u16 soundHandle;
    s8 field68;
    u8 field69, field6A, gap6B;
    f32 field6C, field70;
    u8 field74, gap75[3];
    f32 field78, field7C;
    u8 field80, gap81[3];
    f32 field84, field88;
    u8 field8C, field8D, field8E, field8F;
} EffectPayload15196438;
typedef struct {
    EffectPoint15196438 point;
    s16 lifetime;
    u16 flags;
    s32 kind;
    s8 field14;
    u8 count, gap16[2];
    s32 gap18;
} EffectRequest15196438;
extern EffectPreset15196438 D_800A87A0[];
extern s32 (*D_8008F890[])(void);
extern f32 (*D_8008F870[])(s32);
extern void (*D_8008F87C[])(u8 *);
void func_15143134(f32 *, f32 *, u8 *);
u8 *func_15147A80(void *, s32, s32, s32, s32, s32, s32, s32, void *, u8, s32);
u16 func_10010F30(s32, u16, u8, s16, u8);

/* Transform two attachment points. The promoted channel word is consumed
 * as a byte here, leaving the existing O32 caller declarations intact. */
u8 *func_15196438(actor, presetIndex, channel, context)
struct127 *actor;
s32 presetIndex;
u8 channel;
s32 context;
{
    EffectRequest15196438 request;
    EffectPayload15196438 effect;
    u8 *created;
    u8 *matrix;
    EffectPreset15196438 *preset;
    EffectPayload15196438 *payload;

    if (actor == NULL) {
        return NULL;
    }
    if (actor->unk1D4 == NULL) {
        return NULL;
    }
    effect.owner = actor;
    effect.ownerId = actor->unique_id;
    effect.kind = 2;
    preset = &D_800A87A0[presetIndex];
    effect.field50 = 0;
    effect.field4C = 0.0f;
    effect.field70 = 0.0f;
    effect.field7C = 0.0f;
    effect.field88 = 0.0f;
    effect.setupCallback = preset->setupCallback;
    effect.tickCallback = preset->tickCallback;
    effect.finishCallback = preset->finishCallback;
    request.lifetime = preset->lifetime;
    effect.firstScale = preset->firstScale;
    effect.secondScale = preset->secondScale;
    effect.mode = preset->mode;
    request.count = preset->count;
    effect.matrixIndex = preset->matrixIndex;
    effect.localPoint = preset->localPoint;
    effect.localEnd = preset->localEnd;
    effect.scaleCallback = preset->scaleCallback;
    effect.field52 = preset->field31;
    effect.field53 = preset->field32;
    effect.field54 = preset->field33;
    request.flags = preset->flags;
    effect.field6A = preset->field47;
    effect.field74 = preset->field4C;
    effect.field80 = preset->field54;
    effect.soundCallback = preset->soundCallback;
    effect.field58 = preset->field34;
    effect.field5C = preset->field38;
    effect.field6C = preset->field48;
    effect.field78 = preset->field50;
    effect.field84 = preset->field58;
    effect.field64 = preset->field40;
    effect.field65 = preset->field41;
    effect.field68 = preset->field42;
    effect.field69 = preset->field46;
    effect.field8C = preset->field5C;
    effect.field8D = preset->field5D;
    effect.field8E = preset->field5E;
    effect.field8F = preset->field5F;
    if (effect.soundCallback != -1) {
        effect.soundHandle = D_8008F890[effect.soundCallback]();
    } else {
        effect.soundHandle = 0;
    }
    matrix = (u8 *)effect.owner->unk1D4 + (effect.matrixIndex << 6);
    func_15143134(effect.localPoint.axis, effect.point.axis, matrix);
    func_15143134(effect.localEnd.axis, effect.end.axis, matrix);
    request.point.axis[0] = effect.point.axis[0];
    request.point.axis[1] = effect.point.axis[1];
    request.point.axis[2] = effect.point.axis[2];
    effect.field3C = 0.0f;
    request.kind = 3;
    created = func_15147A80(&request, 0x90, 0x24, 2, 2, 2, 0, 0,
                          NULL, (u8)channel, context);
    if (created != NULL) {
        payload = (EffectPayload15196438 *)*(u8 **)(created + 0x98);
        memcpy(payload, &effect, 0x90);
        if (payload->scaleCallback != -1) {
            payload->scale = D_8008F870[payload->scaleCallback]((s32)created);
        } else {
            payload->scale = 0.0f;
        }
        if (effect.setupCallback != -1) {
            D_8008F87C[effect.setupCallback](created);
        }
    }
    return created;
}



typedef struct {
    EffectPoint15196438 point;
    f32 velocity[3];
    f32 size;
    s16 lifetime;
    s8 delay;
    u8 mark, field20, field21, gap22[2];
} EffectRecord15196748;

struct PointSoundOwner;
extern void (*D_8008F894[])(struct PointSoundOwner *);
extern void (*D_8008F89C[])(s32);
extern s32 (*D_8008F880[])(u8 *);
void func_15198110(u8 *, s32);


/* Integrate the live ring, retire expired entries and apply both mark ramps. */
s32 func_15196748(u8 *owner) {
    EffectPayload15196438 *payload;
    EffectRecord15196748 *records;
    s32 cursor;
    s16 remaining;
    u8 backwardMark;
    s32 forwardMark;

    payload = (EffectPayload15196438 *)*(u8 **)(owner + 0x98);
    records = (EffectRecord15196748 *)*(u8 **)(owner + 0x94);
    if (*(s8 *)(owner + 0x2C) < 2 && (payload->kind & 1)) {
        return 0;
    }
    cursor = *(s8 *)(owner + 0x2E);
    while (cursor != *(s8 *)(owner + 0x2D)) {
        cursor--;
        if (cursor < 0) {
            cursor = owner[0x25] - 1;
        }

        records[cursor].velocity[1] += payload->firstScale * D_800BE9A4;
        records[cursor].point.axis[0] += records[cursor].velocity[0] * D_800BE9A4;
        records[cursor].point.axis[1] += records[cursor].velocity[1] * D_800BE9A4;
        records[cursor].point.axis[2] += records[cursor].velocity[2] * D_800BE9A4;
        records[cursor].mark = 255;
        if (records[cursor].delay > 0) {
            records[cursor].delay = (u32)(s32)records[cursor].delay - (u32)D_800BE9E4;
        } else {
            records[cursor].lifetime -= (u32)payload->field52 * (u32)D_800BE9E4;
        }
        if (records[cursor].lifetime < payload->field6A && records[cursor].field21 == 0) {
            func_15198110(owner, cursor);
        }
        records[cursor].size += payload->field58 * D_800BE9A4;
        if (records[cursor].lifetime < 0) {
            payload->kind &= ~2;
            while (cursor != *(s8 *)(owner + 0x2D)) {
                owner[0x2D] = *(s8 *)(owner + 0x2D) + 1;
                if (owner[0x25] == *(s8 *)(owner + 0x2D)) {
                    owner[0x2D] = 0;
                }
                owner[0x2C] = *(s8 *)(owner + 0x2C) - 1;
            }
            records[*(s8 *)(owner + 0x2D)].lifetime = 0;
        }
    }
    cursor = *(s8 *)(owner + 0x2D);
    /* Reload kind after the forward pass. Keep each ramp's cursor updates
     * on one line so IDO -g3 schedules the counter shifts before the steps. */
    forwardMark = payload->kind;
    if (forwardMark & 2) {
        forwardMark = 0;
        remaining = payload->field8C;
        do {
            records[cursor].mark = forwardMark;
            cursor++; forwardMark = (u8)((u32)forwardMark + payload->field8D); if (cursor == owner[0x25]) { cursor = 0; }
        } while (--remaining != 0 && cursor != *(s8 *)(owner + 0x2E));
        forwardMark = payload->kind;
    }
    if (forwardMark & 4) {
        cursor = *(s8 *)(owner + 0x2E);
        backwardMark = 0;
        remaining = payload->field8E;
        cursor--;
        if (cursor < 0) {
            cursor = owner[0x25] - 1;
        }
        do {
            records[cursor].mark = (records[cursor].mark * backwardMark) >> 8;
            cursor--; backwardMark += payload->field8F; remaining--;
            if (cursor < 0) {
                cursor = owner[0x25] - 1;
            }
        } while (remaining != 0 && cursor != *(s8 *)(owner + 0x2E));
    }
    if (payload->field64 != -1) {
        D_8008F894[payload->field64]((struct PointSoundOwner *)owner);
    }
    if (payload->field68 != -1) {
        D_8008F89C[payload->field68]((s32)owner);
    }
    if (payload->tickCallback != -1) {
        if (D_8008F880[payload->tickCallback](owner) == 0) {
            return 0;
        }
    }
    if (*(s8 *)(owner + 0x2C) > 0) {
        *(EffectPoint15196438 *)(owner + 0x54) = records[*(s8 *)(owner + 0x2D)].point;
    } else {
        *(f32 *)(owner + 0x54) = 0.0f;
        *(f32 *)(owner + 0x58) = 0.0f;
        *(f32 *)(owner + 0x5C) = 0.0f;
    }
    return 1;
}



/* Child emitters share the transformed endpoint from the ring update. */
s32 func_150ADA20(void);
void func_15198D88(u8 *, f32 *);
void func_151990AC(u8 *, f32 *);

/* Emit interpolated ring entries between the two transformed attachment points. */
/* Emit interpolated ring entries between the two transformed attachment points. */
/* Emit interpolated ring entries between the two transformed attachment points. */
s32 func_15196B4C(u8 *owner) {
    f32 inversePhase;
    u32 random;
    EffectPoint15196438 transformedEnd;
    f32 elapsed;
    f32 elapsedStep;
    f32 speed;
    f32 size;
    f32 xStep;
    f32 yStep;
    f32 zStep;
    f32 endXStep;
    f32 endYStep;
    f32 endZStep;
    f32 sizeStep;
    EffectPoint15196438 point;
    EffectPoint15196438 end;
    f32 speedStep;
    EffectPoint15196438 pointDifference;
    EffectPoint15196438 endDifference;
    f32 sizeDifference;
    f32 speedDifference;
    f32 zVelocity;
    EffectPoint15196438 *previousPoint, *previousEnd;
    EffectPayload15196438 *payload;
    EffectRecord15196748 *records, *record;
    u8 *matrix, *matrixBase;
    s8 selector, head;

    payload = (EffectPayload15196438 *)*(u8 **)(owner + 0x98);
    records = (EffectRecord15196748 *)*(u8 **)(owner + 0x94);
    matrixBase = (u8 *)payload->owner->unk1D4;
    if (matrixBase == 0) {
        return 0;
    }
    selector = payload->scaleCallback;
    if (selector != -1) {
        payload->gap44 = D_8008F870[selector]((s32)owner);
        matrixBase = (u8 *)payload->owner->unk1D4;
    }
    matrix = matrixBase + payload->matrixIndex * 64;
    func_15143134(payload->localPoint.axis, (f32 *)(owner + 0x10), matrix);
    func_15143134(payload->localEnd.axis, transformedEnd.axis, matrix);
    previousPoint = &payload->point;
    payload->field4C += payload->secondScale * D_800BE9A4;
    if (payload->field4C > 1.0f) {
        inversePhase = 1.0f / payload->field4C;
        elapsed = payload->field3C + D_800BE9A4;
        point = payload->point;
        previousEnd = &payload->end;
        end = payload->end;
        elapsedStep = elapsed * inversePhase;
        speed = payload->scale;
        size = payload->field5C + payload->field58 * elapsed;
        pointDifference.axis[0] = *(f32 *)(owner + 0x10) - payload->point.axis[0];
        pointDifference.axis[1] = *(f32 *)(owner + 0x14) - payload->point.axis[1];
        pointDifference.axis[2] = *(f32 *)(owner + 0x18) - payload->point.axis[2];
        endDifference.axis[0] = transformedEnd.axis[0] - payload->end.axis[0];
        endDifference.axis[1] = transformedEnd.axis[1] - payload->end.axis[1];
        endDifference.axis[2] = transformedEnd.axis[2] - payload->end.axis[2];
        sizeDifference = payload->field5C - size;
        speedDifference = payload->gap44 - speed;
        xStep = pointDifference.axis[0] * inversePhase;
        yStep = pointDifference.axis[1] * inversePhase;
        zStep = pointDifference.axis[2] * inversePhase;
        endXStep = endDifference.axis[0] * inversePhase;
        endYStep = endDifference.axis[1] * inversePhase;
        endZStep = endDifference.axis[2] * inversePhase;
        sizeStep = sizeDifference * inversePhase;
        speedStep = speedDifference * inversePhase;
        do {
            payload->field7C += payload->field78;
            if (payload->field7C > 1.0f) {
                func_15198D88(owner, transformedEnd.axis);
            }
            payload->field88 += payload->field84;
            if (payload->field88 > 1.0f) {
                func_151990AC(owner, transformedEnd.axis);
            }
            records[*(s8 *)(owner + 0x2E)].field21 = 0;
            records[*(s8 *)(owner + 0x2E)].point.axis[0] = point.axis[0];
            records[*(s8 *)(owner + 0x2E)].point.axis[1] = point.axis[1];
            records[*(s8 *)(owner + 0x2E)].point.axis[2] = point.axis[2];
            records[*(s8 *)(owner + 0x2E)].velocity[0] = (end.axis[0] - point.axis[0]) * speed;
            records[*(s8 *)(owner + 0x2E)].velocity[1] = (end.axis[1] - point.axis[1]) * speed;
            records[*(s8 *)(owner + 0x2E)].velocity[2] = (end.axis[2] - point.axis[2]) * speed;
            records[*(s8 *)(owner + 0x2E)].size = size;
            records[*(s8 *)(owner + 0x2E)].lifetime = payload->field53;
            records[*(s8 *)(owner + 0x2E)].delay = payload->field54;
            records[*(s8 *)(owner + 0x2E)].mark = 255;
            records[*(s8 *)(owner + 0x2E)].field20 = payload->field50;
            random = (u32)func_150ADA20();
            payload->field50 = payload->field50 + (random % 6U) + 3;
            record = &records[*(s8 *)(owner + 0x2E)];
            record->velocity[1] += payload->firstScale * elapsed;
            record = &records[*(s8 *)(owner + 0x2E)];
            record->point.axis[0] += record->velocity[0] * elapsed;
            record = &records[*(s8 *)(owner + 0x2E)];
            record->point.axis[1] += record->velocity[1] * elapsed;
            record = &records[*(s8 *)(owner + 0x2E)];
            zVelocity = record->velocity[2] * elapsed;
            elapsed -= elapsedStep;
            record->point.axis[2] += zVelocity;
            owner[0x2E] = *(s8 *)(owner + 0x2E) + 1;
            if (owner[0x25] == *(s8 *)(owner + 0x2E)) {
                owner[0x2E] = 0;
            }
            head = *(s8 *)(owner + 0x2D);
            owner[0x2C] = *(s8 *)(owner + 0x2C) + 1;
            if (head == *(s8 *)(owner + 0x2E)) {
                owner[0x2D] = head + 1;
                if (owner[0x25] == *(s8 *)(owner + 0x2D)) {
                    owner[0x2D] = 0;
                }
                owner[0x2C] = *(s8 *)(owner + 0x2C) - 1;
            }
            point.axis[0] += xStep;
            point.axis[1] += yStep;
            point.axis[2] += zStep;
            end.axis[0] += endXStep;
            end.axis[1] += endYStep;
            end.axis[2] += endZStep;
            speed += speedStep;
            size += sizeStep;
            payload->field4C -= 1.0f;
        } while (payload->field4C > 1.0f);
        *previousPoint = point;
        *previousEnd = end;
        payload->scale = speed;
        payload->field3C = elapsed;
    }
    return 1;
}





typedef struct {
    u32 texture;
    u16 width, height;
    u8 field8, field9, fieldA;
} EffectTexture15197148;
typedef struct {
    u32 *texture;
    u8 field4, pad5;
    u16 width, height;
    u8 fieldA, fieldB;
} EffectMaterial15197148;
extern EffectTexture15197148 D_800915B0;
extern struct108 *D_800DBFF0;
f32 sqrtf(f32);
extern u32 D_800D2C9C;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
Gfx *func_15142E24(Gfx *, void *, s32, s32, s32, s32, s32, u8, u8 *, u8 *, s32);
Gfx *func_15142B7C(Gfx *, u32, u32);
Gfx *func_15142C10(Gfx *, s32, s32, s32, s32, u8 *);
Gfx *func_1513F4E4(Gfx *, u8, u8 *);
Gfx *func_15142FBC(Gfx *, u32, u32, u8 *);


/* Draw a camera-facing strip through the attachment history, preserving texture wraps. */
Gfx *func_15197148(u8 *owner, Gfx *output, s16 view) {
    Vtx *cursor;
    s32 index;
    EffectPoint15196438 position, previousPosition;
    s32 previous;
    EffectRecord15196748 *entry, *entries;
    EffectPayload15196438 *profile;
    f32 dx, dy, dz, eyeX, eyeY, eyeZ;
    f32 normalZ, normalX, normalY;
    f32 crossY;
    u8 phase, previousPhase, sync;
    f32 firstWidth;
    f32 *eye;
    EffectMaterial15197148 material;
    u32 texture;
    f32 crossZ;
    f32 length, scale;
    s16 alpha, u;
    u32 textureVHigh;

    if (*(s8 *)(owner + 0x2C) >= 2) {
        func_151D5D60(owner + 0x84, view, (owner[0x25] << 5) + 160, &cursor, NULL);
        if (cursor) {
            sync = 1;
            eye = (f32 *)&D_800DBFF0[view].unk2F8;
            profile = *(EffectPayload15196438 **)(owner + 0x98);
            /* The material points to a local copy of the texture word. */
            material.width = D_800915B0.width;
            material.height = D_800915B0.height;
            texture = D_800915B0.texture;
            material.texture = &texture;
            material.field4 = D_800915B0.fieldA;
            material.fieldA = D_800915B0.field8;
            material.fieldB = D_800915B0.field9;
            entries = *(EffectRecord15196748 **)(owner + 0x94);
            output = func_15142E24(output, &material, 0, 0, 256, 256, 0, 4, NULL, &sync, 3);
            output = func_15142C10(output, profile->mode, profile->mode, profile->mode, 255, &sync);
            output = func_15142B7C(output, 1, 0x160600);
            output = func_1513F4E4(output, 11, &sync);
            output = func_15142FBC(output, D_800D2C9C | 0x80000 | 0x2CA0, 0x5049D8, &sync);
            if (*(u16 *)(owner + 0x1E) & 2) {
                index = *(s8 *)(owner + 0x2E) - 1;
                if (index < 0) index = owner[0x25] - 1;
                previousPosition = *(EffectPoint15196438 *)(owner + 0x10);
                entry = &entries[index];
                position = entry->point;
                phase = entry->field20;
                previousPhase = phase;
                firstWidth = profile->field5C;
            } else {
                previous = *(s8 *)(owner + 0x2E) - 1;
                if (previous < 0) previous = owner[0x25] - 1;
                index = previous - 1;
                /* Keep the wrap test explicit for IDO register allocation. */
                if ((index < 0) != 0) index = owner[0x25] - 1;
                previousPosition = entries[previous].point;
                entry = &entries[index];
                position = entry->point;
                previousPhase = entries[previous].field20;
                phase = entry->field20;
                firstWidth = entry->size;
            }
            eyeX = previousPosition.axis[0] - eye[0];
            eyeY = previousPosition.axis[1] - eye[1];
            dz = previousPosition.axis[2] - position.axis[2];
            dy = previousPosition.axis[1] - position.axis[1];
            eyeZ = previousPosition.axis[2] - eye[2];
            dx = previousPosition.axis[0] - position.axis[0];
            normalX = dy * eyeZ - eyeY * dz;
            normalY = dz * eyeX - eyeZ * dx;
            normalZ = dx * eyeY - eyeX * dy;
            length = sqrtf(normalX * normalX + normalY * normalY + normalZ * normalZ);
            if (length == 0.0f) normalX = normalY = normalZ = 0.0f;
            else {
#if defined(__sgi) && !defined(__GNUC__)
                /* Keep IDO's initial width division on the nonzero-length path. */
scaleInitialNormal:
#endif
                scale = firstWidth / length;
                normalX = normalX * scale;
                normalY = normalY * scale;
                normalZ = normalZ * scale;
            }
            textureVHigh = 0x47C0;
            alpha = entry->mark;
            alpha = (alpha * entry->lifetime) >> 8;
            u = previousPhase + 256;
            u <<= 6;
            cursor->v.ob[0] = (s32)(previousPosition.axis[0] + normalX);
            cursor->v.ob[1] = (s32)(previousPosition.axis[1] + normalY);
            cursor->v.ob[2] = (s32)(previousPosition.axis[2] + normalZ);
            cursor->v.tc[0] = u;
            cursor->v.tc[1] = textureVHigh;
            cursor->v.cn[0] = 255;
            cursor->v.cn[1] = 255;
            cursor->v.cn[2] = 255;
            cursor->v.cn[3] = alpha;
            cursor->v.flag = 0;
            cursor++;
            cursor->v.ob[0] = (s32)(previousPosition.axis[0] - normalX);
            cursor->v.ob[1] = (s32)(previousPosition.axis[1] - normalY);
            cursor->v.ob[2] = (s32)(previousPosition.axis[2] - normalZ);
            cursor->v.tc[0] = u;
            cursor->v.tc[1] = 0x4000;
            cursor->v.cn[0] = 255;
            cursor->v.cn[1] = 255;
            cursor->v.cn[2] = 255;
            cursor->v.cn[3] = alpha;
            /* IDO folds this jump and preserves the retail instruction order. */
            goto finishStripVertex;
finishStripVertex:
            cursor->v.flag = 0;
            cursor++;
            do {
                dz = previousPosition.axis[2] - position.axis[2];
                dy = previousPosition.axis[1] - position.axis[1];
                eyeX = position.axis[0] - eye[0];
                dx = previousPosition.axis[0] - position.axis[0];
                eyeZ = position.axis[2] - eye[2];
                eyeY = position.axis[1] - eye[1];
                normalX = dy * eyeZ - eyeY * dz;
                crossY = dz * eyeX - eyeZ * dx;
                crossZ = dx * eyeY - eyeX * dy;
                length = sqrtf(normalX * normalX + crossY * crossY + crossZ * crossZ);
                /* The tangent is consumed. Reuse dy and dz for the scaled side vector. */
                if (length == 0.0f) normalX = dy = dz = 0.0f;
                else {
                    scale = entry->size / length;
                    normalX = normalX * scale;
                    dy = crossY * scale;
                    dz = crossZ * scale;
                }
                alpha = (entry->mark * entry->lifetime) >> 8;
                u = (phase + 256) << 6;
                cursor->v.ob[0] = (s32)(position.axis[0] + normalX);
                cursor->v.ob[1] = (s32)(position.axis[1] + dy);
                cursor->v.ob[2] = (s32)(position.axis[2] + dz);
                cursor->v.tc[0] = u;
                cursor->v.tc[1] = textureVHigh;
                cursor->v.cn[0] = 255;
                cursor->v.cn[1] = 255;
                cursor->v.cn[2] = 255;
                cursor->v.cn[3] = alpha;
                cursor->v.flag = 0;
                cursor++;
                cursor->v.ob[0] = (s32)(position.axis[0] - normalX);
                cursor->v.ob[1] = (s32)(position.axis[1] - dy);
                cursor->v.ob[2] = (s32)(position.axis[2] - dz);
                cursor->v.tc[0] = u;
                cursor->v.tc[1] = 0x4000;
                cursor->v.cn[0] = 255;
                cursor->v.cn[1] = 255;
                cursor->v.cn[2] = 255;
                cursor->v.cn[3] = alpha;
                cursor->v.flag = 0;
                cursor++;
                gSPVertex(output++, cursor - 4, 4, 0);
                gSP1Triangle(output++, 0, 1, 2, 0);
                gSP1Triangle(output++, 1, 3, 2, 0);
                if (previousPhase < phase) {
                    /* Preserve the next segment before shifting both emitted seam vertices. */
                    memcpy(cursor, cursor - 2, sizeof(Vtx) * 2);
                    cursor[-2].v.tc[0] -= 0x4000;
                    cursor++;
                    cursor[-2].v.tc[0] -= 0x4000;
                    cursor++;
                }
                previous = index--;
                if ((index < 0) != 0) {
                    index = owner[0x25] - 1;
                }
                entry = &entries[index];
                previousPosition = entries[previous].point;
                position = entry->point;
                previousPhase = phase;
                phase = entry->field20;
            } while (previous != *(s8 *)(owner + 0x2D));
        }
    }
    return output;
}

f32 func_151979F8(s32 arg0) {
    return D_800A8AA4;
}

f32 func_15197A0C(s32 arg0) {
    return (f32) func_151422C0(0xA, &D_800A8A40, 1, 0x1F4, &D_800A8A48, 0x8CC) * D_800A8AA8;
}

f32 func_15197A68(s32 arg0) {
    return D_800A8AAC;
}

void func_15197A7C(u8 *arg0) {
    struct {
        u8 *ptr;
        u8 value;
    } temp;

    if (arg0 != NULL) {
        temp.ptr = arg0;
        temp.value = arg0[0x3B];
        func_15147D64(&temp, 8);
    }
}

/* Damp and accelerate each velocity triple, then advance its own point. */
s32 func_15197AB4(DualDampedMotion15197AB4 *motion) {
    f32 damping = motion->damping;
    f32 acceleration = motion->verticalAcceleration;
    f32 endDamping = motion->endDamping;

    motion->velocity[0] *= damping;
    motion->velocity[1] += acceleration * D_800BE9A4;
    motion->velocity[2] *= damping;
    motion->endVelocity[0] *= endDamping;
    motion->endVelocity[1] += acceleration * D_800BE9A4;
    motion->endVelocity[2] *= endDamping;
    motion->position[0] += motion->velocity[0] * D_800BE9A4;
    motion->position[1] += motion->velocity[1] * D_800BE9A4;
    motion->position[2] += motion->velocity[2] * D_800BE9A4;
    motion->endPoint[0] += motion->endVelocity[0] * D_800BE9A4;
    motion->endPoint[1] += motion->endVelocity[1] * D_800BE9A4;
    motion->endPoint[2] += motion->endVelocity[2] * D_800BE9A4;
    return 1;
}

s32 func_15197BBC(u8 *arg0) {
    Generated1C2C60Record *self = (void *) arg0;
    f32 temp_f0 = self->value30;
    f32 temp_f2 = self->factor;
    f32 temp_f12 = self->value2C;
    s16 temp_v0 = self->timer;

    self->value30 = temp_f0 - temp_f0 * temp_f2;
    self->value2C = temp_f12 - temp_f12 * temp_f2;
    if (temp_v0 < self->limit) {
        self->value5C = temp_v0 * (u32) self->scale;
    }
    return 1;
}

extern struct108 *D_800DBFF0;
void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 sqrtf(f32);

/* Face each endpoint toward the selected view independently. */
Vtx *func_15197C10(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 *camera;
    struct17 end, delta, ray, offset;
    f32 magnitude;
    u8 fresh;
    f32 startScale, endScale;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }

    camera = &D_800DBFF0[view].unk2F8;
    delta.unk0 = *(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34);
    delta.unk4 = *(f32 *)(actor + 0x44) - *(f32 *)(actor + 0x38);
    delta.unk8 = *(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C);
    end.unk0 = delta.unk0 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x34);
    end.unk4 = delta.unk4 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x38);
    end.unk8 = delta.unk8 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x3C);
    delta.unk0 = end.unk0 - *(f32 *)(actor + 0x34);
    delta.unk4 = end.unk4 - *(f32 *)(actor + 0x38);
    delta.unk8 = end.unk8 - *(f32 *)(actor + 0x3C);

    ray.unk0 = *(f32 *)(actor + 0x34) - camera[0];
    ray.unk4 = *(f32 *)(actor + 0x38) - camera[1];
    ray.unk8 = *(f32 *)(actor + 0x3C) - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        startScale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= startScale;
        offset.unk4 *= startScale;
        offset.unk8 *= startScale;
    }

    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - offset.unk8);
    (cursor++)->v.flag = 0;

    /* Reverse the segment and recompute the offset at the far end. */
    delta.unk0 = -delta.unk0;
    delta.unk4 = -delta.unk4;
    delta.unk8 = -delta.unk8;
    ray.unk0 = end.unk0 - camera[0];
    ray.unk4 = end.unk4 - camera[1];
    ray.unk8 = end.unk8 - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude == 0.0f) {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    } else {
        endScale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= endScale;
        offset.unk4 *= endScale;
        offset.unk8 *= endScale;
    }

    cursor->v.ob[0] = (s32)(end.unk0 + offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 + offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(end.unk0 - offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 - offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 - offset.unk8);
    cursor->v.flag = 0;
    return first;
}

typedef struct {
    u8 *object;
    u8 identifier;
    u8 reserved5[3];
} BoundObjectReference;
void func_151993B4(u8 *);
void func_1516972C(u8 *);

typedef struct
#ifdef __GNUC__
__attribute__((__may_alias__))
#endif
{
    u8 *first, *second;
    u8 firstId, secondId;
} ReferenceSwap;

/* Retire a matching bound object, or update its reference after replacement. */
void func_15198054(u8 *owner, s32 eventAddress, u8 command) {
    u8 *event = (u8 *)eventAddress;
    BoundObjectReference *reference = *(BoundObjectReference **)(owner + 0x98);

    if ((command == 0) || (command == 2) || (command == 8)) {
        if ((reference->object == *(u8 **)event) ||
            (reference->identifier == event[4])) {
            func_151993B4(owner);
        }
    } else if (command == 0x2D) {
        const ReferenceSwap *swap = (const ReferenceSwap *)event;
        if (reference->object == swap->first) {
            reference->object = swap->second;
            reference->identifier = swap->secondId;
        } else if (reference->object == swap->second) {
            reference->object = swap->first;
            reference->identifier = swap->firstId;
        }
    }
}

extern struct127 D_800CC2D0[26];
extern u8 D_800A8A84[];
s32 func_1505D024(struct127 *, s32, u16, s32);
s32 func_1518D1C0(void *, s16, s16, u8, u8, u8, void *);

/* Walk the active flamethrower samples newest first. A hit on actor zero
 * retires older samples up to the hit, leaving the hit in the ring. */
s32 func_15198570(u8 *owner) {
    EffectPayload15196438 *payload;
    EffectRecord15196748 *records;
    register const s32 hitCommand = 0x60006;
    register u8 *effectLabel = D_800A8A84;
    EffectPoint15196438 point;
    EffectPoint15196438 *localPoint;
    s32 cursor;
    f32 width;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;

    payload = (EffectPayload15196438 *)*(u8 **)(owner + 0x98);
    records = (EffectRecord15196748 *)*(u8 **)(owner + 0x94);
    cursor = *(s8 *)(owner + 0x2E);
    localPoint = &point;
    while (cursor != *(s8 *)(owner + 0x2D)) {
        cursor--;
        if (cursor < 0) {
            cursor = owner[0x25] - 1;
        }
        *localPoint = records[cursor].point;
        width = D_800CC2D0[0].unkE4;
        height = D_800CC2D0[0].unkE6;
        dx = localPoint->axis[0] - D_800CC2D0[0].x_position;
        dz = localPoint->axis[2] - D_800CC2D0[0].z_position;
        dy = localPoint->axis[1] - (D_800CC2D0[0].y_position + (s16)D_800CC2D0[0].unkE8);
        dy *= (1.0f + width / height) * 0.5f;
        if (dx * dx + dy * dy + dz * dz < width * width) {
            func_1505D024(D_800CC2D0, hitCommand, D_800CC2D0[0].unk7A,
                         payload->owner - D_800CC2D0);
            func_1518D1C0(D_800CC2D0, 0xB, 0, 1, owner[0xC], owner[1], effectLabel);
            while (cursor != *(s8 *)(owner + 0x2D)) {
                (*(s8 *)(owner + 0x2D))++;
                if (owner[0x25] == *(s8 *)(owner + 0x2D)) {
                    *(s8 *)(owner + 0x2D) = 0;
                }
                (*(s8 *)(owner + 0x2C))--;
            }
        }
    }
    return 1;
}

extern struct127 D_800CC2D0[26];
extern s32 D_800D121C;
extern f32 D_800A8ADC;
/* Retire ring entries whose points overlap another live actor. */
s32 func_151987CC(u8 *owner) {
    EffectPayload15196438 *payload;
    EffectRecord15196748 *records;
    struct127 *actor;
    EffectPoint15196438 point;
    s32 cursor;
    f32 width;
    f32 height;
    f32 dx;
    f32 dy;
    f32 dz;

    payload = (EffectPayload15196438 *)*(u8 **)(owner + 0x98);
    records = (EffectRecord15196748 *)*(u8 **)(owner + 0x94);
    actor = D_800CC2D0;
    do {
        if (actor->interaction_state != 0 && actor->unk65 == 0 &&
            actor->unique_id != payload->owner->unique_id) {
            cursor = *(s8 *)(owner + 0x2E);
            while (cursor != *(s8 *)(owner + 0x2D)) {
                    cursor--;
                    if (cursor < 0) {
                        cursor = owner[0x25] - 1;
                    }
                    width = actor->unkE4;
                    height = actor->unkE6;
                    point = records[cursor].point;
                    dx = point.axis[0] - actor->x_position;
                    dz = point.axis[2] - actor->z_position;
                    dy = point.axis[1] - (actor->y_position + (s16)actor->unkE8);
                    dy *= (1.0f + width / height) * 0.5f;
                    if (dx * dx + dy * dy + dz * dz < width * width + 2500.0f) {
                        while (cursor != *(s8 *)(owner + 0x2D)) {
                            (*(s8 *)(owner + 0x2D))++;
                            if (*(s8 *)(owner + 0x2D) == owner[0x25]) {
                                *(s8 *)(owner + 0x2D) = 0;
                            }
                            (*(s8 *)(owner + 0x2C))--;
                        }
                    }
            }
        }
        actor++;
    } while (actor != (struct127 *)&D_800D121C);
    return 1;
}


typedef struct { u8 index[3]; } RingLists1519897C;

extern RingLists1519897C D_8008F8A0;
extern u8 D_800DCE50[0x340];
extern s8 D_800DD190;
extern void *D_800DD198[];
extern s32 D_800DDE80[55];
void func_15183ACC(s32 index);
void func_15168B10(s32 object, s32 state);
s32 func_1510F8D8(s32 x, s32 y, s32 z, u8 **surface);

/* Test the live ring against each object in the three selected lists. */
s32 func_1519897C(u8 *owner) {
    u8 *head;
    /* IDO keeps this pointer in the original stack slot. */
    EffectRecord15196748 *volatile records;
    EffectRecord15196748 *record;
    EffectPayload15196438 *payload;
    u8 *actor;
    u8 *state;
    u8 *object;
    s32 cursor;
    f32 x, y, z;
    f32 dx, dy, dz;
    f32 radius;
    RingLists1519897C lists;
    EffectPoint15196438 point;
    u8 *list;

    payload = *(EffectPayload15196438 **)(owner + 0x98);
    records = *(EffectRecord15196748 **)(owner + 0x94);
    lists = D_8008F8A0;
    actor = (u8 *)payload->owner;
    state = *(u8 **)(actor + 0x31C);
    if (state == NULL) {
        return 0;
    }
    if (state[0x58] != 1) {
        *(u16 *)(actor + 0x2F8) &= ~0x100;
        return 0;
    }
    for (list = lists.index; list != lists.index + 3; list++) {
        head = ((u8 **)D_800DCE50)[*list];
        object = head;
        if (head != NULL) {
            /* The cursor resets once per list and carries across objects. */
            cursor = *(s8 *)(owner + 0x2E);
            D_800DD190++;
            while (object != NULL) {
                /* Callbacks may unlink the current object. */
                D_800DD198[D_800DD190] = *(u8 **)(object + 8);
                x = *(f32 *)(object + 0x98);
                y = *(f32 *)(object + 0x9C);
                z = *(f32 *)(object + 0xA0);
                while (cursor != *(s8 *)(owner + 0x2D)) {
                    cursor--;
                    if (cursor < 0) {
                        cursor = owner[0x25] - 1;
                    }
                    record = (EffectRecord15196748 *)((u8 *)records + cursor * 0x24);
                    point = record->point;
                    radius = record->size;
                    dx = point.axis[0] - x;
                    dy = point.axis[1] - y;
                    dz = point.axis[2] - z;
                    if (dx * dx + dy * dy + dz * dz < radius * radius + 900.0f) {
                        func_15183ACC(5);
                        func_15168B10((s32)object, 0x18);
                        object[0xED] = 5;
                        *(s32 *)(object + 0x94) = D_800DDE80[27];
                        *(s16 *)(object + 0x92) = 9;
                        *(f32 *)(object + 0xB8) = 40.0f;
                        *(f32 *)(object + 0xA8) = 40.0f;
                        *(f32 *)(object + 0xB4) = 0.0f;
                        *(f32 *)(object + 0xC8) = func_1510F8D8(*(f32 *)(object + 0x98),
                            *(f32 *)(object + 0x9C), *(f32 *)(object + 0xA0), NULL);
                        object[0x91] = 4;
                    }
                }
                object = D_800DD198[D_800DD190];
            }
            D_800DD190--;
        }
    }
    return 1;
}

s32 func_15198C60(void) {
    return func_10010F30(0x1AA, 0x7FFF, 0x40, 0, 0);
}

typedef struct { f32 x, y, z; u8 opaque[24]; } SoundPoint36;
typedef struct { f32 x, y, z; u8 opaque[28]; } SoundPoint40;
typedef struct PointSoundOwner {
    u8 opaque0[0x2C];
    s8 active, index;
    u8 opaque2E[0x66];
    void *points;
    u8 *audio;
} PointSoundOwner;
void func_1000F91C(u16, u16, s16, u8, s32, s16, s16, s16, s16, s16);

/* Refresh the active point's sound position using the signed point index. */
void func_15198C90(PointSoundOwner *state) {
    u8 *audio = state->audio;
    SoundPoint36 *points = state->points;
    u16 handle;

    if (state->active != 0) {
        handle = *(u16 *)(audio + 0x66);
        if (handle != 0) {
            func_1000F91C(handle, 0x7FFF, 0, 0, 0,
                          (s32)points[state->index].x, (s32)points[state->index].y,
                          (s32)points[state->index].z, 500, 5000);
        }
    }
}

void func_15198D40(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    if (*(s8 *) (arg0 + 0x2C) != 0) {
        u16 value = *(u16 *) (temp_v0 + 0x66);

        if (value != 0) {
            func_100111C8(value);
        }
    }
}

void func_15198D7C(s32 arg0) {
}

typedef struct {
    f32 radius, speed, speedRange;
    f32 gravity, gravityRange, threshold, thresholdRange;
    s16 lifetime, lifetimeRange, count, countRange;
} ChildPreset15198D88;

typedef struct {
    f32 gravity, velocityX, velocityY, velocityZ, threshold;
    u8 reserved14[4], flags, kind, channel, alpha, reserved1C[4];
} ChildMotion15198D88;

typedef struct {
    s32 field00, field04, flags, field0C, field10, field14, field18;
    u8 field1C, field1D, reserved1E[2];
} ChildRender15198D88;

extern ChildPreset15198D88 D_800A8728[];
f32 func_150ADA68(void);
f32 func_151423D8(u8);
u8 *func_15147DA0(void *, void *, s32, s32, s32, s32, s32, s32, s32,
                  s32, s32, void *, s32, u8, s32);

/* Emit children around the transformed endpoint until the phase drops to one. */
void func_15198D88(u8 *owner, f32 *point) {
    ChildRender15198D88 render;
    ChildPreset15198D88 *preset;
    EffectRequest15196438 request;
    ChildMotion15198D88 motion;
    f32 x, y, z;
    u8 yaw, pitch;
    EffectPayload15196438 *payload;
    f32 speed;
    f32 yawQuarter, yawValue, pitchQuarter, pitchValue;

    payload = *(EffectPayload15196438 **)(owner + 0x98);
    preset = &D_800A8728[payload->field74];
    request.flags = 1;
    motion.kind = 10;
    motion.channel = 255;
    motion.flags = 40;
    motion.alpha = 130;
    request.point = *(EffectPoint15196438 *)(owner + 0x10);
    render.field00 = 0;
    render.field04 = 1;
    render.flags = 0x160600;
    render.field0C = 3;
    render.field10 = 16;
    render.field14 = 128;
    render.field18 = 32;
    render.field1C = 0;
    render.field1D = 9;
    do {
        speed = func_150ADA68() * preset->speedRange + preset->speed;
        yaw = func_150ADA20() & 0xFF;
        pitch = func_150ADA20() & 0xFF;
        yawQuarter = func_151423D8(yaw - 64);
        yawValue = func_151423D8(yaw);
        pitchQuarter = func_151423D8(pitch - 64);
        pitchValue = func_151423D8(pitch);
        x = point[0] + preset->radius * pitchValue * yawQuarter;
        y = point[1] - preset->radius * pitchQuarter;
        z = point[2] + preset->radius * pitchValue * yawValue;
        request.count = (u32)func_150ADA20() % (preset->countRange + 1) + preset->count;
        request.lifetime = (u32)func_150ADA20() % (preset->lifetimeRange + 1) + preset->lifetime;
        motion.gravity = func_150ADA68() * preset->gravityRange + preset->gravity;
        motion.threshold = func_150ADA68() * preset->thresholdRange + preset->threshold;
        motion.velocityX = (x - *(f32 *)(owner + 0x10)) * speed;
        motion.velocityY = (y - *(f32 *)(owner + 0x14)) * speed;
        motion.velocityZ = (z - *(f32 *)(owner + 0x18)) * speed;
        func_15147DA0(&request, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                      &render, 0, owner[0xC], owner[1]);
        payload->field7C -= 1.0f;
    } while (payload->field7C > 1.0f);
}

typedef struct {
    f32 radius, speed, speedRange;
    s16 acceleration, accelerationRange;
    s16 fade, fadeRange;
    s16 size, sizeRange;
} SpritePreset151990AC;

typedef struct {
    u8 *texture;
    u32 renderSettings;
    s32 orientation;
    s16 phase, speed;
    s16 x, y, z, velocityX, velocityZ;
    u8 reserved1A[2];
    u8 fractionX, fractionZ, fractionY;
    s8 callbackIndex;
    s16 velocityY, accelerationY, width, height, remaining;
    s8 fadeStep;
    u8 reserved2B;
    u8 red, green, blue, alpha;
    u8 environmentRed, environmentGreen, environmentBlue, reserved33;
    u16 flags;
    u8 reserved36[2];
} SpritePacket151990AC;

extern SpritePreset151990AC D_800A8770[];
extern u8 D_80090514[];
u8 *func_15167D84(void *, s32, s32, s8, u8, s32);

/* Keep the initial sprite origin while aiming each velocity from the live owner. */
void func_151990AC(u8 *owner, f32 *point) {
    SpritePreset151990AC *preset;
    SpritePacket151990AC packet;
    f32 x, y, z;
    u8 yaw, pitch;
    EffectPayload15196438 *payload;
    f32 speed;
    f32 yawQuarter, yawValue, pitchQuarter, pitchValue;

    payload = *(EffectPayload15196438 **)(owner + 0x98);
    preset = &D_800A8770[payload->field80];
    packet.x = (s32)*(f32 *)(owner + 0x10);
    packet.y = (s32)*(f32 *)(owner + 0x14);
    packet.z = (s32)*(f32 *)(owner + 0x18);
    packet.fractionX = 0;
    packet.fractionY = 0;
    packet.fractionZ = 0;
    packet.red = 255;
    packet.green = 255;
    packet.blue = 255;
    packet.environmentRed = 0;
    packet.environmentGreen = 0;
    packet.environmentBlue = 0;
    packet.alpha = 255;
    packet.callbackIndex = -1;
    packet.flags = 18;
    packet.phase = 0;
    packet.speed = 0;
    packet.texture = D_80090514;
    packet.remaining = 300;
    do {
        speed = func_150ADA68() * preset->speedRange + preset->speed;
        yaw = func_150ADA20() & 0xFF;
        pitch = func_150ADA20() & 0xFF;
        yawQuarter = func_151423D8(yaw - 64);
        yawValue = func_151423D8(yaw);
        pitchQuarter = func_151423D8(pitch - 64);
        pitchValue = func_151423D8(pitch);
        x = point[0] + preset->radius * pitchValue * yawQuarter;
        y = point[1] - preset->radius * pitchQuarter;
        z = point[2] + preset->radius * pitchValue * yawValue;
        packet.velocityX = (s32)((x - *(f32 *)(owner + 0x10)) * speed);
        packet.velocityY = (s32)((y - *(f32 *)(owner + 0x14)) * speed);
        packet.velocityZ = (s32)((z - *(f32 *)(owner + 0x18)) * speed);
        packet.accelerationY = (u32)func_150ADA20() % (preset->accelerationRange + 1) + preset->acceleration;
        packet.fadeStep = (u32)func_150ADA20() % (preset->fadeRange + 1) + preset->fade;
        packet.width = packet.height = (u32)func_150ADA20() % (preset->sizeRange + 1) + preset->size;
        func_15167D84(&packet, 0, 0, -1, owner[0xC], owner[1]);
        payload->field88 -= 1.0f;
    } while (payload->field88 > 1.0f);
}

void func_151993B4(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    *(u16 *) (arg0 + 0x1E) &= 0xFFFD;
    *(arg0 + 0x30) = 0;
    *(temp_v0 + 6) |= 1;
    *(temp_v0 + 6) |= 4;
}

/* Setup clears the first matching object's flag. Cleanup sets it again. */
void func_151993E4(u8 *owner) {
    u8 *outer = *(u8 **) (owner + 0x98);
    u8 *object = *(u8 **) outer;
    s32 index = 0;
    s32 found = 0;
    s32 objectId = object[0x3B];
    u8 *id = D_800A8A9C;

    do {
        if (objectId == *id) {
            found = 1;
        } else {
            index++;
            id++;
        }
    } while ((found == 0) && (index < 6));

    if (found != 0) {
        D_800E0900[index][0x14] = 0;
    }
}

void func_1519944C(u8 *owner) {
    u8 *outer = *(u8 **) (owner + 0x98);
    u8 *object = *(u8 **) outer;
    s32 index = 0;
    s32 found = 0;
    s32 objectId = object[0x3B];
    u8 *id = D_800A8A9C;

    do {
        if (objectId == *id) {
            found = 1;
        } else {
            index++;
            id++;
        }
    } while ((found == 0) && (index < 6));

    if (found != 0) {
        D_800E0900[index][0x14] = 1;
    }
}

typedef struct {
    struct127 *owner;
    u8 ownerId, matrixIndex, pad06[2];
    EffectPoint15196438 localPoint, localEnd;
    f32 field20[5];
    s8 setupIndex, field35, field36, soundIndex, field38, field39;
    u8 initialValue, pad3B;
    f32 field3C[3];
    s8 field48;
    u8 pad49[3];
} EffectHeader151994B8;

/* These blocks are copied intact from the request into the effect payload.
 * Field numbers below refer to their offsets in the request. */
typedef struct {
    f32 field58[2];
    s16 field60[2];
    f32 field64[10];
    s16 field8C[2];
    f32 field90;
    u8 field94[2], pad96[2];
    f32 field98;
} EffectFirst151994B8;

typedef struct {
    f32 field9C[5];
    s32 fieldB0[2];
    s16 fieldB8[2];
    f32 fieldBC[7];
    s16 fieldD8[4];
} EffectSecond151994B8;

typedef struct {
    f32 fieldE0[5];
    s16 fieldF4[4];
    f32 fieldFC[7];
    s16 field118[2];
} EffectTail151994B8;

typedef struct {
    s32 count;
    EffectHeader151994B8 header;
    u8 childA, childB, childC, childD, flags, pad55[3];
    EffectFirst151994B8 first;
    EffectSecond151994B8 second;
    EffectTail151994B8 third;
} EffectInput151994B8;

typedef struct {
    EffectHeader151994B8 header;
    EffectFirst151994B8 first;
    EffectSecond151994B8 second;
    EffectTail151994B8 third;
    EffectPoint15196438 point, end;
    f32 field128, field12C;
    s16 soundHandle;
    u8 gap132[2];
    f32 field134, field138, field13C, field140, field144;
    struct225 *child;
    f32 field14C;
    u8 flags, field151;
    s16 field152;
} EffectPayload151994B8;

extern void (*D_8008F8A4[])(u8 *);
extern s32 (*D_8008F8B8[])(void);
void func_15145EA4(struct17 **, struct17 **, u8 *, s32);
struct225 *func_1519C09C(void *, f32 *, u8, u8, u8, u8, u8, s32);

/* Transform both attachment points, then initialize the effect and optional child. */
u8 *func_151994B8(s32 extraBytes, EffectInput151994B8 *input, u8 priority, s32 context) {
    u8 *created;
    EffectRequest15196438 request;
    EffectPayload151994B8 effect;
    struct127 *actor;
    struct17 *sources[2];
    struct17 *destinations[2];

    actor = input->header.owner;
    if (actor->unk1D4 == NULL) {
        return NULL;
    }
    request.count = input->count;
    request.lifetime = 300;
    request.flags = 18;
    request.kind = 14;
    request.field14 = 0;
    effect.header = input->header;
    sources[0] = (struct17 *)&effect.header.localPoint;
    sources[1] = (struct17 *)&effect.header.localEnd;
    destinations[0] = (struct17 *)&effect.point;
    destinations[1] = (struct17 *)&effect.end;
    func_15145EA4(sources, destinations,
                  (u8 *)actor->unk1D4 + effect.header.matrixIndex * 64, 2);
    {
        EffectPayload151994B8 *payload;
        enum { ALLOCATION_BYTES = 0x158, REQUEST_CHILD = 1 };

        request.point = effect.point;
        effect.field128 = 0.0f;
        effect.field12C = 0.0f;
        effect.field140 = effect.header.initialValue;
        effect.field144 = -16384.0f;
        effect.first = input->first;
        effect.field134 = 0.0f;
        effect.second = input->second;
        effect.field138 = 0.0f;
        effect.third = input->third;
        effect.field13C = 0.0f;
        effect.field14C = 0.0f;
        /* Preserve bits 1 through 3 and move bit 4 to bit 5. Bit 0 requests a child. */
        effect.flags = ((input->flags & 2) ? 2 : 0) |
                       ((input->flags & 4) ? 4 : 0) |
                       ((input->flags & 8) ? 8 : 0) |
                       ((input->flags & 0x10) ? 0x20 : 0);
        effect.field152 = 0;
        effect.field151 = 0;
        created = func_15147A80(&request, extraBytes + ALLOCATION_BYTES, 0x28, 12, 12, 12, 0, 0,
                                NULL, priority, context);
        if (created != NULL) {
            payload = *(EffectPayload151994B8 **)(created + 0x98);
            memcpy(payload, &effect, sizeof(effect));
            if (effect.header.soundIndex != -1) {
                payload->soundHandle = D_8008F8B8[effect.header.soundIndex]();
            } else {
                payload->soundHandle = 0;
            }
            if (effect.header.setupIndex != -1) {
                D_8008F8A4[effect.header.setupIndex](created);
            }
            if (input->flags & REQUEST_CHILD) {
                payload->child = func_1519C09C(created, request.point.axis, input->childA,
                                              input->childB, input->childC, input->childD,
                                              priority, context);
            } else {
                payload->child = NULL;
            }
        }
        return created;
    }
}

void func_15199834(u8 *arg0) {
    struct {
        u8 *ptr;
        u8 value;
    } temp;

    if (arg0 != NULL) {
        temp.ptr = arg0;
        temp.value = arg0[0x3B];
        func_15147D64(&temp, 0x26);
    }
}

/* Retire a matching bound object, or update its reference after replacement. */
void func_1519986C(u8 *owner, s32 eventAddress, u8 command) {
    u8 *event = (u8 *)eventAddress;
    BoundObjectReference *reference = *(BoundObjectReference **)(owner + 0x98);

    if ((command == 0) || (command == 2) || (command == 0x26)) {
        if ((reference->object == *(u8 **)event) ||
            (reference->identifier == event[4])) {
            func_1516972C(owner);
        }
    } else if (command == 0x2D) {
        const ReferenceSwap *swap = (const ReferenceSwap *)event;
        if (reference->object == swap->first) {
            reference->object = swap->second;
            reference->identifier = swap->secondId;
        } else if (reference->object == swap->second) {
            reference->object = swap->first;
            reference->identifier = swap->firstId;
        }
    }
}


s32 func_15199928(s32 arg0) {
    func_15199980(arg0);
    func_151478F4(arg0);
}

s32 func_15199954(s32 arg0) {
    func_15199980(arg0);
    func_15147928(arg0);
}

s32 func_15199980(u8 *arg0) {
    u8 *temp_v1 = *(u8 **) (arg0 + 0x98);
    s8 temp_v0 = *(s8 *) (temp_v1 + 0x39);
    void *temp_a0;

    if (temp_v0 != -1) {
        D_8008F8C0[temp_v0](arg0);
    }
    temp_v0 = *(s8 *) (temp_v1 + 0x36);
    if (temp_v0 != -1) {
        D_8008F8B4[temp_v0](arg0);
    }
    temp_a0 = *(void **)(temp_v1 + 0x148);
    if (temp_a0 != NULL) {
        func_1516972C(temp_a0);
    }
}

typedef struct {
    f32 x, y, z;
} KinematicVector;

typedef struct {
    KinematicVector position;
    KinematicVector velocity;
    f32 width;
    f32 length;
    u8 opacity, reserved21[3];
    f32 textureU;
} RingPoint15199A10;

void func_1519BE1C(KinematicVector *, KinematicVector *, f32, f32);
extern s32 (*D_8008F8C4[])(u8 *);
extern void (*D_8008F8BC[])(PointSoundOwner *);

/* Advance pending ring points, refresh an attachment and publish the head position. */
s32 func_15199A10(u8 *state) {
    u8 *descriptor = *(u8 **)(state + 0x98);
    RingPoint15199A10 *points = *(RingPoint15199A10 **)(state + 0x94);
    RingPoint15199A10 *point;
    u8 *attachment;
    u8 *attachmentPosition;
    s32 cursor;
    s32 head;
    s32 selector;

    descriptor[0x150] &= ~0x10;
    if (*(s8 *)(state + 0x2C) < 2 && (*(u16 *)(state + 0x1E) & 8)) {
        return 0;
    }
    selector = *(s8 *)(descriptor + 0x48);
    if (selector != -1 && D_8008F8C4[selector](state) == 0) {
        return 0;
    }
    cursor = *(s8 *)(state + 0x2E);
    head = *(s8 *)(state + 0x2D);
    if (cursor != head) {
        do {
            cursor--;
            if (cursor < 0) {
                cursor = state[0x25] - 1;
            }
            point = &points[cursor];
            func_1519BE1C(&point->position, &point->velocity,
                *(f32 *)(descriptor + 0x20), D_800BE9A4);
            point->width += *(f32 *)(descriptor + 0x30) * D_800BE9A4;
            head = *(s8 *)(state + 0x2D);
        } while (cursor != head);
    }
#if defined(__sgi) && !defined(__GNUC__)
    /* Reestablish the ring stride before loading the attachment pointer. */
loadRingAttachment:
#endif
    attachment = *(u8 **)(descriptor + 0x148);
    if (attachment != NULL && *(s8 *)(state + 0x2C) >= 2) {
        attachmentPosition = *(u8 **)(attachment + 0x14);
        point = &points[head];
        *(s16 *)(attachmentPosition + 0x0E) = (s32)point->position.x;
        *(s16 *)(attachmentPosition + 0x10) = (s32)point->position.y;
        *(s16 *)(attachmentPosition + 0x12) = (s32)point->position.z;
    }
    selector = *(s8 *)(descriptor + 0x38);
    if (selector != -1) {
        D_8008F8BC[selector]((PointSoundOwner *)state);
    }
    descriptor[0x150] &= ~1;
    if (*(s8 *)(state + 0x2C) > 0) {
        *(KinematicVector *)(state + 0x54) = points[*(s8 *)(state + 0x2D)].position;
    } else {
        ((KinematicVector *)(state + 0x54))->x = 0.0f;
        ((KinematicVector *)(state + 0x54))->y = 0.0f;
        ((KinematicVector *)(state + 0x54))->z = 0.0f;
    }
    return 1;
}

typedef struct {
    u8 *source;
    u8 identity, matrix, pad06[2];
    KinematicVector local, localEnd;
    f32 acceleration, rate, limit, width, growth;
    u8 gap34[6], opacity, gap3B[85];
    KinematicVector localBurst;
    f32 burstRate, burstRange;
    s32 count, countRange;
    s16 lifetime, lifetimeRange;
    f32 gravity, gravityRange, speed, speedRange, spread, threshold, thresholdRange;
    s16 alpha, alphaRange, fieldD0, fieldD2;
    KinematicVector localSprite;
    f32 spriteRate, spriteRange;
    s16 duration, durationRange, fade, fadeRange;
    f32 size, sizeRange, launch, launchRange, radius, drag, dragRange;
    s16 field10C, field10E;
    KinematicVector previous, previousEnd;
    f32 elapsed, pending, field130, field134, bursts, sprites, field140, textureU;
    u8 gap148[8], flags;
    s8 timer;
    s16 countdown;
} TrailFeed15199C34;

typedef struct {
    f32 gravity;
    KinematicVector velocity;
    f32 threshold, field14;
    u8 flags, kind, channel, alpha;
    s16 field1C, field1E;
} BurstMotion15199C34;

typedef struct {
    u32 flags, settings;
    s16 code, duration;
    s32 field0C, field10;
    u8 color[7], fade, field1C, palette;
    s16 field1E, field20, field22;
    f32 scale, sizeX, sizeY;
    KinematicVector position, rotation, velocity;
    f32 drag;
    s32 mode, field5C;
    u8 field60, field61;
    s8 field62, field63, field64, field65;
    u8 gap66[2];
    s16 field68;
    u8 gap6A[2];
    f32 coefficient;
} TrailSprite15199C34;

extern f32 D_800A8AE0, D_800A8AE4;
void func_15145740(u8 *, KinematicVector *, KinematicVector *, KinematicVector *, f32);
s32 func_15146078(KinematicVector *, KinematicVector *, KinematicVector *);
void func_15143874(s16, f32, f32 *, f32 *);
void *func_15130280(void *, u8, void *, s32, u8, s32);
u8 *func_151D8868(u8 *, s32, u8, s32);

/* Second timer selector 12 feeds the trail ring from an attached actor. */
s32 func_15199C34(u8 *owner) {
    TrailFeed15199C34 *feed = *(TrailFeed15199C34 **)(owner + 152);
    RingPoint15199A10 *points;
    u8 *actor;
    KinematicVector start, end, burst, sprite;
    struct17 *inputs[4], *outputs[4];
    KinematicVector forward, lateral;
    /* The ring update saves elapsed time before the burst loop reuses this slot. */
    f32 elapsedOrSpeed;
    points = *(RingPoint15199A10 **)(owner + 148);
    actor = feed->source;
    if (*(s32 *)actor == 0 || feed->identity != actor[59]) return 0;
    if ((actor[116] & 15) == 15) feed->flags |= 16;
    else feed->flags &= ~16;
    if (*(u8 **)(actor + 468)) {
        inputs[0] = (struct17 *)&feed->local;
        inputs[1] = (struct17 *)&feed->localEnd;
        inputs[2] = (struct17 *)&feed->localBurst;
        inputs[3] = (struct17 *)&feed->localSprite;
        outputs[0] = (struct17 *)&start;
        outputs[1] = (struct17 *)&end;
        outputs[2] = (struct17 *)&burst;
        outputs[3] = (struct17 *)&sprite;
        func_15145EA4(inputs, outputs, *(u8 **)(actor + 468) + feed->matrix * 64, 4);
        feed->flags &= ~1;
    } else {
        func_15145740(actor, &forward, &lateral, NULL, 0.0f);
        start.x = *(f32 *)(actor + 20);
        start.y = *(f32 *)(actor + 24) + 33.0f;
        start.z = *(f32 *)(actor + 28);
        end.x = forward.x * D_800A8AE0 + start.x;
        end.y = forward.y * D_800A8AE0 + start.y;
        end.z = forward.z * D_800A8AE0 + start.z;
        feed->flags |= 1;
    }
    *(KinematicVector *)(owner + 16) = start;
    feed->pending += feed->rate * D_800BE9A4;
    if (feed->pending > 1.0f) {
        f32 inverse, step;
        KinematicVector delta, endDelta, current, currentEnd, advance, endAdvance;
        RingPoint15199A10 *point;
        inverse = 1.0f / feed->pending;
        elapsedOrSpeed = feed->elapsed + D_800BE9A4;
        step = elapsedOrSpeed * inverse;
        current = feed->previous;
        currentEnd = feed->previousEnd;
        delta.x = start.x - feed->previous.x;
        delta.y = start.y - feed->previous.y;
        delta.z = start.z - feed->previous.z;
        endDelta.x = end.x - feed->previousEnd.x;
        endDelta.y = end.y - feed->previousEnd.y;
        endDelta.z = end.z - feed->previousEnd.z;
        advance.x = delta.x * inverse;
        advance.y = delta.y * inverse;
        advance.z = delta.z * inverse;
        endAdvance.x = endDelta.x * inverse;
        endAdvance.y = endDelta.y * inverse;
        endAdvance.z = endDelta.z * inverse;
        do {
            point = &points[*(s8 *)(owner + 46)];
            point->position = current;
            point->velocity.x = currentEnd.x - current.x;
            point->velocity.y = currentEnd.y - current.y;
            point->velocity.z = currentEnd.z - current.z;
            point->width = feed->width;
            point->length = 0.0f;
            point->opacity = feed->opacity;
            point->textureU = feed->textureU;
            func_1519BE1C(&point->position, &point->velocity, feed->acceleration, elapsedOrSpeed);
            point->width += feed->growth * elapsedOrSpeed;
            if (owner[37] == ++*(s8 *)(owner + 46)) owner[46] = 0;
            ++*(s8 *)(owner + 44);
            if (*(s8 *)(owner + 45) == *(s8 *)(owner + 46)) {
                if (++*(s8 *)(owner + 45) == owner[37]) owner[45] = 0;
                --*(s8 *)(owner + 44);
            }
            current.x += advance.x;
            current.y += advance.y;
            current.z += advance.z;
            currentEnd.x += endAdvance.x;
            currentEnd.y += endAdvance.y;
            currentEnd.z += endAdvance.z;
            elapsedOrSpeed -= step;
            feed->pending -= 1.0f;
        } while (feed->pending > 1.0f);
        feed->previous = current;
        feed->previousEnd = currentEnd;
        feed->elapsed = elapsedOrSpeed;
    }
    if (*(u8 **)(actor + 468) && (actor[116] & 15) != 15) {
        feed->bursts += (feed->burstRate + func_150ADA68() * feed->burstRange) * D_800BE9A4;
        if (feed->bursts > 1.0f) {
            EffectRequest15196438 request;
            BurstMotion15199C34 motion;
            ChildRender15198D88 render;
            KinematicVector direction, side, up;
            f32 v, u;
            s32 angle;
            /* The last two bytes of the 32-byte render record are padding. */
            render.field00 = 0;
            render.field04 = 0x200005;
            render.flags = 0x1F0600;
            render.field0C = 3;
            render.field10 = 34;
            render.field14 = 128;
            render.field18 = 32;
            render.field1C = 0;
            render.field1D = 7;
            request.flags = 21;
            request.kind = 1;
            request.field14 = -1;
            motion.flags = 104;
            motion.kind = 10;
            motion.channel = 255;
            motion.field14 = D_800A8AE4;
            motion.field1C = feed->fieldD0;
            motion.field1E = feed->fieldD2;
            do {
                request.count = (u32)func_150ADA20() % (feed->countRange + 1) + feed->count;
                request.lifetime = (u32)func_150ADA20() % (feed->lifetimeRange + 1) + feed->lifetime;
                motion.gravity = func_150ADA68() * feed->gravityRange + feed->gravity;
                request.point = *(EffectPoint15196438 *)&start;
                direction = burst;
                direction.x -= request.point.axis[0];
                direction.y -= request.point.axis[1];
                direction.z -= request.point.axis[2];
                if (func_15146078(&direction, &side, &up)) {
                    elapsedOrSpeed = func_150ADA68() * feed->speedRange + feed->speed;
                    angle = func_150ADA20();
                    func_15143874(angle & 255, func_150ADA68() * feed->spread, &u, &v);
                    motion.velocity.x = (side.x * u + up.x * v + direction.x) * elapsedOrSpeed;
                    motion.velocity.y = (side.y * u + up.y * v + direction.y) * elapsedOrSpeed;
                    motion.velocity.z = (side.z * u + up.z * v + direction.z) * elapsedOrSpeed;
                    motion.threshold = func_150ADA68() * feed->thresholdRange + feed->threshold;
                    motion.alpha = func_150ADA68() * feed->alphaRange + feed->alpha;
                    func_15147DA0(&request, &motion, 0, 1, 0, 0, 0, 0, 0, 0, 0,
                                  &render, 0, owner[12], owner[1]);
                }
                feed->bursts -= 1.0f;
            } while (feed->bursts > 1.0f);
        }
    }
    if (*(u8 **)(actor + 468) && (actor[116] & 15) != 15) {
        feed->sprites += (feed->spriteRate + func_150ADA68() * feed->spriteRange) * D_800BE9A4;
        if (feed->sprites > 1.0f) {
            TrailSprite15199C34 packet;
            KinematicVector direction, side, up;
            f32 v, u, speed;
            s32 angle;
            /* Retail copies 112 bytes, leaving +0x1C, +0x5C..5F and
             * +0x66..6F untouched in the packet. */
            packet.palette = 40;
            packet.code = 0x2203;
            packet.flags = 0x200005;
            packet.settings = 0x1F0600;
            packet.field10 = packet.field0C = 0;
            packet.color[0] = 255;
            packet.color[1] = 255;
            packet.color[2] = 255;
            packet.color[3] = 255;
            packet.color[4] = 255;
            packet.color[5] = 255;
            packet.color[6] = 255;
            packet.position = start;
            packet.rotation.x = 0.0f;
            packet.rotation.y = 0.0f;
            packet.rotation.z = 0.0f;
            packet.field1E = feed->field10C;
            packet.field20 = feed->field10E;
            packet.field22 = 1;
            packet.scale = 1.0f;
            packet.mode = 0xC207;
            packet.field60 = 6;
            packet.field61 = 8;
            packet.field62 = -1;
            packet.field63 = -1;
            packet.field64 = -1;
            packet.field65 = 0;
            do {
                packet.duration = (u32)func_150ADA20() % (feed->durationRange + 1) + feed->duration;
                packet.fade = (u32)func_150ADA20() % (feed->fadeRange + 1) + feed->fade;
                packet.sizeX = packet.sizeY = func_150ADA68() * feed->sizeRange + feed->size;
                direction = sprite;
                direction.x -= packet.position.x;
                direction.y -= packet.position.y;
                direction.z -= packet.position.z;
                if (func_15146078(&direction, &side, &up)) {
                    speed = func_150ADA68() * feed->launchRange + feed->launch;
                    angle = func_150ADA20();
                    func_15143874(angle & 255, func_150ADA68() * feed->radius, &u, &v);
                    packet.velocity.x = (side.x * u + up.x * v + direction.x) * speed;
                    packet.velocity.y = (side.y * u + up.y * v + direction.y) * speed;
                    packet.velocity.z = (side.z * u + up.z * v + direction.z) * speed;
                    packet.drag = func_150ADA68() * feed->dragRange + feed->drag;
                    func_15130280(&packet, 1, NULL, 0, owner[12], owner[1]);
                }
                feed->sprites -= 1.0f;
            } while (feed->sprites > 1.0f);
        }
    }
    feed->timer += D_800BE9E4;
    if (feed->timer > 60) {
        if (feed->source && *(u8 **)(feed->source + 796)) {
            ++*(s16 *)(*(u8 **)(feed->source + 796) + 426);
        }
        feed->timer = 0;
    }
    if ((feed->flags & 8) && *(u8 **)(actor + 792)) {
        feed->countdown -= D_800BE9E4;
        if (feed->countdown < 0) {
            struct { u8 type, pad; s16 duration; u8 intensity, mask; s8 index; u8 reserved; } event;
            u32 durationRoll;
            event.type = 1;
            durationRoll = func_150ADA20();
            event.duration = durationRoll % 21 + 20;
            event.mask = 1 << (*(u8 **)(actor + 792))[573];
            event.intensity = (u32)func_150ADA20() % 7 + 2;
            event.index = -1;
            func_151D8868((u8 *)&event, 0, owner[12], owner[1]);
            feed->countdown = (u32)func_150ADA20() % 21 + 120;
        }
    }
    return 1;
}

typedef struct {
    KinematicVector velocity, endVelocity;
    f32 gravity, damping, endDamping, field24;
    s16 field28, field2A;
} TrailMotion1519A9A4;

typedef struct {
    u8 kind, field01;
    u16 flags;
    s16 lifetime;
    u8 reserved06[2];
    s32 field08, field0C;
    u8 color[4];
    f32 width, height;
    KinematicVector start, end, axis;
    u32 field40;
    u8 count, field45, field46, field47;
    s32 field48;
} TrailRequest1519A9A4;

typedef struct {
    u8 *source;
    u8 reserved04[36];
    f32 limit, width;
    u8 reserved30[5];
    s8 callback;
    u8 reserved36[4], opacity, reserved3B;
    f32 fadeStart, scroll, repeat;
    u8 reserved48[4];
    f32 rate, rateRange;
    s16 lifetime, lifetimeRange;
    f32 childWidth, childHeight, widthRange, heightRange;
    f32 speed, speedRange, gravity, gravityRange;
    f32 damping, endDamping;
    s16 field80, field82;
    f32 fraction;
    u8 count, countRange, reserved8A[2];
    f32 field8C;
    u8 reserved90[0xA4];
    f32 pending;
    u8 reserved138[8];
    f32 fadeOpacity, textureU, field148, length;
    u8 flags;
} TrailProfile1519A9A4;

extern u8 D_800A4AA0[];
extern f32 D_800A8AE8, D_800A8AEC, D_800A8AF0;
extern void (*D_8008F8A8[])(u8 *);
s32 func_150AC9C0(f32, f32, f32, f32, f32, f32, s32, void *,
                  f32 *, f32 *, f32 *, f32 *, s32 *, s32, f32);
f32 func_15143E64(KinematicVector *);
f32 func_15144528(f32, f32, f32);
void func_15143794(s16, s16, f32, KinematicVector *);
void *func_1513D2F0(void *, s32, u8, u8, u8, u8, u8, s32, s32, s32, u8, s32);
void func_1508B20C(f32, f32, f32, f32);

/* Clip the trail from newest to oldest, update its strip and emit offset segments. */
/* Trail timer action 0 clips history, updates fade and texture coordinates,
 * emits children at a fraction of the path, then invokes the profile callback. */
s32 func_1519A9A4(u8 *owner) {
    TrailProfile1519A9A4 *profile = *(TrailProfile1519A9A4 **)(owner + 0x98);
    RingPoint15199A10 *points = *(RingPoint15199A10 **)(owner + 0x94);
    f32 limit = profile->limit;
    RingPoint15199A10 *point;

    if ((profile->flags & 4) && *(s8 *)(owner + 44) >= 2) {
        u8 *origin;
        KinematicVector *end, hit;
        f32 x, y, z, dx, dy, distance, dz;
        s32 index;
        origin = profile->source;
        if (*(u16 *)(owner + 30) & 2) {
            end = (KinematicVector *)(owner + 16);
        } else {
            index = *(s8 *)(owner + 46);
            if (--index < 0) index = owner[37] - 1;
            end = &points[index].position;
        }
        x = *(f32 *)(origin + 20);
        y = *(f32 *)(origin + 24) + 48.0f;
        z = *(f32 *)(origin + 28);
        dx = end->x - x;
        dy = end->y - y;
        dz = end->z - z;
        if (func_150AC9C0(x, y, z, dx, dy, dz,
                0, NULL, &hit.x, &hit.y, &hit.z, &distance, NULL, 0, 0.0f) && distance < limit) {
            limit = distance;
        }
    }
    if (*(s8 *)(owner + 44) >= 2) {
        s32 index = *(s8 *)(owner + 46);
        KinematicVector delta, *previous;
        f32 fraction;
        profile->length = 0.0f;
        if (*(u16 *)(owner + 30) & 2) {
            previous = (KinematicVector *)(owner + 16);
        } else {
            if (--index < 0) index = owner[37] - 1;
            previous = &points[index].position;
        }
        do {
            if (--index < 0) index = owner[37] - 1;
            point = &points[index];
            delta.x = point->position.x - previous->x;
            delta.y = point->position.y - previous->y;
            delta.z = point->position.z - previous->z;
            point->length = func_15143E64(&delta);
            profile->length += point->length;
            if (profile->length > limit) {
                if (0 != point->length) {
                    fraction = (profile->length - limit) / point->length;
                    point->position.x -= delta.x * fraction;
                    point->position.y -= delta.y * fraction;
                    point->position.z -= delta.z * fraction;
                    point->length *= 1.0f - fraction;
                }
                while (*(s8 *)(owner + 45) != index) {
                    if (owner[37] == ++*(s8 *)(owner + 45)) owner[45] = 0;
                    --*(s8 *)(owner + 44);
                }
                profile->length = limit;
            }
            previous = &point->position;
        } while (index != *(s8 *)(owner + 45));
    }
    if (*(s8 *)(owner + 44) >= 2) {
        f32 threshold, range, inverse, distance;
        s32 index;
        threshold = profile->length * profile->fadeStart;
        range = profile->length - threshold;
        inverse = 1.0f / range;
        distance = 0.0f;
        index = *(s8 *)(owner + 46);
        do {
            if (--index < 0) index = owner[37] - 1;
            point = &points[index];
            distance += point->length;
            if (distance > threshold) {
                point->opacity = profile->fadeOpacity * ((range - (distance - threshold)) * inverse);
            } else {
                point->opacity = profile->opacity;
            }
        } while (index != *(s8 *)(owner + 45));
    }
    if (*(s8 *)(owner + 44) >= 2) {
        s32 index;
        f32 distance;
        f32 upper = D_800A8AE8;
        profile->textureU += profile->scroll * D_800BE9A4;
        profile->textureU = func_15144528(profile->textureU, upper, -16384.0f);
        distance = 0.0f;
        index = *(s8 *)(owner + 46);
        do {
            if (--index < 0) index = owner[37] - 1;
            point = &points[index];
            distance += point->length;
            point->textureU = func_15144528(profile->textureU + distance * profile->repeat, upper, -16384.0f);
        } while (index != *(s8 *)(owner + 45));
    }
    if (*(s8 *)(owner + 44) >= 3 && (!(profile->flags & 0x20) || !(profile->flags & 0x10))
            && profile->length >= limit) {
        profile->pending += (profile->rate + func_150ADA68() * profile->rateRange)
                * points[*(s8 *)(owner + 45)].width * D_800BE9A4;
        if (profile->pending > 1.0f) {
            RingPoint15199A10 *first, *second;
            s32 tail, next;
            f32 widthScale;
            TrailRequest1519A9A4 request;
            TrailMotion1519A9A4 motion;
            RingPoint15199A10 *previous;
            f32 width = 0.0f;
            f32 distance;
            f32 fraction;
            KinematicVector position;
            s32 found;
            KinematicVector direction;
            s32 index;
            f32 target;
            tail = *(s8 *)(owner + 45);
            next = tail + 1;
            if (next == owner[37]) next = 0;
            target = profile->length * profile->fraction;
            /* Retail leaves position and direction unwritten on a miss.
             * Even a valid preset can miss after clipping rounds a tiny
             * final segment to zero. See working notes 3503 and 3504. */
            index = *(s8 *)(owner + 46);
            distance = 0.0f;
            found = 0;
            previous = NULL;
            do {
                if (--index < 0) index = owner[37] - 1;
                point = &points[index];
                distance += point->length;
                if (distance >= target) {
                    found = 1;
                    if (previous && 0 != point->length) {
                        fraction = (distance - target) / point->length;
                        position.x = point->position.x + (previous->position.x - point->position.x) * fraction;
                        position.y = point->position.y + (previous->position.y - point->position.y) * fraction;
                        position.z = point->position.z + (previous->position.z - point->position.z) * fraction;
                        width = point->width + (previous->width - point->width) * fraction;
                        direction.x = point->position.x - previous->position.x;
                        direction.y = point->position.y - previous->position.y;
                        direction.z = point->position.z - previous->position.z;
                    } else {
                        position = point->position;
                        width = point->width;
                        direction.x = direction.y = direction.z = 0.0f;
                    }
                }
                previous = point;
            } while (index != *(s8 *)(owner + 45) && !found);
            widthScale = D_800A8AEC;
            request.field01 = 0;
            request.field08 = 0;
            request.field0C = 0;
            motion.damping = profile->damping;
            motion.endDamping = profile->endDamping;
            motion.field24 = profile->field8C;
            motion.field28 = profile->field80;
            motion.field2A = profile->field82;
            request.flags = 0x2203;
            request.color[0] = 255;
            request.color[1] = 255;
            request.color[2] = 255;
            request.color[3] = 255;
            request.axis.x = 1.0f;
            request.axis.y = 0;
            request.axis.z = 1.0f;
            request.field40 = 0x40CC05E1;
            request.field45 = 255;
            request.field46 = 0;
            request.field47 = 7;
            request.field48 = 0;
            do {
                f32 w, h, speed;
                void *child;
                s32 flags;
                s32 yaw, pitch;
                KinematicVector offset;
                u32 kind;
                first = &points[tail];
                second = &points[next];
                w = func_150ADA68() * profile->widthRange + profile->childWidth;
                h = func_150ADA68() * profile->heightRange + profile->childHeight;
                speed = func_150ADA68() * profile->speedRange + profile->speed;
                request.width = widthScale * w;
                request.height = D_800A8AF0 * h;
                motion.velocity.x = second->velocity.x * speed;
                motion.velocity.y = second->velocity.y * speed;
                motion.velocity.z = second->velocity.z * speed;
                motion.endVelocity.x = first->velocity.x * speed;
                motion.endVelocity.y = first->velocity.y * speed;
                motion.endVelocity.z = first->velocity.z * speed;
                motion.gravity = func_150ADA68() * profile->gravityRange + profile->gravity;
                kind = func_150ADA20();
                request.kind = (kind & 1) ? 19 : 20;
                request.lifetime = (u32)func_150ADA20() % (profile->lifetimeRange + 1) + profile->lifetime;
                yaw = func_150ADA20();
                pitch = func_150ADA20();
                func_15143794(yaw & 255, (pitch & 127) - 63, width, &offset);
                request.start.x = position.x + offset.x;
                request.start.y = position.y + offset.y;
                request.end.x = request.start.x + direction.x;
                request.end.y = request.start.y + direction.y;
                request.start.z = position.z + offset.z;
                request.end.z = request.start.z + direction.z;
                request.count = (u32)func_150ADA20() % (profile->countRange + 1) + profile->count;
                flags = ((func_150ADA20() & 1) ? 1 : 0) | 2;
#if defined(__sgi) && !defined(__GNUC__)
                /* Keep the IDO scheduling boundary at child allocation. */
allocateTrailChild:
#endif
                child = func_1513D2F0(&request, (s32)D_800A4AA0, 31, 34, 0, 26,
                        flags, 0, 0, sizeof(motion), owner[12], owner[1]);
                if (child) memcpy((u8 *)child + 272, &motion, sizeof(motion));
                profile->pending -= 1.0f;
            } while (profile->pending > 1.0f);
        }
    }
    if (profile->callback != -1) D_8008F8A8[profile->callback](owner);
#if defined(__sgi) && !defined(__GNUC__)
    /* Re-read the trail flags after the callback. */
checkTrailMidpoint:
#endif
    if ((profile->flags & 2) && *(s8 *)(owner + 44) >= 2) {
        KinematicVector *start, *end;
        s32 index;
        f32 length = profile->length;
        s32 tail = *(s8 *)(owner + 45);
        if (*(u16 *)(owner + 30) & 2) {
            start = (KinematicVector *)(owner + 16);
        } else {
            index = *(s8 *)(owner + 46) - 1;
            if (index < 0) index = owner[37] - 1;
            start = &points[index].position;
        }
        end = &points[tail].position;
        func_1508B20C((end->x + start->x) * 0.5f, (end->y + start->y) * 0.5f,
                       (end->z + start->z) * 0.5f, length * 0.5f);
    }
    return 1;
}

extern u8 D_800BE616, *D_800BE628, D_800D9C10[], D_80091064[];
extern f32 D_800A8AF4;
extern u32 D_800A4AC8[];
f32 *func_15144B34(s32);
f32 fabsf(f32);
#pragma intrinsic (fabsf)
s32 func_150A6360(void *, void *, f32, f32, f32, f32, f32, f32);

/* Draw a view-facing strip through the active points, splitting texture wraps. */
Gfx *func_1519B4B8(u8 *owner, Gfx *output, s16 view) {
    u8 *profile;
    KinematicVector position, previousPosition;
    s32 index, previous;
    RingPoint15199A10 *entries, *entry, *prior;
    f32 *eye;
    f32 dx, dy, dz, eyeX, eyeY, eyeZ;
    f32 normalX, normalY;
    /* Keep the cursor, sync byte and strip attributes in their retail stack slots. */
    u8 sync, alpha, previousAlpha;
    f32 width, previousWidth;
    f32 normalZ;
    f32 textureU, previousU;
    Vtx *cursor;
    f32 sideX;
    f32 lengthSquared;
    f32 scale;

    if (*(s8 *)(owner + 0x2C) < 2) return output;
    profile = *(u8 **)(owner + 0x98);
    entries = *(RingPoint15199A10 **)(owner + 0x94);
    if ((profile[0x150] & 0x20) && !D_800BE616 && (profile[0x150] & 0x10)) return output;
    if (profile[0x150] & 1) {
        f32 dx, dy;
        s32 last, first;
        last = *(s8 *)(owner + 0x2E) - 1;
        first = *(s8 *)(owner + 0x2D);
        if (last < 0) last = owner[0x25] - 1;
        prior = &entries[first];
        entry = &entries[last];
        dx = entry->position.x - prior->position.x;
        dy = entry->position.y - prior->position.y;
        dz = entry->position.z - prior->position.z;
        if (!func_150A6360(D_800BE628 + view * 0x180, D_800D9C10 + view * 64,
                (prior->position.x + entry->position.x) * 0.5f,
                (prior->position.y + entry->position.y) * 0.5f,
                (prior->position.z + entry->position.z) * 0.5f,
                sqrtf(dx * dx + dz * dz), 2.0f * *(f32 *)(profile + 0x2C) + fabsf(dy), D_800A8AF4)) return output;
    }
    func_151D5D60(owner + 0x84, view, sizeof(Vtx) * (owner[0x25] * 2 + 10), &cursor, NULL);
    if (cursor == NULL) return output;
    eye = func_15144B34(view);
    sync = 1;
    output = func_15142E24(output, D_80091064, 0, 0, 0, 0, 107, 0, NULL, &sync, 3);
    output = func_15142B7C(output, 0x200005, 0x1F0600);
    output = func_1513F4E4(output, 76, &sync);
    output = func_15142FBC(output, D_800D2C9C | 0x80000 | 0x2CA0, D_800A4AC8[6] | D_800A4AC8[7], &sync);
    /* Explicit zero tests keep IDO's strip setup and loop registers aligned. */
    if ((*(u16 *)(owner + 0x1E) & 2) != 0) {
        index = *(s8 *)(owner + 0x2E) - 1;
        if ((index < 0) != 0) index = owner[0x25] - 1;
        previousPosition = *(KinematicVector *)(owner + 0x10);
        previousWidth = *(f32 *)(profile + 0x2C);
        previousAlpha = profile[0x3A];
        previousU = *(f32 *)(profile + 0x144);
    } else {
        previous = *(s8 *)(owner + 0x2E) - 1;
        if ((previous < 0) != 0) previous = owner[0x25] - 1;
        index = previous - 1;
        if ((index < 0) != 0) index = owner[0x25] - 1;
        prior = entries + previous;
        previousPosition = prior->position;
        previousWidth = prior->width;
        previousAlpha = prior->opacity;
        previousU = prior->textureU;
    }
    entry = entries + index;
    position = entry->position;
    width = entry->width;
    alpha = entry->opacity;
    textureU = entry->textureU;
    eyeX = previousPosition.x - eye[0];
    dx = previousPosition.x - position.x;
    dy = previousPosition.y - position.y;
    dz = previousPosition.z - position.z;
    eyeY = previousPosition.y - eye[1];
    eyeZ = previousPosition.z - eye[2];
    normalX = dy * eyeZ - eyeY * dz;
    normalY = dz * eyeX - eyeZ * dx;
    normalZ = dx * eyeY - eyeX * dy;
    lengthSquared = normalX * normalX + normalY * normalY + normalZ * normalZ;
    if (0.0f != lengthSquared) {
        scale = previousWidth / sqrtf(lengthSquared);
        sideX = normalX * scale;
        normalY *= scale;
        normalZ *= scale;
    } else {
        sideX = normalY = normalZ = 0.0f;
    }
    cursor->v.ob[0] = (s32)(previousPosition.x + sideX);
    cursor->v.ob[1] = (s32)(previousPosition.y + normalY);
    cursor->v.ob[2] = (s32)(previousPosition.z + normalZ);
    cursor->v.tc[0] = (s32)previousU;
    cursor->v.tc[1] = 0x47C0;
    cursor->v.cn[0] = 255;
    cursor->v.cn[1] = 255;
    cursor->v.cn[2] = 255;
    cursor->v.cn[3] = previousAlpha;
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(previousPosition.x - sideX);
    cursor->v.ob[1] = (s32)(previousPosition.y - normalY);
    cursor->v.ob[2] = (s32)(previousPosition.z - normalZ);
    cursor->v.tc[0] = (s32)previousU;
    cursor->v.tc[1] = 0x4000;
    cursor->v.cn[0] = 255;
    cursor->v.cn[1] = 255;
    cursor->v.cn[2] = 255;
    cursor->v.cn[3] = previousAlpha;
    (cursor++)->v.flag = 0;
    do {
        eyeX = position.x - eye[0];
        eyeZ = position.z - eye[2];
        eyeY = position.y - eye[1];
        dy = previousPosition.y - position.y;
        dz = previousPosition.z - position.z;
        dx = previousPosition.x - position.x;
        normalX = dy * eyeZ - eyeY * dz;
        normalY = dz * eyeX - eyeZ * dx;
        normalZ = dx * eyeY - eyeX * dy;
        lengthSquared = normalX * normalX + normalY * normalY + normalZ * normalZ;
        if (0.0f != lengthSquared) {
            scale = width / sqrtf(lengthSquared);
            sideX = normalX * scale;
            normalY *= scale;
            normalZ *= scale;
        } else {
            sideX = normalY = normalZ = 0.0f;
        }
        cursor->v.ob[0] = (s32)(position.x + sideX);
        cursor->v.ob[1] = (s32)(position.y + normalY);
        cursor->v.ob[2] = (s32)(position.z + normalZ);
        cursor->v.tc[0] = (s32)textureU;
        cursor->v.tc[1] = 0x47C0;
        cursor->v.cn[0] = 255;
        cursor->v.cn[1] = 255;
        cursor->v.cn[2] = 255;
        cursor->v.cn[3] = alpha;
        (cursor++)->v.flag = 0;
        cursor->v.ob[0] = (s32)(position.x - sideX);
        cursor->v.ob[1] = (s32)(position.y - normalY);
        cursor->v.ob[2] = (s32)(position.z - normalZ);
        cursor->v.tc[0] = (s32)textureU;
        cursor->v.tc[1] = 0x4000;
        cursor->v.cn[0] = 255;
        cursor->v.cn[1] = 255;
        cursor->v.cn[2] = 255;
        cursor->v.cn[3] = alpha;
        (cursor++)->v.flag = 0;
        gSPVertex(output++, cursor - 4, 4, 0);
        gSP1Triangle(output++, 0, 1, 2, 0);
        gSP1Triangle(output++, 1, 3, 2, 0);
        if (textureU < previousU) {
            memcpy(cursor, cursor - 2, sizeof(Vtx) * 2);
            cursor[-2].v.tc[0] -= 0x8000;
            cursor++;
            cursor[-2].v.tc[0] -= 0x8000;
            cursor++;
        }
        previous = index--;
        if ((index < 0) != 0) index = owner[0x25] - 1;
        prior = entries + previous;
        entry = entries + index;
        previousPosition = prior->position;
        position = entry->position;
        width = entry->width;
        alpha = entry->opacity;
        previousU = prior->textureU;
        textureU = entry->textureU;
    } while (previous != *(s8 *)(owner + 0x2D));
    return output;
}

/* Advance position from saved velocity and apply vertical acceleration. */
void func_1519BE1C(KinematicVector *position, KinematicVector *velocity,
                   f32 acceleration, f32 timestep) {
    KinematicVector saved = *velocity;
    velocity->y += acceleration * timestep;
    position->x += saved.x * timestep;
    position->y += saved.y * timestep + 0.5f * acceleration * timestep * timestep;
    position->z += saved.z * timestep;
}

/* The second preset family uses the same six object IDs. */
void func_1519BEB8(u8 *owner) {
    u8 *outer = *(u8 **) (owner + 0x98);
    u8 *object = *(u8 **) outer;
    s32 index = 0;
    s32 found = 0;
    s32 objectId = object[0x3B];
    u8 *id = D_800A8A9C;

    do {
        if (objectId == *id) {
            found = 1;
        } else {
            index++;
            id++;
        }
    } while ((found == 0) && (index < 6));

    if (found != 0) {
        D_800E0900[index][0x14] = 0;
    }
}

void func_1519BF20(u8 *owner) {
    u8 *outer = *(u8 **) (owner + 0x98);
    u8 *object = *(u8 **) outer;
    s32 index = 0;
    s32 found = 0;
    s32 objectId = object[0x3B];
    u8 *id = D_800A8A9C;

    do {
        if (objectId == *id) {
            found = 1;
        } else {
            index++;
            id++;
        }
    } while ((found == 0) && (index < 6));

    if (found != 0) {
        D_800E0900[index][0x14] = 1;
    }
}

s32 func_1519BF8C(void) {
    func_10010F30(0x1AA, 0x7FFF, 0x40, 0, 0);
}

/* Refresh the active point's sound position using the signed point index. */
void func_1519BFBC(PointSoundOwner *state) {
    u8 *audio = state->audio;
    SoundPoint40 *points = state->points;
    u16 handle;

    if (state->active != 0) {
        handle = *(u16 *)(audio + 0x130);
        if (handle != 0) {
            func_1000F91C(handle, 0x7FFF, 0, 0, 0,
                          (s32)points[state->index].x, (s32)points[state->index].y,
                          (s32)points[state->index].z, 500, 5000);
        }
    }
}

void func_1519C06C(arg0, arg1)
u8 *arg0;
s32 arg1;
{
    u8 *temp_v0 = *(u8 **) (arg0 + 0x98);

    arg1 = *(u16 *) (temp_v0 + 0x130);
    if (arg1 != 0) {
        func_100111C8(arg1);
    }
}

extern f32 D_800A8AF8;
struct225 *func_151602C0(Header *, Header2 *, s32, s32, s32, s32, u8, u8, s32, u8, s32);
typedef struct { f32 first, second, third, fourth, fifth, sixth, seventh, eighth; } EffectConfig1519C09C;
/* Build a configured effect and retain its owner pointer. */
struct225 *func_1519C09C(void *owner, f32 *position, u8 a, u8 b, u8 c, u8 d, u8 priority, s32 userData) {
    struct225 *result;
    Header header;
    Header2 coords;
    void *savedOwner;
    EffectConfig1519C09C config;
    savedOwner = owner;
    config.first = 35.0f;
    config.second = 5.0f;
    header.unk0 = 2;
    header.unk1 = 2;
    header.unk2 = 300;
    header.unk4 = 0x22;
    config.third = 110.0f;
    config.fourth = 1.0f;
    config.fifth = 0.0f;
    config.sixth = 7.0f;
    config.seventh = D_800A8AF8;
    config.eighth = 127.0f;
    coords.unk0 = (s32)position[0];
    coords.unk4 = (s32)position[1];
    coords.unk8 = (s32)position[2];
    result = func_151602C0(&header, &coords, a, b, c, d, 255, 0, 0x24, priority, userData);
    if (result != 0) {
        memcpy((u8 *)result + 0x18, &config, 0x20);
        memcpy((u8 *)result + 0x38, &savedOwner, 4);
    }
    return result;
}


s32 func_1519C200(s32 arg0) {
    func_1519C258(arg0);
    func_151617C4(arg0);
}

s32 func_1519C22C(s32 arg0) {
    func_1519C258(arg0);
    func_151617E4(arg0);
}

void func_1519C258(u8 *arg0) {
    u8 *temp_v0;

    temp_v0 = *(u8 **)(*(u8 **)(arg0 + 0x38) + 0x98);
    *(s32 *)(temp_v0 + 0x148) = 0;
}

extern f32 D_800BE9A8;

typedef struct {
    struct17 velocity;
    struct17 endVelocity;
    f32 acceleration;
    f32 damping;
    f32 endDamping;
} SegmentMotion1519C26C;

/* Update both endpoints from their initial velocities and damped changes. */
s32 func_1519C26C(u8 *record) {
    SegmentMotion1519C26C *motion = (SegmentMotion1519C26C *)(record + 0x110);
    struct17 oldStart;
    struct17 oldEnd;
    struct17 startChange;
    struct17 endChange;
    f32 stepSquared;

    stepSquared = D_800BE9A4 * D_800BE9A4;
    oldStart = motion->velocity;
    oldEnd = motion->endVelocity;
    motion->velocity.unk4 += motion->acceleration * D_800BE9A4;
    motion->endVelocity.unk4 += motion->acceleration * D_800BE9A4;

    {
        s32 ticks = D_800BE9E4;
        while (ticks > 0) {
            motion->velocity.unk0 *= motion->damping;
            motion->velocity.unk4 *= motion->damping;
            motion->velocity.unk8 *= motion->damping;
            motion->endVelocity.unk0 *= motion->endDamping;
            motion->endVelocity.unk4 *= motion->endDamping;
            motion->endVelocity.unk8 *= motion->endDamping;
            ticks--;
        }
    }

    startChange.unk0 = (motion->velocity.unk0 - oldStart.unk0) * D_800BE9A8;
    startChange.unk4 = (motion->velocity.unk4 - oldStart.unk4) * D_800BE9A8;
    startChange.unk8 = (motion->velocity.unk8 - oldStart.unk8) * D_800BE9A8;
    endChange.unk0 = (motion->endVelocity.unk0 - oldEnd.unk0) * D_800BE9A8;
    endChange.unk4 = (motion->endVelocity.unk4 - oldEnd.unk4) * D_800BE9A8;
    endChange.unk8 = (motion->endVelocity.unk8 - oldEnd.unk8) * D_800BE9A8;

    *(f32 *)(record + 0x34) += oldStart.unk0 * D_800BE9A4 + 0.5f * startChange.unk0 * stepSquared;
    *(f32 *)(record + 0x38) += oldStart.unk4 * D_800BE9A4 + 0.5f * startChange.unk4 * stepSquared;
    *(f32 *)(record + 0x3C) += oldStart.unk8 * D_800BE9A4 + 0.5f * startChange.unk8 * stepSquared;
    *(f32 *)(record + 0x40) += oldEnd.unk0 * D_800BE9A4 + 0.5f * endChange.unk0 * stepSquared;
    *(f32 *)(record + 0x44) += oldEnd.unk4 * D_800BE9A4 + 0.5f * endChange.unk4 * stepSquared;
    *(f32 *)(record + 0x48) += oldEnd.unk8 * D_800BE9A4 + 0.5f * endChange.unk8 * stepSquared;
    return 1;
}

s32 func_1519C4E4(u8 *arg0) {
    Generated1C2C60Params *params = (void *)(arg0 + 0x110);
    s32 count = D_800BE9E4;
    s32 value;

    if (count > 0) {
        do {
            *(f32 *)(arg0 + 0x2C) = *(f32 *)(arg0 + 0x2C) -
                                    *(f32 *)(arg0 + 0x2C) * params->factor;
            *(f32 *)(arg0 + 0x30) = *(f32 *)(arg0 + 0x30) -
                                    *(f32 *)(arg0 + 0x30) * params->factor;
            count--;
        } while (count > 0);
    }

    if (*(s16 *)(arg0 + 0x1C) < params->limit) {
        value = *(s16 *)(arg0 + 0x1C) * (u32)params->scale;
        if (value < arg0[0x5C]) {
            arg0[0x5C] = value;
        }
    }
    return 1;
}

void func_151D5D60(void *, s16, s32, Vtx **, u8 *);
f32 *func_15144B34(s32);
void func_15145548(struct17 *, struct17 *, struct17 *, struct17 *, f32 *);
f32 sqrtf(f32);

/* Build a camera-facing quad along the interpolated segment for this view. */
Vtx *func_1519C56C(u8 *actor, s16 view) {
    Vtx *cursor, *first;
    f32 *camera;
    struct17 delta, end, ray, offset;
    struct17 closest;
    f32 parameter, magnitude;
    u8 fresh;

    func_151D5D60(actor + 0x100, view, 0x40, &cursor, &fresh);
    first = cursor;
    if (cursor != NULL) {
        if (fresh) {
            memcpy(*(u8 **)(actor + 0x100 + view * 4), actor + 0xC0, 0x40);
            memcpy(*(u8 **)(actor + 0x100 + view * 4) + 0x40, actor + 0xC0, 0x40);
        }
    } else {
        return NULL;
    }

    camera = func_15144B34(view);
    delta.unk0 = *(f32 *)(actor + 0x40) - *(f32 *)(actor + 0x34);
    delta.unk4 = *(f32 *)(actor + 0x44) - *(f32 *)(actor + 0x38);
    delta.unk8 = *(f32 *)(actor + 0x48) - *(f32 *)(actor + 0x3C);
    end.unk0 = delta.unk0 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x34);
    end.unk4 = delta.unk4 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x38);
    end.unk8 = delta.unk8 * *(f32 *)(actor + 0x30) + *(f32 *)(actor + 0x3C);
    delta.unk0 = end.unk0 - *(f32 *)(actor + 0x34);
    delta.unk4 = end.unk4 - *(f32 *)(actor + 0x38);
    delta.unk8 = end.unk8 - *(f32 *)(actor + 0x3C);

    func_15145548((struct17 *)(actor + 0x34), &delta, (struct17 *)camera, &closest, &parameter);
    ray.unk0 = closest.unk0 - camera[0];
    ray.unk4 = closest.unk4 - camera[1];
    ray.unk8 = closest.unk8 - camera[2];
    offset.unk0 = delta.unk4 * ray.unk8 - ray.unk4 * delta.unk8;
    offset.unk4 = delta.unk8 * ray.unk0 - ray.unk8 * delta.unk0;
    offset.unk8 = delta.unk0 * ray.unk4 - ray.unk0 * delta.unk4;
    magnitude = offset.unk0 * offset.unk0 + offset.unk4 * offset.unk4 + offset.unk8 * offset.unk8;
    if (magnitude != 0.0f) {
        f32 scale = *(f32 *)(actor + 0x2C) / sqrtf(magnitude);
        offset.unk0 *= scale;
        offset.unk4 *= scale;
        offset.unk8 *= scale;
    } else {
        offset.unk0 = 0.0f;
        offset.unk4 = 0.0f;
        offset.unk8 = 0.0f;
    }

    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) + offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) + offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) + offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(*(f32 *)(actor + 0x34) - offset.unk0);
    cursor->v.ob[1] = (s32)(*(f32 *)(actor + 0x38) - offset.unk4);
    cursor->v.ob[2] = (s32)(*(f32 *)(actor + 0x3C) - offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(end.unk0 - offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 - offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 - offset.unk8);
    (cursor++)->v.flag = 0;
    cursor->v.ob[0] = (s32)(end.unk0 + offset.unk0);
    cursor->v.ob[1] = (s32)(end.unk4 + offset.unk4);
    cursor->v.ob[2] = (s32)(end.unk8 + offset.unk8);
    cursor->v.flag = 0;
    return first;
}

/* Compare the current owner ID with either retained descriptor ID. */
s32 func_1519C910(u8 *owner) {
    u8 *descriptor = *(u8 **) (owner + 0x98);
    u8 *object = *(u8 **) descriptor;

    if (*(u32 *) (descriptor + 0x158) != *(u16 *) (object + 0x84)) {
        if (*(u32 *) (descriptor + 0x15C) != *(u16 *) (object + 0x84)) {
            return 0;
        }
    }
    return 1;
}

s32 func_1519C948(u8 *arg0) {
    func_1519CDB0(arg0, 0.25f, 0x1C);
    return 0;
}

s32 func_1519C970(u8 *arg0) {
    func_1519CDB0(arg0, 0.5f, 0x1D);
    return 0;
}

s32 func_1519C998(u8 *arg0) {
    func_1519CDB0(arg0, 0.2f, 0x1D);
    return 0;
}

extern f32 D_800A8B04, D_800A8B08, D_800A8B0C;
extern f32 D_800A8B10, D_800A8B14, D_800A8B18, D_800A8B1C, D_800A8B20;
extern f32 D_800A8B24, D_800A8B28, D_800A8B2C, D_800A8B30, D_800A8B34;
extern f32 D_800A8B38, D_800A8B3C, D_800A8B40, D_800A8B44, D_800A8B48;
extern f32 D_800A8B4C, D_800A8B50, D_800A8B54, D_800A8B58, D_800A8B5C;
extern f32 D_800A8B60, D_800A8B64, D_800A8B68, D_800A8B6C, D_800A8B70;

/* Expiration callback 7 carries the last eight bytes into the new effect. */
void func_1519C9C4(struct260 *object) {
    struct127 *actor;
    EffectInput151994B8 preset;
    u8 *created;
    u8 *payload;
    u8 pad[8];

    actor = *(struct127 **)((u8 *)object + 0x28);
    preset.header.owner = actor;
    preset.header.ownerId = actor->unique_id;
    preset.header.matrixIndex = 9;
    preset.header.localPoint.axis[0] = 7.0f;
    preset.header.localPoint.axis[1] = -147.0f;
    preset.header.localPoint.axis[2] = 54.0f;
    preset.header.localEnd.axis[0] = 7.0f;
    preset.header.localEnd.axis[1] = -228.0f;
    preset.header.localEnd.axis[2] = 80.0f;
    preset.header.field20[0] = D_800A8B04;
    preset.header.field20[1] = D_800A8B08;
    preset.header.field20[2] = D_800A8B0C;
    preset.header.field3C[0] = D_800A8B10;
    preset.header.field20[3] = D_800A8B14;
    preset.header.field20[4] = D_800A8B18;
    preset.header.initialValue = 200;
    preset.header.field3C[1] = -234.0f;
    preset.header.field3C[2] = D_800A8B1C;
    preset.header.setupIndex = -1;
    preset.header.field35 = 0;
    preset.header.field36 = -1;
    preset.header.soundIndex = 0;
    preset.header.field38 = 0;
    preset.header.field39 = 0;
    preset.header.field48 = 0;
    preset.count = 15;
    preset.flags = 15;
    preset.childA = 60;
    preset.childB = 255;
    preset.childC = 235;
    preset.childD = 82;
    preset.first.field58[0] = D_800A8B20;
    preset.first.field58[1] = D_800A8B24;
    preset.first.field60[0] = 20;
    preset.first.field60[1] = 13;
    preset.first.field64[0] = D_800A8B28;
    preset.first.field64[2] = D_800A8B2C;
    preset.first.field64[1] = D_800A8B30;
    preset.first.field64[3] = D_800A8B34;
    preset.first.field64[4] = D_800A8B38;
    preset.first.field64[5] = D_800A8B3C;
    preset.first.field64[6] = D_800A8B40;
    preset.first.field64[7] = D_800A8B44;
    preset.first.field64[8] = D_800A8B48;
    preset.first.field64[9] = D_800A8B4C;
    preset.first.field8C[0] = 12;
    preset.first.field8C[1] = 21;
    preset.first.field90 = D_800A8B50;
    preset.first.field94[0] = 100;
    preset.first.field94[1] = 80;
    preset.first.field98 = D_800A8B54;
    preset.second.field9C[0] = 7.0f;
    preset.second.field9C[1] = -218.0f;
    preset.second.field9C[2] = 150.0f;
    preset.second.field9C[3] = D_800A8B58;
    preset.second.field9C[4] = D_800A8B5C;
    preset.second.fieldB0[0] = 4;
    preset.second.fieldB0[1] = 3;
    preset.second.fieldB8[0] = 50;
    preset.second.fieldB8[1] = 21;
    preset.second.fieldBC[0] = 4.0f;
    preset.second.fieldBC[1] = 6.0f;
    preset.second.fieldBC[2] = 0.1f;
    preset.second.fieldBC[3] = 0.1f;
    preset.second.fieldBC[4] = 50.0f;
    preset.second.fieldBC[5] = D_800A8B60;
    preset.second.fieldBC[6] = D_800A8B64;
    preset.second.fieldD8[0] = 80;
    preset.second.fieldD8[1] = 175;
    preset.second.fieldD8[2] = 22;
    preset.second.fieldD8[3] = 11;
    preset.third.fieldE0[0] = 7.0f;
    preset.third.fieldE0[1] = -218.0f;
    preset.third.fieldE0[2] = 150.0f;
    preset.third.fieldE0[3] = 0.05f;
    preset.third.fieldE0[4] = D_800A8B68;
    preset.third.fieldF4[0] = 60;
    preset.third.fieldF4[1] = 20;
    preset.third.fieldF4[2] = 155;
    preset.third.fieldF4[3] = 100;
    preset.third.fieldFC[0] = 134.0f;
    preset.third.fieldFC[1] = 120.0f;
    preset.third.fieldFC[2] = 0.05f;
    preset.third.fieldFC[3] = D_800A8B6C;
    preset.third.fieldFC[4] = 43.0f;
    preset.third.fieldFC[5] = -0.25f;
    preset.third.fieldFC[6] = D_800A8B70;
    preset.third.field118[0] = 23;
    preset.third.field118[1] = 11;
    created = func_151994B8(8, &preset, ((u8 *)object)[0xC], ((u8 *)object)[1]);
    if (created != NULL) {
        payload = *(u8 **)(created + 0x98);
        memcpy(payload + 0x158, (u8 *)object + 0x30, 8);
    }
}

void func_1519CD64(u8 *arg0) {
    u8 *temp_v0 = *(u8 **) (arg0 + 0x28);

    if ((*(s32 *) (temp_v0) == 0) || (*(u8 *) (temp_v0 + 4) == 0xFF) ||
        (*(u8 *) (arg0 + 0x2C) != *(u8 *) (temp_v0 + 0x3B))) {
        *(s16 *) (arg0 + 0xE) = -1;
        *(u8 *) (arg0 + 0xD) |= 1;
    }
}

extern s32 func_1505D1C4(f32 x, f32 y, f32 z, s32 effect, s32 ownerIndex, u16 ownerId, s32 arg6, s32 arg7);

/* Submit one interpolated effect sample for each eligible reverse path segment. */
void func_1519CDB0(u8 *actor, f32 spacingScale, s32 effect) {
    u8 *context = *(u8 **)(actor + 0x98);
    u8 *records = *(u8 **)(actor + 0x94);
    f32 *previous = (f32 *)(actor + 0x10);
    s32 index;
    s32 ownerIndex;
    f32 spacing;
    f32 accumulated;
    f32 nextSample;
    f32 length;
    f32 fraction;
    f32 x;
    f32 y;
    f32 z;

    if (*(s8 *)(actor + 0x2C) >= 2) {
        f32 zero = 0.0f;
        accumulated = zero;
        spacing = *(f32 *)(context + 0x14C) * spacingScale;
        index = *(s8 *)(actor + 0x2E);
        nextSample = zero;
        do {
            index--;
            if (index < 0) {
                index = *(u8 *)(actor + 0x25) - 1;
            }
            {
                u8 *record;
                u8 *owner;
                record = records + index * 0x28;
                length = *(f32 *)(record + 0x1C);
                accumulated += length;
                if (nextSample <= accumulated) {
                    owner = *(u8 **)context;
                    fraction = (accumulated - nextSample) / length;
                    ownerIndex = (s32)((u32)owner - (u32)D_800CC2D0) / 0x32C;
                    x = (previous[0] - *(f32 *)record) * fraction + *(f32 *)record;
                    y = (previous[1] - *(f32 *)(record + 4)) * fraction +
                        *(f32 *)(record + 4);
                    z = (previous[2] - *(f32 *)(record + 8)) * fraction +
                        *(f32 *)(record + 8);
                    func_1505D1C4(x, y, z, effect, ownerIndex, *(u16 *)(owner + 0x76), 0, 0);
                    nextSample += spacing;
                }
                previous = (f32 *)record;
            }
        } while (index != *(s8 *)(actor + 0x2D));
    }
}

/* Keep the segment literals after the proximity and expiration pools.
 * Retail passes through the untouched bytes of both packets. */
typedef struct {
    f32 widthScale, heightScale;
    s16 lifetime, lifetimeRange;
} RingSpawnPreset15198110;

typedef struct {
    u8 kind, retained01;
    s16 mode, lifetime;
    u8 retained06[2];
    s32 field08, field0C;
    u8 red, green, blue, alpha;
    f32 width, height;
    EffectPoint15196438 start, end;
    f32 field34, speed, field3C;
    s32 flags;
    u8 subtype, opacity, retained46[18];
} RingSpawnRequest15198110;

typedef struct {
    f32 startWidth, endWidth, width;
    f32 startHeight, endHeight, field14, height;
    s16 field1C, field1E;
    f32 startValue, endValue;
    u8 retained28[4];
    s16 field2C;
    u8 retained2E[2];
    EffectPoint15196438 startVelocity, endVelocity;
    f32 scale, field4C, field50, field54;
    s16 field58, field5A;
} RingSpawnMotion15198110;

extern RingSpawnPreset15198110 D_800A8710[];
extern f32 D_800A8AB8, D_800A8ABC, D_800A8AC0;
extern f32 D_800A8AC4, D_800A8AC8, D_800A8ACC, D_800A8AD0, D_800A8AD4;
void *func_1513D524(void *, u8, u8, u8, u8, u8, s32, u8, s32);

/* Emit offset copies of the segment from the next ring point to this one. */
void func_15198110(u8 *owner, s32 index) {
    EffectPayload15196438 *payload;
    EffectRecord15196748 *records;
    RingSpawnPreset15198110 *preset;
    s32 cursor;

    payload = *(EffectPayload15196438 **)(owner + 0x98);
    records = *(EffectRecord15196748 **)(owner + 0x94);
    preset = &D_800A8710[payload->field69];
    /* Mark this entry even if the next slot is the ring boundary. */
    payload->field70 += payload->field6C;
    records[index].field21 = 1;
    cursor = index + 1;
    if (index == owner[0x25] - 1) {
        cursor = 0;
    }
    if (payload->field70 > 1.0f && cursor != *(s8 *)(owner + 0x2E)) {
        RingSpawnRequest15198110 request;
        RingSpawnMotion15198110 motion;
        u8 yaw, pitch;
        f32 yawQuarter, yawValue, pitchQuarter, pitchValue;
        f32 radius, x, y, z;
        void *created;

        request.field08 = 0;
        motion.startValue = 25137.0f;
        motion.endValue = 6733.0f;
        motion.field2C = 0;
        request.field0C = (motion.startValue + motion.endValue) * 0.5f;
        motion.scale = payload->firstScale;
        motion.field4C = D_800A8AB8;
        motion.field50 = D_800A8ABC;
        motion.field54 = D_800A8AC0;
        motion.field58 = 8;
        motion.field5A = 32;
        motion.startWidth = preset->widthScale * D_800A8AC4;
        motion.endWidth = preset->widthScale * D_800A8AC8;
        motion.field1C = 0;
        request.width = (motion.startWidth + motion.endWidth) * 0.5f;
        motion.width = request.width;
        motion.startHeight = preset->heightScale * D_800A8ACC;
        motion.endHeight = preset->heightScale * D_800A8AD0;
        motion.field14 = preset->heightScale * D_800A8AD4;
        motion.field1E = 0;
        request.height = (motion.startHeight + motion.endHeight) * 0.5f;
        motion.height = request.height;
        request.field34 = 1.0f;
        request.speed = 0.0f;
        request.field3C = 1.0f;
        request.flags = 0x40000001;
        request.subtype = 255;
        request.opacity = 255;
        if (func_150ADA20() & 1) {
            request.kind = 19;
        } else {
            request.kind = 20;
        }
        request.red = 0;
        request.green = 0;
        request.blue = 0;
        request.alpha = 104;
        request.mode = 0x301;
        motion.startVelocity = *(EffectPoint15196438 *)records[cursor].velocity;
        motion.endVelocity = *(EffectPoint15196438 *)records[index].velocity;
        do {
            yaw = func_150ADA20() & 0xFF;
            pitch = func_150ADA20() & 0xFF;
            yawQuarter = func_151423D8(yaw - 64);
            yawValue = func_151423D8(yaw);
            pitchQuarter = func_151423D8(pitch - 64);
            pitchValue = func_151423D8(pitch);
            radius = records[cursor].size * 0.8f;
            request.lifetime = (u32)func_150ADA20() % (preset->lifetimeRange + 1) + preset->lifetime;
            x = radius * pitchValue * yawQuarter;
            y = -radius * pitchQuarter;
            z = radius * pitchValue * yawValue;
            request.start.axis[0] = records[cursor].point.axis[0] + x;
            request.start.axis[1] = records[cursor].point.axis[1] + y;
            request.start.axis[2] = records[cursor].point.axis[2] + z;
            request.end.axis[0] = records[index].point.axis[0] + x;
            request.end.axis[1] = records[index].point.axis[1] + y;
            request.end.axis[2] = records[index].point.axis[2] + z;
            created = func_1513D524(&request, 10, 11, 0, 9,
                                   ((func_150ADA20() & 1) ? 1 : 0) | 2,
                                   sizeof(motion), 255, 0);
            if (created != NULL) {
                memcpy((u8 *)created + 0x110, &motion, sizeof(motion));
            }
            /* A failed allocation still consumes one emission. */
            payload->field70 -= 1.0f;
        } while (payload->field70 > 1.0f);
    }
}
