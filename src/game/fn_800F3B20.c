#include "game.h"
extern void (*lbl_80225BCC[])(GameEntity*);
extern f32 lbl_803381F4;
void fn_800F3B20(GameEntity* entity) {
    lbl_803381F4 = lbl_803381B0->value52484;
    lbl_80225BCC[*((u8*)entity + 0x90)](entity);
}
