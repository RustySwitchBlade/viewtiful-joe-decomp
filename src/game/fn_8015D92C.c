#include "game.h"
extern void (*lbl_802440E8[])(GameEntity*);
void fn_8019CF9C(GameEntity* entity);
void fn_8015D92C(GameEntity* entity) {
    if (*(u32*)((u8*)lbl_803381B0 + 0x128) & 0x10000000) {
        fn_8019CF9C(entity);
    } else {
        lbl_802440E8[*((u8*)entity + 0x90)](entity);
    }
}
