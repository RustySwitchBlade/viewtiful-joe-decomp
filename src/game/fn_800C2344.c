#include "game.h"
extern void (*lbl_8021F5F8[])(GameEntity*);
void fn_800A402C(GameEntity* entity);
void fn_800C2344(GameEntity* entity) {
    lbl_8021F5F8[*((u8*)entity + 0x90)](entity);
    if (*(s32*)((u8*)entity + 0x7A8) < 0) {
        fn_800A402C(entity);
    }
}
