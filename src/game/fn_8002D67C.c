#include "game_entity.h"

extern GameVec3 lbl_802153E8[];
extern GameVec3 lbl_802156D0[];
extern GameVec3 lbl_8021570C[];
GameEntity* fn_8009F4E8(int a, int type, int b, int c, int d, int e, f32 rotationY, f32 x, f32 y, f32 z, u8 f, u8 group);
void PSVECAdd(const GameVec3* a, const GameVec3* b, GameVec3* ab);

/* Spawns a type-0xA4 effect at a per-mode offset from the entity */
GameEntity* fn_8002D67C(GameEntity* entity, s8 mode, int index) {
    GameVec3 position;
    GameEntity* child;

    child = fn_8009F4E8(-1, 0x6B707, 0xA4, 0, 0xFF, 0x202, entity->transform.rotation.y,
                        entity->transform.position.x, entity->transform.position.y,
                        entity->transform.position.z, entity->value831, entity->group794);
    switch (mode) {
    case 0:
    default:
        PSVECAdd(&lbl_802156D0[index], &entity->transform.position, &position);
        break;
    case 1:
    case 8:
        PSVECAdd(&lbl_8021570C[index], &entity->transform.position, &position);
        break;
    case 2:
    case 3:
    case 9:
        position = entity->transform.position;
        break;
    case 4:
    case 5:
        position = lbl_802153E8[index];
        break;
    case 6:
        PSVECAdd(&lbl_8021570C[index], &entity->transform.position, &position);
        if (child != NULL) {
            *(GameVec3*)&child->value7C4 = lbl_8021570C[index];
        }
        break;
    }
    if (child != NULL) {
        *(GameVec3*)&child->value7AC = position;
        child->state95 = mode;
        child->owner1068 = entity;
        *(u32*)&entity->valueA1C = 1;
        if (mode == 1) {
            entity->flagsA24 |= 4;
        } else {
            entity->flagsA24 &= ~4;
        }
    }
    return child;
}
