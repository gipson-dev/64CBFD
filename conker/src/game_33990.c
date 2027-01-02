#include <ultra64.h>

#include "functions.h"
#include "variables.h"

typedef union { u16 checksum; u8 bytes[0x70]; } SaveBlock33990;
extern SaveBlock33990 D_800BE2F0;
extern u8 D_800BE2F2;
extern u8 D_800BE2F3;
extern u8 D_800BE35A[126];
extern s8 D_800E0BE0[28];
extern s8 D_800E0BFC[];
extern u8 D_8002AC5C;
extern OSMesgQueue D_800BE900;
s32 func_151DCEF0(OSMesgQueue *, u8, void *, s32);

s32 func_151DD3A0(OSMesgQueue *, u8, u8 *, s32);
s32 func_151DD4E0(OSMesgQueue *, u8, u8 *);
extern u8 D_8008FE30;
void func_151DD9E4(void);
void func_151E7EF8(void);

/* Save page operations. */
void func_15006590(s32 page);
void func_15006BEC(s32 slot);
void func_1500707C(s32 slot);
void func_15007168(void);
void func_1500727C(void);
void func_15007360(void);
void func_15007440(void);
void func_15007558(void);
/* End generated placeholder declarations. */

void func_150064E0(void) {
    s32 i = 0;
    func_15017790();

    do {
        D_800C3A60[i++] = 0;
    } while (i < 69);

    D_800BE3DF = 24;
    D_800BE3E8 = 0;
    D_800D2E45 = 1;
}

typedef struct {
    s32 time;
    u32 value;
    s32 generation;
    s8 level;
    u8 progress;
    s8 page;
    u8 pad;
} SaveSummary33990;

extern u8 *D_800BE3F0;
extern u32 D_800BE3E4;
extern s64 __ll_lshift(s64, s64);
void *func_1502B5C8(s32 *, u32, ...);
#define SAVE_SUMMARY(n) (((SaveSummary33990 *)&D_800BE3F8)[n])

/* Read one EEPROM page. During the four-page scan, keep each slot's newest
 * generation and retain the progress bitmap with the highest bit count. */
void func_15006590(s32 page) {
    u64 mask;
    s32 i, j;
    u8 *in, *p;
    u8 byte, bit;
    s32 count;

    u8 val;
    s32 block;
    u16 checksum;
    s32 progress;
    u8 slot;
    s32 generation;
    u8 old[27];

    for (i = 0; i < 27; i++) {
        old[i] = ((u8 *)D_800D2E4C)[i];
    }
    if (!D_800BE3F0) {
        D_800BE3F0 = (u8 *)func_1502B5C8(NULL, 1, 7) + 8;
    }
    osWritebackDCache(D_800BE358, 128);
    osInvalDCache(D_800BE358, 128);
    block = (page << 4) + 4;
    func_151DD3A0(&D_800BE900, block, D_800BE358, 128);
    /* IDO folds this jump and keeps the checksum in v0. */
    goto verifyPageChecksum;
verifyPageChecksum:
    in = D_800BE358;
    checksum = 204;
    i = 2;
    do {
        checksum += in[i] << (i & 3);
        i++;
    } while (i < 128);
    in += 2;
    i = 0;
    if (checksum != *(u16 *)D_800BE358) {
        func_150064E0();
        if (D_800BE3DC >= 0 && D_80082BC0) {
            for (i = 0; i < 27; i++) {
                ((u8 *)D_800D2E4C)[i] = old[i];
            }
        }
        if (block == 52) {
            D_80082BC0 = 0;
        }
        return;
    }
    slot = *in++;
    generation = (u32)*in++ << 24;
    generation |= *in++ << 16;
    generation |= *in++ << 8;
    generation |= *in++;
    do {
        ((u8 *)D_800D2E4C)[i] = *in++;
        i++;
    } while (i < 27);
    for (p = D_800D2E60; p < D_800D2E60 + 9; p++) {
        *p = *in++;
    }
    D_800BE3DF = *in++;
    D_800BE3E0 = *in++;
    D_800BE3E4 = *in++ << 8;
    D_800BE3E4 |= *in++;
    func_15085710(0, 9, D_800BE3E4);
    count = (u32)*in++ << 24;
    count |= *in++ << 16;
    count |= *in++ << 8;
    count |= *in++;
    D_800BE3E8 = count;
    /* Fields are packed most significant bit first and can span bytes. */
    byte = *in++;
    bit = 128;
    for (i = 0; i < 69; i++) {
        D_800C3A60[i] = 0;
        mask = __ll_lshift(1, D_800BE3F0[i] - 1);
        for (j = 0; j < D_800BE3F0[i]; j++) {
            if (byte & bit) {
                D_800C3A60[i] |= mask;
            }
            if (bit == 1) {
                byte = *in++;
                bit = 128;
            } else {
                bit >>= 1;
            }
            mask >>= 1;
        }
    }
    /* Validate the decoded slot before recording the page-to-slot mapping. */
    i = slot;
    if (D_80082BC0 && i < 3) {
        ((u8 *)&D_800BE3D8)[page] = i;

        if (SAVE_SUMMARY(slot).generation < generation) {
            progress = 0;
            for (i = 0; i < 27; i++) {
                {
                    val = ((u8 *)D_800D2E4C)[i];
                    for (j = 8; j > 0; j--) {
                        if (val & 1) {
                            progress++;
                        }
                        val >>= 1;
                    }
                }
            }
            SAVE_SUMMARY(slot).time = D_800BE3E8;
            SAVE_SUMMARY(slot).progress = progress;
            SAVE_SUMMARY(slot).level = *(s8 *)&D_800BE3DF;
            SAVE_SUMMARY(slot).value = D_800BE3E4;
            SAVE_SUMMARY(slot).generation = generation;
            SAVE_SUMMARY(slot).page = page;
            if ((u8)progress >= D_800BE3DC) {
                D_800BE3DC = (u8)progress;
                if (D_800D2E60[8] & 32) {
                    D_800BE3DE = 1;
                }
            } else {
                for (i = 0; i < 27; i++) {
                    ((u8 *)D_800D2E4C)[i] = old[i];
                }
            }
        } else {
            for (i = 0; i < 27; i++) {
                ((u8 *)D_800D2E4C)[i] = old[i];
            }
        }
    }
    if (block == 52) {
        D_80082BC0 = 0;
    }
}
#undef SAVE_SUMMARY

