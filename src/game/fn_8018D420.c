#include "game.h"

s16 fn_8018D420(s32 arg0) {
    GameEntity *temp_r0;
    GameEntity *var_r9;
    s16 var_r3;

    temp_r0 = lbl_803381B0->entityListC78;
    if (temp_r0 == NULL) {
        return -1;
    }
    var_r9 = temp_r0;
    var_r3 = 0;
    do {
        if (((s32) var_r9->state94 == arg0) && (var_r9->flags790 & 0x100)) {
            var_r3 += 1;
        }
        var_r9 = var_r9->next784;
    } while (var_r9 != NULL);
    return var_r3;
}
