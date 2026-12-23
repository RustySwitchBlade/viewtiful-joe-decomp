#include "game.h"
#include "game_entity.h"

void fn_8019C444(void* handle);
int fn_8019D630(void);
void fn_80036B1C(GameEntity* entity);
f32 fn_800E9F74(f32 value, int mode);
f32 fn_8019D6A4(void);
void fn_800067D0(int group, u32 flag, const GameVec3* position, const GameVec3* rotation, const GameVec3* a,
                 const GameVec3* b, int c, int d);
GameWorldObject* fn_800C513C(int type, int a, void* owner);
void fn_8019BF80(int a);

void fn_8003F9F8(GameEntity* entity) {
    int step = entity->state92;
    f32 frame = lbl_803381B0->value52484;
    GameVec3 v;
    GameWorldObject* object;

    switch ((u8)step) {
    case 0:
        fn_8019C444(entity->handleB28);
        if (entity->state94 == 0xC && !(fn_8019D630() & 1)) {
            fn_8019D630();
        }
        entity->flags7A8 |= 0x20;
        fn_80036B1C(entity);
        entity->state92++;
        break;
    case 1:
        entity->flags8C &= 0xFFFF6FFB;
        entity->flags7A8 |= 0x10;
        entity->timerAC = 0.0f;
        step++;
        entity->state92 = step;
        if (entity->state95 == 0xF) {
            entity->state92 = step + 1;
        }
    case 2: case 3: case 4: case 5: case 6:
    case 7: case 8: case 9: case 10:
        if ((entity->timerAC = fn_800E9F74(entity->timerAC - frame, 2)) <= 0.0f) {
            v.x = 30.0f;
            v.y = fn_8019D6A4() * 100.0f;
            v.z = fn_8019D6A4() * 100.0f;
            fn_800067D0((s8)entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                        &entity->transform.rotation, &v, &v, 0, 0);
            object = fn_800C513C(0x126, 1, &v);
            if (object != NULL) {
                entity->links8B4[21] = (GameEntity*)object;
                object->value9C = 0.2f;
            }
            entity->timerAC = 10.0f;
            fn_8019BF80(0xC);
            entity->state92++;
        }
        break;
    case 11:
        entity->flags8C &= 0xFFFF6FFF;
        entity->flagsA14 |= 0x40000;
        if (entity->owner1060 != NULL) {
            entity->owner1060->flagsA14 &= ~0x40000;
            entity->owner1060 = NULL;
        }
        entity->flagsA14 |= 0x20000;
        if (entity->owner1060 != NULL) {
            entity->owner1060->flagsA14 &= ~0x20000;
            entity->owner1060 = NULL;
        }
        entity->flags7A8 |= 0x80000000;
        break;
    }
}
