#include "game.h"
#include "game_entity.h"

int fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
void fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800E36CC(void* object);
void fn_8002D854(GameEntity* entity, int mode);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_8002A958(GameEntity* entity) {
    entity->valueA4 += lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x2E, 0, 0, 3);
        fn_80129E1C(entity, 8, 0);
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            fn_800A42C4(entity, 0, 0, 0x80000001, 8);
            if (entity->state91 == 3) {
                fn_8002D854(entity, 1);
            } else {
                fn_8002D854(entity, 6);
            }
            entity->valueA4 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        fn_800E36CC(entity);
        if (entity->valueA4 > 90.0f) {
            fn_800FE8C0(entity, 1, 0);
        }
        break;
    }
}
