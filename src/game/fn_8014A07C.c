#include "game.h"
extern void (*lbl_8023FB00[])(GameEntity*);
void fn_8019CF9C(GameEntity* entity);
void fn_8014A07C(GameEntity* entity) {
    if (*(u32*)((u8*)lbl_803381B0 + 0x11C) & 0x8000000) {
        fn_8019CF9C(entity);
    } else {
        lbl_8023FB00[*((u8*)entity + 0x90)](entity);
    }
}
