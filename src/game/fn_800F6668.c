#include "game.h"
extern void (*lbl_802260FC[])(GameEntity*);
extern f32 lbl_803381FC;
void fn_800F6668(GameEntity* entity) {
    lbl_803381FC = lbl_803381B0->value52484;
    lbl_802260FC[*((u8*)entity + 0x90)](entity);
}
