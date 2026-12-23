#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

void fn_8003CBEC(GameEntity* entity) {
    switch (entity->state92) {
    case 0:
        entity->flagsA14 &= ~0x8000;
        fn_800A42C4(entity, 0x80000005, 0, 0, 5);
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->value9D2 = 1;
        }
        entity->flagsA14 |= 0x400;
        if (entity->state94 == 6) {
            fn_80129E1C(entity, 0x21, 1);
            fn_80129E1C(entity, 0x3C, 1);
            lbl_803381B0->flagsA98 |= 0x2000;
            entity->flagsA14 |= 0x8000;
        }
        entity->flags7A8 |= 0x20;
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (fn_800E36CC(entity) != 0) {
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
