#include "game_entity.h"

void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);

void fn_8001EB18(GameEntity* entity, u32 action) {
    entity->value7D3 = 0;
    if (entity->flag7D0) {
        if (action - 6 <= 1) {
            if (entity->flag7D5) {
                fn_800FE8C0(entity, 1, 7);
            } else {
                fn_800FE8C0(entity, 1, 6);
            }
            entity->flag7D5 = (entity->flag7D5 + 1) & 1;
        } else if (action == 5) {
            if (entity->count7D4 > 2) {
                entity->count7D4 = 0;
                fn_800FE8C0(entity, 1, 4);
            } else {
                fn_800FE8C0(entity, 1, 5);
            }
        } else {
            fn_800FE8C0(entity, 1, action);
        }
    } else if (action - 3 <= 1) {
        fn_800FE8D8(entity, 1, 2, 0, 2);
    } else {
        fn_800FE8C0(entity, 1, 11);
    }
}
