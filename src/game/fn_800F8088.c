#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern f32 lbl_80338214;
void fn_800E9730(void *, GameVec3 *, s32, s32);
void fn_8019C7CC(GameEntity *entity);

void fn_800F8088(GameEntity *entity)
{
    GameVec3 delta;

    delta.x = 0.0f;
    delta.y = entity->transform.position.y - AT(f32, entity, 0x260);
    delta.z = 0.0f;
    fn_800E9730(AT(void *, entity, 0x304), &delta, 1, 0);
    switch (entity->state91) {
    case 0:
        entity->valueA4 += lbl_80338214;
        AT(u32, AT(u8 *, entity, 0x304), 0) |= 2;
        entity->valueA8 = 0.0f;
        entity->flags8C |= 0x8000;
        entity->state91++;
        break;
    case 1:
        entity->valueA8 += lbl_80338214 * 10.0f;
        if (entity->valueA8 >= 255.0f) {
            AT(u8, entity, 0x277) = 0xFF;
            entity->state91++;
        } else {
            AT(u8, entity, 0x277) = entity->valueA8;
        }
        break;
    case 2:
        entity->valueA4 += lbl_80338214;
        if (entity->valueA4 > entity->value78 * 300.0f) {
            entity->state91++;
            entity->valueA8 = 255.0f;
        }
        break;
    case 3:
        entity->valueA8 -= lbl_80338214 * 2.0f;
        if (entity->valueA8 <= 0.0f) {
            fn_8019C7CC(entity);
        } else {
            AT(u8, entity, 0x277) = entity->valueA8;
        }
        break;
    }
}
