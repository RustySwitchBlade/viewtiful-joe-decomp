#include "game.h"


typedef struct View0 { u8 pad0[0x64]; f32 v64; f32 v68; u8 pad6C[0x728]; u8 v794; u8 pad795[0x6F]; s32 v804; } View0;
typedef struct View1 { u8 pad0[0x4]; s32 v4; u8 pad8[0x30]; s32 v38; u8 pad3C[0xE4]; s32 v120; u8 pad124[0x958]; s32 vA7C; } View1;
typedef struct View2 { u8 pad0[0x68]; f32 v68; u8 pad6C[0x20]; s32 v8C; u8 pad90[0x4]; u8 v94; } View2;
void fn_800F0B3C(GameSub *arg0) {
    GameEntity *player = &lbl_802C6280;
    void *var_r11;

    if ((s32) ((View0 *)arg0)->v804 == 0) {
        lbl_803381B0->sub = arg0;
    }
    ((View0 *)arg0)->v64 = (f32) player->transform.position.y;
    ((View0 *)arg0)->v794 = (u8) player->group794;
    if (((s32) lbl_803381B0->value52430 == 0) && ((s32) ((View1 *)lbl_803381B0)->vA7C >= 0) && !(lbl_803381B0->flagsA70 & 0x08000000) && !(((View1 *)lbl_803381B0)->v120 & 0x40000000)) {
        ((View0 *)arg0)->v68 = (f32) (((View0 *)arg0)->v68 + 0.5f);
        player->transform.position.z += 0.5f;
        var_r11 = ((View1 *)lbl_803381B0)->v4;
        if (var_r11 < (u32) (var_r11 + (((View1 *)lbl_803381B0)->v38 * 0x1270))) {
            do {
                if (((s32) (((View2 *)var_r11)->v8C & 3) == 3) && ((s32) ((View2 *)var_r11)->v94 == 0xAE)) {
                    ((View2 *)var_r11)->v68 = (f32) (((View2 *)var_r11)->v68 + 0.5f);
                }
                var_r11 += 0x1270;
            } while (var_r11 < (void *) (((View1 *)lbl_803381B0)->v4 + (((View1 *)lbl_803381B0)->v38 * 0x1270)));
        }
    }
}
