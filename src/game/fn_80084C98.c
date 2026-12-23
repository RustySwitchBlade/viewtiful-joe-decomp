#include "game.h"
#include "game_entity.h"

/* The 0x38-byte table fn_800DD9A0 takes; fn_8003984C.c uses the same layout */
typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u32 value2C;
    u32 value30;
    u32 value34;
} HitTable;

f32 fn_800E9124(const GameVec3 *a, const GameVec3 *b);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
int fn_800DD9A0(GameEntity *entity, const void *table);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);
void fn_800FE8C0(GameEntity *entity, int a, int b);

/* Steps through state92. 0 sets rotation.x from the player's position raised by 100 and makes objectFE4. 1 and 2 move
   the entity by the vector at value7AC, turned by its rotation; 1 also raises value7C to 1.4 and, while value796 is 0,
   calls fn_800DD9A0 with the table and again with offset.y negated. Once valueA4 reaches 120, 1 lets go of objectFE4
   and lowers value7B4 to 2, and 2 calls fn_800FE8C0. */
void fn_80084C98(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    GameMatrix matrix;
    GameVec3 vec;
    HitTable table = {
        -1, {0.0f, 30.0f, 0.0f}, {0, 0, 0}, {20.0f, 0.0f, 0.0f}, 1, 0xFF00, 0x0A000000, 0,
    };
    GameWorldObject *object;

    switch (e->state92) {
    case 0:
        e->value7AC = 0.0f;
        e->angle7B0 = 0.0f;
        e->value7B4 = 3.0f;
        vec.x = player->transform.position.x;
        vec.y = player->transform.position.y + 100.0f;
        vec.z = player->transform.position.z;
        e->transform.rotation.x = -fn_800E9124(&e->transform.position, &vec);
        e->transform.rotation.y = 0.0f;
        e->transform.rotation.z = 0.0f;
        e->valueA4 = 0.0f;
        e->value796 = 0;
        object = fn_800C503C(0x241, 0x18, e->value84, 0);
        e->objectFE4 = object;
        if (object != NULL) {
            object->flagsD0 |= 0x6000;
            object->valueD4 = -1;
            object->value10B = 8;
            object->vector74.z = 1.5707964f - e->transform.rotation.x;
            object->position90.z = 0.5f;
            object->value9C = 0.02f;
        }
        e->state92++;
        /* fall through */
    case 1:
        if (e->value796 == 0) {
            table.offset.y *= e->value7C;
            fn_800DD9A0(e, &table);
            table.offset.y = -table.offset.y;
            fn_800DD9A0(e, &table);
        }
        e->value7C += 0.005f;
        if (e->value7C > 1.4f) {
            e->value7C = 1.4f;
        }
        fn_800F89C4(matrix, e->transform.rotation);
        PSMTXMultVec(matrix, (GameVec3 *)&e->value7AC, &vec);
        e->transform.position.x += vec.x * dt;
        e->transform.position.y += vec.y * dt;
        e->transform.position.z += vec.z * dt;
        e->valueA4 += dt;
        if (e->valueA4 >= 120.0f) {
            object = e->objectFE4;
            if (object != NULL) {
                object->valueC4 = 0.9f;
                object->flags10C = 0x1040100;
                object->flagsD0 &= ~0x2000;
                object->value9C = 0.02f;
            }
            e->objectFE4 = NULL;
            e->valueA4 = 0.0f;
            e->value7B4 = 2.0f;
            e->state92++;
        }
        break;
    case 2:
        fn_800F89C4(matrix, e->transform.rotation);
        PSMTXMultVec(matrix, (GameVec3 *)&e->value7AC, &vec);
        e->transform.position.x += vec.x * dt;
        e->transform.position.y += vec.y * dt;
        e->transform.position.z += vec.z * dt;
        e->valueA4 += dt;
        if (e->valueA4 >= 120.0f) {
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
}
