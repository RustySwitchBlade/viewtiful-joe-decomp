#include "game.h"
extern void (*lbl_8021BE6C[])(GameEntity*);
void fn_800A402C(GameEntity* entity);
void fn_8008DEA0(GameEntity* entity) {
    lbl_8021BE6C[*((u8*)entity + 0x90)](entity);
    if (*(s32*)((u8*)entity + 0x7A8) < 0) {
        fn_800A402C(entity);
    }
}
