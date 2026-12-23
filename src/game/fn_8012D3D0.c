#include "game.h"
extern void (*lbl_8023C134[])(GameEntity*);
void fn_8019CF9C(GameEntity* entity);
void fn_8012D3D0(GameEntity* entity) {
    if (*(u32*)((u8*)lbl_803381B0 + 0x144) & 0x20000000) {
        fn_8019CF9C(entity);
    } else {
        lbl_8023C134[*((u8*)entity + 0x90)](entity);
    }
}
