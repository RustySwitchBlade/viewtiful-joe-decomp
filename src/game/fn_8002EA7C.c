#include "game.h"
#include "game_entity.h"

void fn_80032CB8(GameEntity* entity);
void PSVECAdd(const GameVec3* a, const GameVec3* b, GameVec3* ab);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
int fn_8019D630(void);
int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
int fn_800E36CC(void* object);
void fn_8002DDA0(GameEntity* entity, int a, int b);

void fn_8002EA7C(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        fn_80032CB8(entity);
        entity->object774->flagsD0 |= 0x1000;
        entity->state830 = 0xFF;
        entity->flags7A8 = (entity->flags7A8 & ~0x61) | 0x10;
        entity->flags8C &= ~0x3000;
        entity->flags9B6 &= ~0x18;
        entity->state7E7 = 1;
        {
        GameVec3 offset = { 0.0f, 20.0f, 0.0f };
        GameWorldObject* object;

        PSVECAdd(&entity->vector19C, &offset, &offset);
        object = fn_800C513C(0x12E, 1, &offset);
        if (object != NULL) {
            object->flags10C = 0x01040100;
            object->valueC4 = 0.9f;
            object->position90.z = 3.0f;
            object->value238 = 10.0f;
        }
        fn_80129E1C(entity, (fn_8019D630() & 1) + 0x13, 0);
        fn_80129E1C(entity, 0x28, 0);
        fn_800E348C(entity, 2, 0, 0, 8);
        entity->valueA4 = 0.0f;
        entity->value7EC = 30.0f;
        entity->state92 = 1;
    }
    case 1:
        fn_800E36CC(entity);
        entity->transform.position.x += frame * 10.0f;
        if (entity->valueA4 > 30.0f) {
            entity->transform.position.x = 300.0f;
            fn_800E348C(entity, 3, 0, 0, 4);
            entity->state92 = 2;
        }
        entity->valueA4 += frame;
        break;
    case 2:
        fn_800E36CC(entity);
        if (entity->transform.position.y < -500.0f) {
            fn_80129E1C(entity, 0x2A, 0);
            fn_8002DDA0(entity, 1, 3);
            entity->state1041 = 0;
            entity->flags8C |= 0x3000;
        }
        break;
    }
}
