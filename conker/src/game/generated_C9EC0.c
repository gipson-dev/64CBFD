#include <ultra64.h>
#include "structs.h"
void func_150BD070(u8 slot, s32 context);
void func_150DECC0(struct17 *point, u8 slot, s32 context);

struct struct127;
extern u8 D_800D9920;
s32 func_150EB8C4(void);
void func_150F9720(u8);
void func_151616D0(u8, u8, s32);
struct struct127 *func_1505EEF4(s32);
void func_150D5A6C(struct struct127 *, u8, s32);
s32 func_150F6DB0(u8 *);
void func_151CD394(s32);
void func_150E35DC(s32);
void func_150B3DD0(void);
s32 func_150C5C9C(s32);
void func_150C522C(void);
void func_151D2718(s32);

extern s32 D_8008743C[];
extern u8 *D_800D2FB0;
extern u8 D_800D2E70[];

/* Non-matching placeholders for the text-only asm slice asm/C9EC0.s. */

void func_1509CCB4();
void func_1509CE64(u16 *dependency, void (*visit)(s32));

extern u8 D_8008743A[];

typedef struct {
    s32 field0;
    s32 field4;
    u16 field8;
    u8 padA[0xA];
} GeneratedC9EC0Entry;

extern GeneratedC9EC0Entry D_80087430[];
extern GeneratedC9EC0Entry D_80088420[];

s32 func_1509CA10(register s32 arg0) {
    return D_80087430[arg0].field0;
}

u16 func_1509CA30(register s32 arg0) {
    return D_80087430[arg0].field8;
}

s32 func_1509CA50(s32 arg0) {
    return *(u16 *) (D_8008743A + arg0 * 0x14) & 0xFFF;
}

s32 func_1509CA78(register s32 arg0) {
    return D_80087430[arg0].field4;
}

/* Find the first active record whose masked key equals the requested value. */
s32 func_1509CA98(u32 key) {
    s32 index = 0;
    /* IDO schedules the cursor with the loop bounds on this line. */
    GeneratedC9EC0Entry *entry = D_80087430; do {
        if (entry[0].field0 != 0 &&
            ((u32)entry[0].field4 & 0x1FFFFFFF) + 1 == key) {
            return index;
        }
        if (entry[1].field0 != 0 &&
            ((u32)entry[1].field4 & 0x1FFFFFFF) + 1 == key) {
            return index + 1;
        }
        if (entry[2].field0 != 0 &&
            ((u32)entry[2].field4 & 0x1FFFFFFF) + 1 == key) {
            return index + 2;
        }
        if (entry[3].field0 != 0 &&
            ((u32)entry[3].field4 & 0x1FFFFFFF) + 1 == key) {
            return index + 3;
        }
        index += 4;
        entry += 4;
    } while (index != 204);
    return 204;
}

s32 func_1509CB68(void) {
    GeneratedC9EC0Entry *end = D_80088420;
    s32 count = 0;
    GeneratedC9EC0Entry *entry = D_80087430;

    do {
        if (entry[0].field0 != 0) {
            count++;
        }
        if (entry[1].field0 != 0) {
            count++;
        }
        if (entry[2].field0 != 0) {
            count++;
        }
        if (entry[3].field0 != 0) {
            count++;
        }
        entry += 4;
    } while (entry != end);

    return count;
}

extern u8 *D_800D2E4C;

/* Require every dependency to be recursively ready and marked active. */
s32 func_1509CBD4(s32 index) {
    u16 *initial = *(u16 **)((u8 *)D_8008743C + index * 20);
    u16 *dependency;
    s32 child;
    s32 result;
    if ((child = *initial) != 0xFFFF) {
        dependency = initial;
        do {
            result = func_1509CBD4(child);
            child = *dependency;
            if (!(D_800D2E4C[child >> 3] & (1 << (child & 7))) || result == 0) { return 0; }
            child = *++dependency;
        } while (child != 0xFFFF);
    }
    return 1;
}

void func_1509CC94(s32 arg0) {
    func_1509CCB4(arg0);
}

void func_1509CCB4(s32 arg0) {
    func_1509CE64(*(u16 **) ((u8 *) D_8008743C + arg0 * 20), func_1509CCB4);
}

