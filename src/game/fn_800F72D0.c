#include "game.h"
extern void (*lbl_8022615C[])(GameEntity*);
extern f32 lbl_80338200;
void fn_800F72D0(GameEntity* entity) {
    lbl_80338200 = lbl_803381B0->value52484;
    lbl_8022615C[*((u8*)entity + 0x90)](entity);
}
