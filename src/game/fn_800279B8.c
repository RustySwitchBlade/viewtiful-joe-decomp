#include "game.h"
#include "game_entity.h"

void fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_80027E28(GameEntity* entity);
GameWorldObject* fn_800C503C(int type, int a, u32 b, int c);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);

void fn_800279B8(GameEntity* entity) {
    u8 step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameWorldObject* object;

    switch (step) {
    case 0:
        fn_800E348C(entity, 0x17, 0, 0x11, 4);
        if (entity->flags7A8 & 0x200) {
            fn_80027E28(entity);
        }
        entity->flag7D0 &= ~3;
        lbl_803381B0->flagsAAC |= 0x08000000;
        lbl_803381B0->flagsA90 = (lbl_803381B0->flagsA90 & 0x7FFFFFFF) | 0x40000000;
        entity->flag7D5 = step;
        entity->state830 = step;
        fn_80129E1C(entity, 7, 0);
        object = fn_800C503C(0x126, 1, entity->value84, 4);
        if (object != NULL) {
            object->flagsD0 |= 0x2000;
            object->position90.z = 3.0f;
            object->value9C = 0.3f;
        }
        entity->state92++;
    case 1:
        if (fn_800E36CC(entity) != 0) {
            fn_800FE8C0(entity, 1, 0);
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        break;
    }
    entity->value7EC = frame * 0.45f;
}