typedef struct {u16 *entries;u8 reserved[16];} DependencyActivationRow;
extern DependencyActivationRow D_80087440[];
extern u8 *D_800D2E4C;
extern u8 D_800D2E70[];
void func_1509CCB4(s32);
/* Mark every listed dependency active and count newly activated callbacks. */
s32 func_1509CCF4(s32 index) {
    u16 *entry = D_80087440[index].entries;
    u16 resource;
    s32 count = 0;
    if ((resource = *entry) != 0xFFFF) {
        do {
            D_800D2E4C[resource >> 3] |= 1 << (resource & 7);
            if (D_800D2E70[*entry] != 3) {
                D_800D2E70[*entry] = 3;
                func_1509CCB4(*entry);
                count++;
            }
            resource = *++entry;
        } while (resource != 0xFFFF);
    }
    return count;
}

// Matched with guarded loop-invariant allocation normalization.
void func_1509CDDC(s32 arg0) {
    s32 changes;
    s32 index;
    u8 *state;

    func_1509CCF4(arg0);
    do {
        changes = 0;
        state = D_800D2E70;
        index = 0;
        do {
            if (*state == 3) {
                changes += func_1509CCF4(index);
            }
            index++;
            state++;
        } while (index != 0xCC);
    } while (changes != 0);
}

/* Visit a sentinel-terminated dependency list, then mark each live entry. */
void func_1509CE64(u16 *dependency, void (*visit)(s32)) {
    s32 index;
    u16 *cursor;
    if (*dependency != 0xFFFF) {
        index = *dependency;
        cursor = dependency;
        do {
            visit(index);
            D_800D2E70[*cursor] = 3;
            index = *cursor++;
            D_800D2E4C[index >> 3] |= 1 << (index & 7);
            index = *cursor;
        } while (index != 0xFFFF);
    }
}

void *func_1502B6BC(s32 *, s32, s32 *, s32, ...);
/* Relocate every list, including its final flagged pair, and publish the last index.
 * Inner bases remain live through the global; the outer cursor keeps the load result. */
s32 func_1509CF28(s32 resource, u32 *lastIndex) {
    u32 index;
    u32 offset;
    u8 *cursor;
    u32 count;
    u8 *loaded;
    u32 *pair;
    u32 *record;
    s32 finished;

    count = 0;
    D_800D2FB0 = func_1502B6BC(NULL, 0, (s32 *)&count, 3, 8, 0, resource);
    loaded = D_800D2FB0;
    if (loaded == NULL) {
        *lastIndex = 0;
        return 0;
    }
    *(u32 *)(loaded + 4) = count - 1;
    *lastIndex = count - 1;
    cursor = loaded;
    index = 1;
    offset = 8;
    if (count >= 2) {
        do {
            finished = 0;
            pair = (u32 *)*(u32 *)(D_800D2FB0 + offset);
            do {
                pair[0] += *(u32 *)(D_800D2FB0 + offset);
                if (pair[1] & 0x80000000U) finished = 1;
                pair[1] &= 0x0FFFFFFF;
                pair += 2;
            } while (finished == 0);
            record = (u32 *)*(u32 *)(cursor + 8);
            record[3] = (record[3] & 0x0FFFFFFF) >> 1;
            cursor += 8;
            offset += 8;
            index++;
        } while (index < count);
    }
    return 1;
}

// Matched with guarded call-argument lifetime normalization.
void func_1509D054(void) {
    if (D_800D2FB0 != NULL) {
        u8 *table = D_800D2FB0;
        func_10004074(table);
        D_800D2FB0 = NULL;
    }
}

s32 func_1509D08C(s32 unused, s32 index, s32 *first, s32 *second) {
    u8 *base = D_800D2FB0;
    u8 *entry = (u8 *)((u32)base + (u32)index * 8);
    u8 *record;
    s16 *dependency;
    u32 count;
    u32 position;

    if (base == NULL) {
        if (first != NULL) {
            *first = 0xBF;
        }
        if (second != NULL) {
            *second = 0;
        }
        return 0;
    }

    record = *(u8 **)(entry + 8);
    if (record == NULL) {
        if (first != NULL) {
            *first = 0xBF;
        }
        if (second != NULL) {
            *second = 0;
        }
        return 0;
    }

    if (first != NULL) {
        *first = **(s16 **)(record + 8);
        record = *(u8 **)(entry + 8);
    }
    if (second != NULL) {
        *second = **(s16 **)record;
        record = *(u8 **)(entry + 8);
    }

    position = 0;
    count = *(u32 *)(record + 0xC);
    if (count != 0) {
        dependency = *(s16 **)(record + 8);
        do {
            position++;
            if ((D_800D2E4C[*dependency >> 3] & (1 << (*dependency & 7))) == 0) {
                return 0;
            }
            dependency++;
        } while (position < count);
    }
    return 1;
}

