#include "types.h"

// Returns 0x52100 when the argument is above 0x5705FFFF, otherwise 0.
s32 fn_801B3C44(s32 value) {
    if (value > 0x5705FFFF) {
        return 0x52100;
    }
    return 0;
}