typedef struct {
    u8 reserved[8];
    s32 generation;
    u8 pad[2];
    s8 page;
    u8 tail;
} SaveSlot33990;

extern u8 D_800BE35B, D_800BE35C[], D_800BE428[];
extern s64 __ll_lshift(s64, s64);
extern u8 *D_800BE3F0;
extern u32 D_800BE3E4;
void *func_1502B5C8(s32 *, u32, ...);

/* Select the highest unused page and serialize one 128-byte save record. */
void func_15006BEC(s32 slot) {
    u64 mask;
    s32 generation;
    u32 unused;
    volatile s32 result;
    s32 i;
    s32 page;
    s32 j;
    u8 *out, *p;
    SaveSlot33990 *entry, *selected;
    u8 bits, bit;
    u16 checksum;

    checksum = 0xCC;
    entry = (SaveSlot33990 *)(u32)&D_800BE3F8;
    selected = &entry[slot];
    generation = (selected->generation + 1U) & 0x7FFFFFFF;
    unused = -1;
    do {
        if (entry->generation >= 0) {
            unused &= ~(1U << entry->page);
        }
        entry++;
    } while ((u32)entry < (u32)D_800BE428);
    /* Explicit page and 27-byte copy loop tests preserve IDO temporary allocation. */
    page = 0;
    i = 0;
    do {
        if ((1 << i) & unused) page = i;
    } while ((++i < 4) != 0);
    selected->page = page;
    selected->generation = generation;
    if (D_8002AC5C == 0) {
        for (i = 0; i != 8; i++) D_800BE358[i] = 0xFE;
        osWritebackDCacheAll();
        func_151DD4E0(&D_800BE900, (page << 4) + 19, D_800BE358);
    }

    if (!D_800BE3F0) {
        D_800BE3F0 = (u8 *)func_1502B5C8(NULL, 1, 7) + 8;
    }
    out = D_800BE35A;
    out[0] = slot;
    out[1] = generation >> 24;
    out[2] = generation >> 16;
    out[3] = generation >> 8;
    out[4] = generation;
    out = (u8 *)((u32)out + 5);
#if defined(__sgi) && !defined(__GNUC__)
    /* Finish the five header bytes before loading the payload address. */
copySavePayload: ;
#endif
    for (i = 0; (i < 27) != 0; i++) {
        *out++ = ((u8 *)D_800D2E4C)[i];
    }
    p = D_800D2E60;
    do {
        *out++ = *p++;
    } while (p < D_800D2E60 + 9);
    *out++ = *(s8 *)&D_800BE3DF;
    *out++ = D_800BE3E0;
    D_800BE3E4 = func_150859AC(0, 6);
    /* Serialize the status and elapsed time most significant byte first. */
    *out++ = (u8)(D_800BE3E4 >> 8);
    *out++ = D_800BE3E4 & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 24) & 0xFF;
    *out++ = ((u32)D_800BE3E8 >> 16) & 0xFF;
    *out++ = (u8)((u32)D_800BE3E8 >> 8);
    *out++ = D_800BE3E8 & 0xFF;
    p = out;
    for (i = 0; i < 69; i++) *p++ = 0;

    /* Pack high bits first. Retail emits only complete bytes. */
    bits = 0;
    bit = 0x80;
    for (i = 0; i < 69; i++) {
        mask = __ll_lshift(1, D_800BE3F0[i] - 1);
        for (j = 0; j < D_800BE3F0[i]; j++) {
            if (D_800C3A60[i] & mask) bits |= bit;
            if (bit == 1) {
                *out++ = bits;
                bits = 0;
                bit = 0x80;
            } else {
                bit >>= 1;
            }
            mask >>= 1;
        }
    }
    checksum += D_800BE35A[0] << 2;
    checksum += D_800BE35B << 3;
    p = D_800BE35C;
    i = 4;
    do {
        checksum += *p++ << (i++ & 3);
    } while (i < 128);
    *(u16 *)D_800BE358 = checksum;
    osWritebackDCacheAll();
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(&D_800BE900, (u8)((page << 4) + 4), D_800BE358, 128);
    }
}
/* Erase both EEPROM blocks for every matching signed slot ID; ignore write errors. */
void func_1500707C(s32 slot) {
    s32 i;
    s8 *entry;
    s32 block;
    s32 status;

    for (i = 0; i < 8; i++) {
        *((u8 *)D_800BE358 + i) = 0xFF;
    }
    osWritebackDCacheAll();
    if (D_8002AC5C == 0) {
        entry = (s8 *)&D_800BE3D8;
        for (i = 0; i != 4; i++, entry++) {
            if (slot != *entry) continue;
            block = i * 16 + 4;
            /* Always issue both writes, even if the first one fails. */
            status = func_151DD4E0(&D_800BE900, block, D_800BE358);
            status |= func_151DD4E0(&D_800BE900, block + 1, D_800BE358);
            if (status) continue;
        }
    }
}
typedef struct {
    u8 retained0, value1, value2, value3, value4;
    s8 value5;
    u8 retained6[3], value9;
} SaveDefaultRecord33990;
extern s8 *D_80082BBC;