u8 *func_15083E90(u8 selector);
void *func_150F6DE4(u8 *owner);
s32 func_1514EC1C(s32 object, s32 ownerAddress, s16 key);
void *func_1518F51C(void *object, u8 variant, s16 mode, s8 first, s8 second, s8 third, u8 value,
                    s32 extraBytes, u8 channel, s32 context);
extern u8 D_800CC2D0[];

void func_151557FC(s32, s32, float);
extern u8 D_8009F0D0;
typedef struct HeightResult71820 {
    float height;
    s16 vertices[9];
    s16 pad16;
    unsigned metadata;
    u8 flags, state;
    unsigned short pad1E;
    s32 value;
} HeightResult71820;
s32 func_15046C80(float *, unsigned short, float, HeightResult71820 *);
s32 func_150E32D0(s32, s32, s32, s32, s32, float);
s32 func_150E3414(s32, s32, s32, s32, s32, s32, u8 *, s32, float);
/* Dispatch script commands. Cases 4 through 6 encode nonzero effect handles. */
s32 func_1509D180(s32 command, s32 *record) {
    s32 result = 0;
    struct struct127 *actor;
    struct struct127 *actor47, *actor46, *actor42;
    HeightResult71820 hit;
    float position[3];
    float direction[3];
    struct struct127 *target;
    struct struct127 *owner;
    float above[3];

    switch (command) {
    case 51:
        func_150BD070(255, 1);
        break;
    case 49:
        func_150FAD28();
        break;
    case 48:
        func_150FAA40(255, 1);
        break;
    case 47:
        actor47 = func_1505EEF4(record[1] & 4095);
        if (actor47)
            func_15108120(actor47, 255, 1);
        break;
    case 46:
        actor46 = func_1505EEF4(record[1] & 4095);
        if (actor46)
            func_150ECC00(actor46, 255, 1);
        break;
    case 44:
        func_150FAD78();
        break;
    case 42:
        actor42 = func_1505EEF4(record[1] & 4095);
        if (actor42)
            func_150FCFD4(actor42, 255, 1);
        break;
    case 43:
        func_150E0300();
        break;
    case 37:
        func_151557FC(record[1] & 4095, 120, (float)record[2]);
        break;
    case 36:
        owner = func_1505EEF4(record[1] & 4095);
        if (owner)
            func_1514EC1C((s32)func_150F6DE4((u8 *)owner), (s32)owner, 27);
        break;
    case 34: /* Cast down at the script X/Z coordinates and pass the hit triangle. */
        hit.height = -10000.f;
        hit.metadata = 0;
        hit.flags = 0;
        hit.state = 0;
        hit.value = 0;
        position[0] = record[1];
        position[1] = 20000.f;
        position[2] = record[2];
        if (func_15046C80(position, 0, hit.height, &hit)) {
            position[1] = hit.height;
            direction[0] = 0;
            direction[1] = -1;
            direction[2] = 0;
            func_151BFE84(hit.vertices, position, direction, 1, 255, 1);
        }
        break;
    case 35:
        actor = func_1505EEF4(record[1] & 4095);
        func_15136C3C(actor, 1, 1, 1, 1, 0, 255, 1);
        break;
    case 33:
        target = func_1505EEF4(record[1] & 4095);
        if (target) {
            above[0] = *(f32 *)((u8 *)target + 20);
            above[1] = *(f32 *)((u8 *)target + 24) + 50.f;
            above[2] = *(f32 *)((u8 *)target + 28);
            func_151C0098(above, target, 1, 255, 1);
        }
        break;
    case 27:
        func_150FCA30();
        break;
    case 24: {
        u8 *source;
        u8 types[1]; /* Retail initializes one variant. The script supplies the index. */
        types[0] = D_8009F0D0;
        source = func_15083E90((u8)record[1]);
        func_1518F51C(source, types[record[2]], (s16)record[3], -1, -1, -1, 0, 0, 255, 1);
        break;
    }
    case 20:
        func_150E1060((u8)record[1], 255, 1);
        break;
    case 18:
        func_151CD35C(record[1]);
        break;
    case 16:
        func_1000E7A0(16, 0);
        func_151616D0(22, 31, 0);
        break;
    case 0: {
        struct struct127 *recipient = func_1505EEF4(record[1] & 4095);
        func_150B53D0(recipient, (s16)record[2], 255, 1);
        break;
    }
    case 1:
        func_150BEF7C(record[1]);
        return 1;
    case 2:
        D_800D9920 = 1;
        break;
    case 3:
        func_15178EFC(record[1]);
        break;
    case 4:
        result = func_150E3208(record[1], record[2], record[3], record[4], record[5], record[6], record[7],
                               record[8]);
        if (result)
            result = ((u32)result << 6) | 0xe004;
        break;
    case 5: {
        struct struct127 *attachedActor;
        attachedActor = func_1505EEF4(record[4] & 4095);
        if (attachedActor) {
            result = func_150E32D0(record[1], record[2], record[3], (s32)attachedActor, record[5],
                                   (float)record[7]);
            if (result)
                result = ((u32)result << 6) | 0xe004;
            return result;
        }
        break;
    }
    case 6:
        result = func_150E3414(record[1], record[2], record[3], record[4], record[5], record[6], D_800CC2D0,
                               record[7], (float)record[8]);
        if (result)
            result = ((u32)result << 6) | 0xe004;
        break;
    case 7: /* Selector 999 supplies explicit coordinates. */ {
        s32 key;
        struct17 point;
        s32 unused; /* Preserve the retail stack slot below the position vector. */
        key = record[1];
        if (key == 999) {
            point.unk0 = record[2];
            point.unk4 = record[3];
            point.unk8 = record[4];
            func_150DECC0(&point, 255, 1);
        } else
            func_150E81A8((u8)key, 255, 1);
        break;
    }
    case 15:
        func_150E8930();
        break;
    case 19:
        func_151D26C0((s16)record[1]);
        break;
    case 22:
        func_151616D0(35, 39, 0);
        func_151616D0(36, 39, 0);
        break;
    case 23:
        func_15163A60((u8)record[1], 255, 1);
        break;
    case 32: {
        func_150D5A6C(func_1505EEF4(record[1] & 4095), 255, 1);
        break;
    }
    }
    return result;
}

