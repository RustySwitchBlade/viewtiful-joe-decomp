#include "game_entity.h"

void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_800A42C4(GameEntity* entity, int a, int b, u32 flags, int c);
void fn_8003BCFC(GameEntity* entity);
void fn_80129D10(int a, int b);
int fn_800E36CC(void* object);
u32 fn_8019D630(void);

void fn_8003B8C0(GameEntity* entity) {
    if (entity->flagsA14 & 0x00100000) {
        fn_800FE8C0(entity, 1, 14);
        entity->flagsA14 &= ~0x00100000;
        return;
    }
    switch (entity->state92) {
    case 0:
        fn_800A42C4(entity, 0x47, 0, 0, 0);
        if (!(entity->flagsA14 & 0x10000000)) {
            fn_8003BCFC(entity);
        }
        fn_80129D10(0, 0x40);
        entity->timer9D8 = 120.0f;
        entity->state92++;
        /* fall through */
    case 1:
        if (fn_800E36CC(entity)) {
            fn_800FE8D8(entity, 1, 2, 3, fn_8019D630() & 1);
        }
        break;
    }
}
