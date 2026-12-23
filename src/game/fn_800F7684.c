#include "game.h"
extern void (*lbl_802261EC[])(GameEntity*);
extern f32 lbl_80338208;
void fn_800F7684(GameEntity* entity) {
    lbl_80338208 = lbl_803381B0->value52484;
    lbl_802261EC[*((u8*)entity + 0x90)](entity);
}
