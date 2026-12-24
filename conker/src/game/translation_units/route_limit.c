#include <ultra64.h>

/* Return the limit for the selected route type. */
s32 func_1508E6D0(s32 type) {
    switch (type) {
        case 63: return 1800;
        case 20: return 3200;
        case 34: return 500;
        case 35: return 10000;
        case 22: return 100000;
        case 21: return 500;
        case 33: return 500;
        case 36: return 100000;
        case 25:
        case 64: return 500;
        case 9: return 5000;
        case 56: return 5000;
        case 24:
        case 65: return 100000;
        case 3: return 750;
        case 55: return 1500;
        default: return 100000;
    }
}
