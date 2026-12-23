#include "game.h"
extern void (*lbl_8023E534[])(GameEntity*);
void fn_8019CF9C(GameEntity* entity);
void fn_8013B574(GameEntity* entity) {
    if (*(u32*)((u8*)lbl_803381B0 + 0x118) & 0x4000000) {
        fn_8019CF9C(entity);
    } else {
        lbl_8023E534[*((u8*)entity + 0x90)](entity);
    }
}
