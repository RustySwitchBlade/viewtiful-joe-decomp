#include "game.h"
extern void (*lbl_80225600[])(GameEntity*);
extern f32 lbl_803381E8;
void fn_800EE9C0(GameEntity* entity) {
    lbl_803381E8 = lbl_803381B0->value52484;
    lbl_80225600[*((u8*)entity + 0x90)](entity);
}
