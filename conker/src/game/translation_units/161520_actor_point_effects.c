#include <ultra64.h>
#include "structs.h"

typedef struct ActorEffectSurface {
    f32 height;
    s16 vertices[9];
    s16 pad16;
    u32 metadata;
    u8 flags;
    u8 state;
    u16 pad1E;
    s32 value;
} ActorEffectSurface;

s32 func_15134070(struct102 *);
s32 func_151380B4(struct102 *, s32, vertex *);
void func_15138120(struct102 *, s32, u8);
void func_1504715C(ActorEffectSurface *, struct102 *);
void func_151382E0(vertex *position, s32 type, ActorEffectSurface *surface, u8 group, s32 context);
void func_15138424(struct102 *actor, vertex *position, s32 type, ActorEffectSurface *surface, u8 group, s32 context);

/* Dispatch the selected actor effect, adding point-based effects when a point is available. */
void func_15138BC0(struct102 *actor, u8 group, s32 context) {
    s32 type;
    vertex position;
    u8 available;
    ActorEffectSurface surface;

    type = func_15134070(actor);
    if (type != 99) {
        available = func_151380B4(actor, type, &position);
        func_15138120(actor, type, 1);
        if (available) {
            func_1504715C(&surface, actor);
            func_151382E0(&position, type, &surface, group, context);
            func_15138424(actor, &position, type, &surface, group, context);
        }
    }
}

void func_1513B0F8(struct102 *, vertex *, ActorEffectSurface *, u8, s32);
void func_151036B4(vertex *, u8, s32);
void func_1513A6E0(struct102 *, vertex *, ActorEffectSurface *, u8, s32);
void func_15138E98(struct102 *, vertex *, s32, ActorEffectSurface *, s32, s32);
void func_15139768(struct102 *, vertex *, f32, ActorEffectSurface *, s32, s32);
void func_1513A594(struct102 *, vertex *, ActorEffectSurface *, u8, s32);
void func_1513ABB8(struct102 *, vertex *, u8, ActorEffectSurface *, s32, s32);
void func_15139D74(struct102 *, vertex *, ActorEffectSurface *, u8, s32);

/* Update the actor even when no point is available for the surface effects. */
void func_15138C80(u8 *source, u8 slot, s32 context) {
    s32 type;
    vertex point;
    u8 valid;
    ActorEffectSurface ground;
    struct102 *actor = (struct102 *)source;

    type = func_15134070(actor);
    if (type != 99) {
        valid = func_151380B4(actor, type, &point);
        func_15138120(actor, type, 1);
        if (valid) {
            func_1504715C(&ground, actor);
            func_151382E0(&point, type, &ground, slot, context);
            switch (type) {
                case 16:
                    func_1513B0F8(actor, &point, &ground, slot, context);
                    break;
                case 17:
                    func_151036B4(&point, slot, context);
                    break;
                case 0: case 7:
                    func_1513A6E0(actor, &point, &ground, slot, context);
                    break;
                case 3:
                    func_15138E98(actor, &point, 1, &ground, slot, context);
                    break;
                case 5: case 6:
                    func_15138E98(actor, &point, 0, &ground, slot, context);
                    break;
                case 15:
                    func_15139768(actor, &point, 0.6f, &ground, slot, context);
                    break;
                case 2:
                    func_15139768(actor, &point, 1.0f, &ground, slot, context);
                    break;
                case 4:
                    func_1513A594(actor, &point, &ground, slot, context);
                    break;
                case 8: case 9:
                    func_1513ABB8(actor, &point, (u8)(type == 9), &ground, slot, context);
                    break;
                case 10: case 11: case 14: case 18: case 19:
                    break;
                default:
                    func_15139D74(actor, &point, &ground, slot, context);
                    break;
            }
        }
    }
}
