#include "game.h"
#include "game_entity.h"

int fn_8019D630(void);
void fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800A270C(GameEntity* entity, int value);
void fn_800FE8C0(GameEntity* entity, int a, int b);

void fn_8003D574(GameEntity* entity) {
    if (entity->value6EA == 0) {
        return;
    }
    if (fn_8019D630() & 1) {
        switch (fn_8019D630() & 3) {
        case 0:
            fn_80129E1C(entity, 0x10, 0);
            break;
        case 1:
            fn_80129E1C(entity, 0x11, 0);
            break;
        case 2:
            fn_80129E1C(entity, 0x12, 0);
            break;
        default:
            fn_80129E1C(entity, 0x10, 0);
            break;
        }
    }
    if (lbl_803381B0->flagsAA4 & 0x49000000) {
        fn_800A270C(entity, 10);
    } else {
        fn_800A270C(entity, 30);
    }
    if (entity->valueFAC <= 0) {
        fn_800FE8C0(entity, 6, 0);
    }
}
