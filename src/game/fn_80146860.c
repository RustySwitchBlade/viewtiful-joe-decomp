#include "game.h"
extern void (*lbl_8023E78C[])(GameEntity*);
void fn_8019CF9C(GameEntity* entity);
void fn_80146860(GameEntity* entity) {
    if (*(u32*)((u8*)lbl_803381B0 + 0xAF0) & 0x800000) {
        fn_8019CF9C(entity);
    } else {
        lbl_8023E78C[*((u8*)entity + 0x90)](entity);
    }
}
