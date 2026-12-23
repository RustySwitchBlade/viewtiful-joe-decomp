#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

u32 fn_8019D630(void);

void fn_800EF024(GameEntity *entity)
{
    switch (entity->state91) {
    case 0:
        break;
    case 1:
        AT(f32, entity, 0x7B0) = 20.0f;
        AT(f32, entity, 0x26C) = (u8)(fn_8019D630() % 10) + 3;
        AT(f32, entity, 0x270) = (u8)(fn_8019D630() % 10) - 5;
        AT(f32, entity, 0x26C) /= 10.0f;
        AT(f32, entity, 0x270) /= 10.0f;
        entity->state91++;
        entity->flags8C |= 0x10;
        break;
    case 2:
        AT(f32, entity, 0x7BC) += AT(f32, entity, 0x26C);
        AT(f32, entity, 0x7C0) += AT(f32, entity, 0x270);
        AT(u8, entity, 0x277) -= 4;
        if (AT(f32, entity, 0x7BC) > AT(f32, entity, 0x7B0)) {
            entity->state91 = 0;
            entity->flags8C = 0;
        }
        entity->transform.rotation.x += 0.3f;
        entity->transform.position.y -= AT(f32, entity, 0x7BC);
        entity->transform.position.z += AT(f32, entity, 0x7C0);
        break;
    }
}
