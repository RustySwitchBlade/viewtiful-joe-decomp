#include "game.h"
extern void (*lbl_802256E4[])(GameEntity*);
extern f32 lbl_803381EC;
void fn_800F0478(GameEntity* entity) {
    lbl_803381EC = lbl_803381B0->value52484;
    lbl_802256E4[*((u8*)entity + 0x90)](entity);
}
