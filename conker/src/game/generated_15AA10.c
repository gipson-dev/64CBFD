#include <ultra64.h>

extern u8 *D_800DC2B0;

typedef struct {
    s32 command;
    void *payload;
} ObjectCommand;

typedef struct {
    ObjectCommand entries[20];
    u8 reserved[8]; /* Outside the twenty active entries. */
    u32 readIndex;
    u32 writeIndex;
} ObjectCommandQueue;

#define OBJECT_QUEUE(object) ((ObjectCommandQueue *)((u8 (*)[sizeof(ObjectCommandQueue)])D_800DC2B0)[(object)[0x23D]])

/* Reload the selected queue after each store. Only cursor 20 wraps. */
void func_1512D560(u8 *object, s32 command, void *payload) {
    ObjectCommandQueue *queue;

    queue = OBJECT_QUEUE(object);
    queue->entries[queue->writeIndex].command = command;
    queue = OBJECT_QUEUE(object);
    queue->entries[queue->writeIndex].payload = payload;
    queue = OBJECT_QUEUE(object);
    queue->writeIndex++;
    queue = OBJECT_QUEUE(object);
    if (queue->writeIndex == 20) {
        queue->writeIndex = 0;
    }
}

/* Return the current entry and advance the read cursor. */
u8 *func_1512D604(u8 *object) {
    ObjectCommandQueue *queue;
    ObjectCommand *entry;

    queue = OBJECT_QUEUE(object);
    entry = &queue->entries[queue->readIndex++];
    queue = OBJECT_QUEUE(object);
    if (queue->readIndex == 20) {
        queue->readIndex = 0;
    }
    return (u8 *)entry;
}

void func_1512D66C(u8 *object) {
    OBJECT_QUEUE(object)->readIndex = 0;
    OBJECT_QUEUE(object)->writeIndex = 0;
}

s32 func_1512D6B0(u8 *object) {
    ObjectCommandQueue *queue = OBJECT_QUEUE(object);

    return queue->writeIndex == queue->readIndex;
}

#undef OBJECT_QUEUE