/* Dispatch script actions; only the null-actor return explicitly defines a C result. */
s32 func_1509D780(s32 command, u8 *record) {
    struct struct127 *actor;

    switch (command) {
        case 41:
            func_150EB8C4();
            break;
        case 39:
            func_150F9720(record[7]);
            break;
        case 38:
            func_151616D0(0x29, 0x18, 0);
            break;
        case 36:
            actor = func_1505EEF4(*(u32 *)(record + 4) & 0xFFF);
            if (actor != NULL) {
                func_150F6DB0((u8 *)actor);
            }
            break;
        case 26:
            func_151616D0(0x26, 0x18, 0);
            break;
        case 18:
            func_151CD394(*(s32 *)(record + 4));
            break;
        case 2:
            D_800D9920 = 0;
            break;
        case 4:
        case 5:
        case 6:
            func_150E35DC(command >> 6);
            break;
        case 8:
            func_150B3DD0();
            break;
        case 9:
            actor = func_1505EEF4(*(u32 *)(record + 4) & 0xFFF);
            if (actor == NULL) {
                return 0;
            }
            func_150C5C9C((s32)actor);
            break;
        case 10:
            func_150C522C();
            break;
        case 19:
            func_151D2718(*(s16 *)(record + 6));
            break;
        case 21:
            func_151616D0(0x20, 0x18, 0);
            break;
        case 22:
            func_151616D0(0x23, 0x28, 0);
            func_151616D0(0x24, 0x28, 0);
            break;
    }
}

