#include "game.h"
#include "game_entity.h"

int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
int fn_800E36CC(void* object);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);

void fn_80024CA8(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameEntity* child;

    switch (step) {
    case 0:
        fn_800E348C(entity, 0x15, 0, 0x11, 4);
        entity->state830 = step;
        child = fn_8009F3C4(-1, 0x6B707, 0x77, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 2, 0xFF, entity->group794);
        if (child != NULL) {
            child->flags8C &= ~0x40000;
            fn_800EA618((u8*)child + 0x250, entity, 5);
        }
        entity->value7CC = 0.0f;
        entity->value796 = step;
        if (entity->state94 == 0xB4) {
            entity->valueA4 = 120.0f;
        } else {
            entity->valueA4 = 240.0f;
        }
        entity->state92++;
    case 1:
        fn_800E36CC(entity);
        if ((entity->valueA4 -= frame) <= 0.0f) {
            entity->state92++;
        }
        break;
    case 2:
        fn_800E348C(entity, 0x16, 0, 0x10, 4);
        fn_80129E1C(entity, 8, 0);
        entity->state92++;
    case 3:
        if (fn_800E36CC(entity) != 0) {
            entity->flag7D0 = (entity->flag7D0 & ~1) | 2;
            fn_800FE8C0(entity, 1, 0);
        }
        if (*(f32*)((u8*)entity + 0xF4) >= 20.0f) {
            lbl_803381B0->flagsAAC |= 0x08000000;
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    }
    entity->value7EC = frame * 0.45f;
}
