#include "game.h"
extern void (*lbl_802260E0[])(GameEntity*);
extern f32 lbl_803381F8;
void fn_800F62B4(GameEntity* entity) {
    lbl_803381F8 = lbl_803381B0->value52484;
    lbl_802260E0[*((u8*)entity + 0x90)](entity);
}
