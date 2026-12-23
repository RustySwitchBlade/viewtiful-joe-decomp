#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_80027E28(GameEntity* entity);
int fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);

void fn_80027784(GameEntity* entity) {
    switch (entity->state92) {
    case 0:
        fn_800E348C(entity, 0x14, 0, 0x11, 4);
        if (entity->flags7A8 & 0x200) {
            fn_80027E28(entity);
        }
        switch (fn_8019D630() & 7) {
        case 0:
            fn_80129E1C(entity, 3, 0);
            break;
        case 1:
            fn_80129E1C(entity, 4, 0);
            break;
        case 3:
            fn_80129E1C(entity, 6, 0);
            break;
        case 4:
            fn_80129E1C(entity, 0x1A, 0);
            break;
        case 5:
            fn_80129E1C(entity, 3, 0);
            break;
        case 2:
        case 6:
            fn_80129E1C(entity, 5, 0);
            break;
        case 7:
            fn_80129E1C(entity, 0x1A, 0);
            break;
        }
        if (entity->value7CC <= 0.0f) {
            entity->value7CC = 48.0f;
        }
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            entity->state830 = 0;
            if (entity->value7D7 > 0x18) {
                goto far;
            }
            if (entity->flag7D5 != 0) {
                if ((s32)lbl_803381B0->flagsA90 < 0) {
                    if (entity->value7D1 < (fn_8019D630() & 3) + 2) {
                    far:
                        fn_800FE8C0(entity, 1, 9);
                    } else {
                        goto near;
                    }
                } else {
                    fn_800FE8C0(entity, 1, 0xA);
                }
            } else if (entity->value7D1 >= (fn_8019D630() & 3) + 2) {
            near:
                fn_800FE8C0(entity, 1, 3);
            } else if ((s32)lbl_803381B0->flagsA90 < 0) {
                fn_800FE8C0(entity, 1, 4);
            } else {
                fn_800FE8C0(entity, 1, 7);
            }
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    }
}
