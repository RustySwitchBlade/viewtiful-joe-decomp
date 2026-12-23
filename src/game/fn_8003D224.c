#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

void fn_8003D224(GameEntity* entity) {
    switch (entity->state92) {
    case 0:
        if (entity->transform.position.y <= entity->referenceY) {
            fn_800A42C4(entity, 0x80000006, 0, 0, 5);
        } else {
            fn_800A42C4(entity, 0x80000007, 0, 0, 5);
        }
        entity->flags17C = (((entity->flags17C & ~0x01000000) | 0x800000) & ~0x400000) | 0x200000;
        switch (entity->index9C4) {
        case 0:
            lbl_803381B0->flagsA90 |= 0x80000000;
            break;
        case 1:
            lbl_803381B0->flagsA90 |= 0x40000000;
            break;
        case 2:
            lbl_803381B0->flagsA90 |= 0x20000000;
            break;
        }
        if (++entity->index9C4 > 2) {
            entity->index9C4 = 0;
        }
        entity->flags7A8 |= 0x20;
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->flags17C = (((entity->flags17C & ~0x800000) | 0x01400000) & ~0x200000);
            if (entity->flagsA14 & 0x80000) {
                fn_800FE8D8(entity, 1, 5, 1, 0);
                entity->mode9BA = 0;
            } else {
                entity->flags7A8 &= ~0x20;
                fn_800FE8C0(entity, 1, 0);
            }
        }
        break;
    }
}
