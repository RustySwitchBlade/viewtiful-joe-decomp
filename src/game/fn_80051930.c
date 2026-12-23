#include "game.h"
extern void (*lbl_80217720[])(GameEntity*);
void fn_800A402C(GameEntity* entity);
void fn_80051930(GameEntity* entity) {
    lbl_80217720[*((u8*)entity + 0x90)](entity);
    if (*(s32*)((u8*)entity + 0x7A8) < 0) {
        fn_800A402C(entity);
    }
}
