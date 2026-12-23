#include "game_entity.h"

int fn_800A1BEC(int value);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_800232C4(GameEntity* entity) {
    if (entity->flag7D5) {
        if (fn_800A1BEC(30)) {
            fn_800FE8C0(entity, 1, 0);
        } else {
            if (entity->toggle7D2) {
                fn_800FE8C0(entity, 1, 5);
            } else {
                fn_800FE8C0(entity, 1, 4);
            }
            entity->toggle7D2 = (entity->toggle7D2 + 1) & 1;
        }
    } else {
        fn_800FE8C0(entity, 1, 0);
    }
}
