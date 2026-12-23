#include "game.h"
typedef struct { u8 pad[0xA0]; s32 v; } T;
extern volatile T lbl_802D95C0;
void fn_801225FC(void) {
    lbl_802D95C0.v = 0;
}
