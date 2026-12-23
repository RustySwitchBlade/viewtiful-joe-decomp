#include "game.h"
extern void (*lbl_8021BB74[])(GameEntity*);
void fn_800A402C(GameEntity* entity);
void fn_80089A0C(GameEntity* entity) {
    lbl_8021BB74[*((u8*)entity + 0x90)](entity);
    if (*(s32*)((u8*)entity + 0x7A8) < 0) {
        fn_800A402C(entity);
    }
}
