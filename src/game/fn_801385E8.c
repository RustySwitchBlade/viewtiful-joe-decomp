#include "game.h"
extern void (*lbl_8023E52C[])(GameEntity*);
void fn_8019CF9C(GameEntity* entity);
void fn_801385E8(GameEntity* entity) {
    if (*(u32*)((u8*)lbl_803381B0 + 0x118) & 0x8000000) {
        fn_8019CF9C(entity);
    } else {
        lbl_8023E52C[*((u8*)entity + 0x90)](entity);
    }
}
