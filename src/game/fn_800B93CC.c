#include "game.h"
void fn_800B93CC(GameEntity* entity) {
    if (*(u8*)((u8*)entity + 0x92) == 0) {
        (*(u8*)((u8*)entity + 0x92))++;
    }
}
