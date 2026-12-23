#include "game.h"

void GXSetNumIndStages(s32);
void GXSetTevDirect(s32);

void fn_801A829C(void) {
    GXSetNumIndStages(0);
    GXSetTevDirect(0);
    GXSetTevDirect(1);
}