void func_15197A7C(u8 *);
void func_151403A8(s32, u8);
void func_151645C4(u8);
void func_1515F170(s32, u8);
void func_151494E0(s32, u8);
void func_1516944C(s32, s32, u8);
s32 func_150DEC28(u8, u8);
extern u8 D_800A0960[][16];

/* Dispatch phase-dependent script actions. Only an invalid preset index
 * explicitly returns 1. The other paths leave the result unspecified. */
s32 func_1509D8FC(s32 command, s32 phase, s32 *args) {
    s32 reserved; /* Keep the two byte payloads in separate word slots. */
    u8 first[4];
    u8 second[4];
    struct { f32 value; u8 bytes[4]; } packet;
    s32 index;
    u8 channel, event;
    switch (command) {
        case 52:
            if (phase == 3) func_15197A7C((u8 *)func_1505EEF4(args[1] & 0xFFF));
            break;
        case 50:
            if (phase == 2) func_151403A8(0, 0x53);
            else if (phase == 3) func_151403A8(0, 0x54);
            break;
        case 45:
            func_151645C4(phase == 6);
            break;
        case 40:
            if (phase == 2) {
                func_1515F170(4, 1);
                func_1515F170(5, 0);
            } else if (phase == 3) {
                func_1515F170(4, 0);
                func_1515F170(5, 1);
            }
            break;
        case 31:
            if (phase == 5) {
                first[0] = args[2];
                func_151403A8((s32)first, 0x36);
            }
            /* Fall through to the phase-2 handler. */
        case 30:
            if (phase == 2) {
                second[0] = args[2];
                func_151494E0((s32)second, 0x34);
            }
            break;
        case 29:
            if (phase == 5) {
                packet.value = args[3];
                packet.bytes[0] = args[2];
                packet.bytes[1] = args[4];
                packet.bytes[2] = args[5];
                packet.bytes[3] = args[6];
                func_1516944C(0x35, (s32)&packet, 0x33);
            }
            break;
        case 28:
            if (phase == 5) {
                index = args[2];
                if (index < 0 || index >= 3) return 1;
                func_151494E0((s32)&D_800A0960[index], 0x32);
            }
            break;
        case 11: case 12: case 13: case 14:
            if ((command & 63) == 11) channel = 1;
            else if ((command & 63) == 12) channel = 2;
            else if ((command & 63) == 13) channel = 3;
            else if ((command & 63) == 14) channel = 4;
            else channel = 0;
            if (phase == 2) event = 0x17;
            else if (phase == 3) event = 0x18;
            else event = 0x17;
            func_151616D0(channel, event, 0);
            break;
        case 17:
            func_150DEC28((u8)args[2], phase == 3);
            break;
    }
}

typedef struct QueryNodeC9EC0 {
    u8 pad0[8];
    struct QueryNodeC9EC0 *next;
    u8 padC[0x3C];
    u8 kind;
} QueryNodeC9EC0;

typedef struct {
    QueryNodeC9EC0 *cells[104];
} QueryRowC9EC0;

extern u8 D_800DCE50[0x340];
extern u8 D_800A6060[];
void func_150E36BC(s32, s32 *, s32 *, s32 *);

/* Query the selected script value or scan the selected actor lists. */
s32 func_1509DBBC(s32 arg0, s32 arg1, s32 *arg2) {
    s32 x = 0, y = 0, z = 0;
    u8 row;
    s8 column;
    QueryNodeC9EC0 *node, *next;
    volatile s32 spare; /* Preserve the retail stack layout. */

    switch (arg0) {
        case 25:
            if (arg1 == 4) {
                for (row = 0; row < 2; row++) {
                    for (column = 0; column < 3; column++) {
                        node = ((QueryRowC9EC0 *)D_800DCE50)[row].cells[((s32 *)D_800A6060)[column]];
                        while (node != 0) {
                            next = node->next;
                            if (node->kind == 2) return 0;
                            node = next;
                        }
                    }
                }
                return 1;
            }
            break;
        case 4:
        case 5:
        case 6:
            if (arg1 == 0 || arg1 == 1) {
                if (arg0 >> 6) {
                    func_150E36BC(arg0 >> 6, &x, &y, &z);
                    if (arg1 == 0) y = ((u32)x << 16) | (z & 0xFFFF);
                    return y;
                }
            }
            break;
    }
    return 4;
}
