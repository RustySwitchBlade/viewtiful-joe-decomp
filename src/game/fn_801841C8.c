#include "game.h"
void fn_801841C8(GameEntity* entity) {
    if (*(u8*)((u8*)entity + 0x90) == 0) {
        (*(u8*)((u8*)entity + 0x90))++;
    }
}
