#include "game.h"

void fn_800A00E0(s32 arg0, u8 arg1, u8 arg2, u8 arg3, u8 arg4) {
    GameEntity *var_r9;

    var_r9 = lbl_803381B0->entityListC78;
    if (var_r9 != NULL) {
        do {
            if ((s32) var_r9->state94 == arg0) {
                var_r9->kind90 = arg1;
                var_r9->state91 = arg2;
                var_r9->state92 = arg3;
                var_r9->state93 = arg4;
            }
            var_r9 = var_r9->next784;
        } while (var_r9 != NULL);
    }
}
