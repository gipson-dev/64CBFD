#ifndef GAME_TRIANGLE_BOX_H
#define GAME_TRIANGLE_BOX_H

#include <ultra64.h>
#include "structs.h"

/* The box test receives all nine coordinates by value. */
typedef struct {
    vertex points[3];
} BoxTriangle;

s32 func_15049260(BoxTriangle triangle);

#endif