/* Clear the save prefix and initialize ten records through the live pointer. */
void func_15007168(void) {
    u8 *end = D_800BE358;
    u8 *cursor = D_800BE2F0.bytes;
    u32 index;

    do {
        *cursor++ = 0;
    } while ((u32)cursor < (u32)end);

    for (index = 0; index < 10; index++) {
        ((SaveDefaultRecord33990 *)D_80082BBC)[index].value1 = 3;
        ((SaveDefaultRecord33990 *)D_80082BBC)[index].value3 = 2;
        ((SaveDefaultRecord33990 *)D_80082BBC)[index].value4 = 1;
        ((SaveDefaultRecord33990 *)D_80082BBC)[index].value2 = 10;
        switch (index) {
        case 0:
            ((SaveDefaultRecord33990 *)D_80082BBC)[index].value5 = 3;
            break;
        case 1:
        case 2:
            ((SaveDefaultRecord33990 *)D_80082BBC)[index].value5 = 5;
            break;
        case 7:
            ((SaveDefaultRecord33990 *)D_80082BBC)[index].value5 = 20;
            break;
        case 5:
            ((SaveDefaultRecord33990 *)D_80082BBC)[index].value5 = 20;
            ((SaveDefaultRecord33990 *)D_80082BBC)[index].value2 = 0;
            break;
        case 8:
        case 9:
            ((SaveDefaultRecord33990 *)D_80082BBC)[index].value5 = 3;
            break;
        }
        ((SaveDefaultRecord33990 *)D_80082BBC)[index].value9 = 0;
    }
}
/* Read the save block and dispatch its checksum-mismatch handler. */
void func_1500727C(void) {
    u16 checksum;
    s32 index;

    func_151DD3A0(&D_800BE900, 0x44, D_800BE2F0.bytes, 0x70);
    checksum = D_800BE2F2;
    checksum = (checksum << 2) + 0xCC;
    /* Keep the seed update and loop together for IDO scheduling. */
    for (checksum += D_800BE2F3 << 3, index = 4; index < 104; index++) checksum += D_800BE2F0.bytes[index] << (index & 3);
    if (D_800BE2F0.checksum != checksum) {
        func_15007168();
    }
}
/* Recompute the weighted checksum and submit the save block when enabled. */
void func_15007360(void) {
    u16 checksum;
    volatile s32 result;
    s32 index;

    checksum = D_800BE2F2;
    checksum = (checksum << 2) + 0xCC;
    /* Keep the seed update and loop together for IDO scheduling. */
    for (checksum += D_800BE2F3 << 3, index = 4; index < 104; index++) checksum += D_800BE2F0.bytes[index] << (index & 3);
    D_800BE2F0.checksum = checksum;
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(&D_800BE900, 0x44, &D_800BE2F0, 0x70);
    }
}
/* Load the settings payload, retaining its live signed byte at offset 16. */
void func_15007440(void) {
    u16 checksum;
    s32 index;
    s8 saved;
    s8 *settings;
    s8 *cursor;
    u8 *record;

    func_151DD3A0(&D_800BE900, 0, D_800BE358, 32);
    checksum = 0xCC;
    record = D_800BE35A;
    index = 2;
    do {
        checksum += *record++ << (index++ & 3);
    } while (index < 30);
    settings = D_800E0BE0;
    saved = settings[16];
    if (checksum != *(u16 *)D_800BE358) {
        cursor = D_800E0BE0;
        do {
            cursor += 4;
            cursor[-4] = -1;
            cursor[-3] = -1;
            cursor[-2] = -1;
            cursor[-1] = -1;
        } while ((u32)cursor != (u32)D_800E0BFC);
    } else {
        cursor = D_800E0BE0;
        record = D_800BE358;
        do {
            u8 first = record[2];
            u8 second = record[3];
            u8 third = record[4];
            u8 fourth = record[5];
            cursor += 4;
            record += 4;
            cursor[-4] = first;
            cursor[-3] = second;
            cursor[-2] = third;
            cursor[-1] = fourth;
        } while ((u32)cursor != (u32)D_800E0BFC);
    }
    settings[16] = saved;
    func_151DD9E4();
    func_151E7EF8();
    D_8008FE30 = 1;
}
/* Copy the settings payload, checksum it, and queue the 32-byte EEPROM record. */
void func_15007558(void) {
    u16 checksum;
    volatile s32 result;
    s32 index;
    s8 *settings;
    u8 *record;

    /* Group both cursors with the loop header for IDO address scheduling. */
    record = D_800BE358 + 2; settings = D_800E0BE0; do {
        *record++ = *settings++;
    } while ((u32)settings < (u32)D_800E0BFC);
    checksum = 0xCC;
    record = D_800BE35A;
    index = 2;
    do {
        checksum += *record++ << (index++ & 3);
    } while (index < 30);
    *(u16 *)D_800BE358 = checksum;
    if (D_8002AC5C == 0) {
        result = func_151DCEF0(&D_800BE900, 0, D_800BE358, 32);
    }
}

