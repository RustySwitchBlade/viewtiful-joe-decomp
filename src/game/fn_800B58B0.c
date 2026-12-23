#include "game.h"

void fn_800B58B0(void) {
    GameEntity *var_r9;

    var_r9 = lbl_803381B0->entityListC78;
    if (var_r9 != NULL) {
        do {
            if (((s32) var_r9->state94 == 0xA2) && (var_r9->flags8C & 1)) {
                var_r9->flags7A8 |= 0x80000000;
            }
            var_r9 = var_r9->next784;
        } while (var_r9 != NULL);
    }
}
