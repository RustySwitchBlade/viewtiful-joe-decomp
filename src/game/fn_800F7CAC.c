#include "game.h"
extern void (*lbl_8022627C[])(GameEntity*);
extern f32 lbl_80338210;
void fn_800F7CAC(GameEntity* entity) {
    lbl_80338210 = lbl_803381B0->value52484;
    lbl_8022627C[*((u8*)entity + 0x90)](entity);
}