void func_15007644(void) {
}

void func_1500764C(void) {
    D_80082BB4 = (u8)6;
    D_800BE3EC = (u8)0;
}

void func_15007668(void) {
    D_80082BB4 = (u8)7;
    D_800BE3EC = (u8)0;
}

void func_15007684(void) {
    D_80082BB4 = (u8)4;
    D_800BE3EC = (u8)0;
}

void func_150076A0(void) {
    D_80082BB4 = (u8)5;
    D_800BE3EC = (u8)0;
}

void func_150076BC(s32 arg0) {
    if (arg0 < 0) {
        func_150064E0();
    }
    if ((arg0 >= 0) && (arg0 < 4) && (D_800BE616 == 0)) {
        D_80082BB4 = (u8)1;
        D_800BE3EC = arg0;
    }
}

void func_15007718(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 3) && (D_800BE616 == 0)) {
        D_80082BB4 = (u8)2;
        D_800BE3EC = arg0;
    }
}

void func_15007750(s32 arg0) {
    if ((arg0 >= 0) && (arg0 < 3)) {
        D_80082BB4 = (u8)3;
        D_800BE3EC = arg0;
    }
}

/* Reset inline record sentinels, the pointed-to bytes and local selection bytes. */
void func_15007778(void) {
    s32 i;
    u8 *cursor;
    u8 *end;

    D_800BE3F8.unk8 = -1;
    D_800BE3F8.unk18 = -1;
    D_800BE3F8.unk28 = -1;
    D_800BE3F8.unkE = -1;
    D_800BE3F8.unk1E = -1;
    D_800BE3F8.unk2E = -1;
    D_800BE3DC = -1;
    D_800BE3DE = 0;
    D_80082BC0 = 1;

    /* Reload the menu buffer for each byte, including when the write aliases its pointer. */
    for (i = 0;;) {
        ((u8 *)D_800D2E4C)[i++] = 0;
        if (i < 27) {
            continue;
        }
        break;
    }

    end = D_800D2E60 + 9;
    cursor = D_800D2E60;
    do {
        *cursor++ = 0;
    } while (cursor < end);

    D_800BE3D8.byte0 = D_800BE3D8.byte1 = D_800BE3D8.byte2 = D_800BE3D8.byte3 = -1;
}
