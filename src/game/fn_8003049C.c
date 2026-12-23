#include "game_entity.h"

int fn_80129E1C(GameEntity* entity, int sound, int b);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800A1924(GameEntity* entity, const GameVec3* a, const GameVec3* b, int c, int d);
void fn_800E36CC(void* object);
void fn_80032CB8(GameEntity* entity);
void fn_8002DDA0(GameEntity* entity, int a, int b);

void fn_8003049C(GameEntity* entity) {
    GameVec3 a;
    GameVec3 b;

    switch (entity->state92) {
    case 0:
        entity->flags9B6 |= 0x10;
        entity->value9E0 = 30.0f;
        fn_80129E1C(entity, 0x17, 0);
        fn_800E348C(entity, 0xD, 0, 1, 4);
        a.x = 0.0f;
        a.y = 70.0f;
        a.z = 0.0f;
        b.x = 50.0f;
        b.y = 0.0f;
        b.z = 100.0f;
        entity->timer7DC = 4.0f;
        entity->flags7A8 |= 0x100;
        fn_800A1924(entity, &a, &b, 3, 1);
        entity->state92 = 1;
    case 1:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            if ((entity->timer7DC -= 1.0f) < 0.0f) {
                fn_80032CB8(entity);
                entity->value9E0 = 20.0f;
                fn_8002DDA0(entity, 1, 2);
            }
        }
        break;
    }
}
