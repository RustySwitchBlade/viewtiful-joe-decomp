#include "game.h"

typedef struct Model {
    u8 pad0[0x64];
    f32 bounce;
} Model;

Model *fn_8019D610(u32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

void fn_8007C104(GameEntity *entity)
{
    u8 state = entity->state92;
    Model *model;
    u32 flags;

    switch (state) {
    case 0:
        entity->flags7A8 |= 0x10;
        entity->state830 = state;
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            model = fn_8019D610(entity->value84, 0);
            model->bounce = 0.0f;
            entity->value7EC = 21.0f * 0.4f;
            entity->speed7F0 = 0.0f;
            flags = entity->flags7A8;
            entity->state92++;
            entity->flags7E8 = 0x80000100;
            entity->flags7A8 = flags & ~0x10;
            entity->state7E7 = state;
        }
        break;
    case 1:
    case 2:
    case 3:
        if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
            if (state == 1) {
                entity->state92++;
            }
            if (entity->state92 > 3) {
                entity->value7EC = 0.0f;
                fn_800FE8C0(entity, 1, 0);
            } else {
                entity->value7EC *= 0.4f;
            }
        }
        break;
    }
}
