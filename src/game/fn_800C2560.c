#include "game.h"
extern void (*lbl_8021F614[])(GameEntity*);
void fn_8019C5C0(GameEntity* entity);
void fn_800C2560(GameEntity* entity) {
    lbl_8021F614[*((u8*)entity + 0x90)](entity);
    if (*(s32*)((u8*)entity + 0x7A8) < 0) {
        fn_8019C5C0(entity);
    }
}
