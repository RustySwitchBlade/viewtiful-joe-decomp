#include "game.h"

extern void (*lbl_8021E9DC[])(GameEntity*);
extern f32 lbl_80338174;
void fn_800A28EC(GameEntity* entity, int a);
void fn_800A402C(GameEntity* entity);
void fn_800A3EB0(GameEntity* entity);
void fn_800DD4C4(GameEntity* entity);

void fn_800B818C(GameEntity* entity) {
    u16 paused = *(u16*)((u8*)lbl_803381B0 + 0x52430);

    lbl_80338174 = lbl_803381B0->value52484;
    if (paused == 0) {
        *((u8*)entity + 0x15B) = paused;
    }
    if (*((u8*)entity + 0x15B) == 0) {
        lbl_8021E9DC[*((u8*)entity + 0x90)](entity);
    } else if (*((u8*)entity + 0x15B) == 2) {
        fn_800A28EC(entity, 0);
    }
    if (*(s32*)((u8*)entity + 0x7A8) < 0) {
        fn_800A402C(entity);
    } else {
        fn_800A3EB0(entity);
        fn_800DD4C4(entity);
    }
}
