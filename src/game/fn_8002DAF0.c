#include "game.h"
#include "game_entity.h"

GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);

void fn_8002DAF0(GameEntity* entity) {
    GameEntity* spawned;

    if (lbl_803381B0->modeC8C == 3) {
        spawned = fn_8009F3C4(-1, 0x62707, 4, 1, 0xFF, 0x202, entity->transform.rotation.y, entity->transform.position.x, entity->transform.position.y, entity->transform.position.z, entity->value831, entity->group794);
    } else {
        spawned = fn_8009F3C4(-1, 0x62707, 0xB5, 1, 0xFF, 0x202, entity->transform.rotation.y, entity->transform.position.x, entity->transform.position.y, entity->transform.position.z, entity->value831, entity->group794);
    }
    if (spawned != NULL) {
        spawned->alpha277 = 100;
        spawned->flags8C = (((spawned->flags8C | 0x100000) | 0x14) & ~0x9700) | 0x14;
        spawned->state7E7 = 1;
        spawned->flags7A8 |= 0x30;
        spawned->valueFAC = 1;
    }
}
