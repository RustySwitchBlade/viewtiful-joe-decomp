#include "game.h"
extern void (*lbl_80225A5C[])(GameEntity*);
extern f32 lbl_803381F0;
void fn_800F236C(GameEntity* entity) {
    lbl_803381F0 = lbl_803381B0->value52484;
    lbl_80225A5C[*((u8*)entity + 0x90)](entity);
}
