#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

typedef struct AttackBox {
    u8 pad0[0x1C];
    GameVec3 size;
    u32 flags28;
    u8 pad2C[0x38 - 0x2C];
} AttackBox;

extern AttackBox lbl_802157D4;
extern AttackBox lbl_8021580C;
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void* fn_80129D10(int a, int b);
int fn_80032F30(GameEntity* entity);
void fn_8002DBE0(GameEntity* entity, int a, int b);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800E9668(GameTransform* transform, const GameVec3* offset);
int fn_800FE750(GameEntity* entity, int first, int last);
void fn_800DD9A0(GameEntity* entity, const void* table);
/* The interleaved parameter order reproduces the original argument setup. */
GameEntity* fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);

/* Spinning attack with two enlarged hit boxes during three frame windows */
void fn_8002BD30(GameEntity* entity) {
    f32 frame = lbl_803381B0->value52484;
    AttackBox box;
    GameEntity* effect;

    entity->transform.rotation.y = entity->angle2EC;
    switch (entity->state92) {
    case 0:
        if (entity->state7E7 != 0) {
            fn_800A42C4(entity, 0x8000001F, 0, 0x10, 2);
        } else {
            fn_800A42C4(entity, 0x8000001E, 0, 0x10, 2);
        }
        entity->flags7A8 |= 0x10;
        fn_80129D10(0, 0x2E);
        if (fn_80032F30(entity) != 0) {
            entity->angle2EC = ABS(entity->transform.rotation.y) < 1.5707964f ? 0.0f : 3.1415927f;
        } else {
            entity->angle2EC = ABS(entity->transform.rotation.y) < 1.5707964f ? 3.1415927f : 0.0f;
        }
        entity->value796 = 0;
        fn_8002DBE0(entity, 1, 1);
        entity->state93 = 0;
        entity->state92++;
    case 1:
        if (entity->transform.position.y > entity->referenceY + 20.0f && entity->state7E7 == 0) {
            entity->state7E7 |= 1;
        }
        if (fn_800E36CC(entity) != 0) {
            fn_8002DBE0(entity, 0, 0);
            fn_800FE8C0(entity, 1, 1);
        }
        fn_800E9668(&entity->transform, &entity->offset268);
        entity->value7EC = frame * 0.9f;
        if (fn_800FE750(entity, 0x10, 0x13) != 0 || fn_800FE750(entity, 0x16, 0x1B) != 0 ||
            fn_800FE750(entity, 0x23, 0x27) != 0) {
            if (entity->value796 == 0) {
                box = lbl_802157D4;
                box.size.x *= 2.35f;
                box.size.y *= 2.35f;
                box.size.z *= 2.35f;
                if (entity->state93 > 1) {
                    box.flags28 |= 0x800;
                }
                fn_800DD9A0(entity, &box);
                box = lbl_8021580C;
                box.size.x *= 2.35f;
                box.size.y *= 2.35f;
                box.size.z *= 2.35f;
                if (entity->state93 > 1) {
                    box.flags28 |= 0x800;
                }
                fn_800DD9A0(entity, &box);
            }
        } else if (entity->valueF4 == 19.0f || entity->valueF4 == 27.0f || entity->valueF4 == 39.0f) {
            entity->value796 = 0;
            entity->state93++;
        }
        if (entity->valueF4 == 15.0f || entity->valueF4 == 35.0f) {
            fn_80129D10(0, 0x4A);
        }
        if (entity->valueF4 == 11.0f) {
            effect = fn_800F47C8(0.0f, -1, 7, 0xD, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, entity->group794);
            if (effect != NULL) {
                fn_800EA618((u8*)effect + 0x250, entity, 1);
            }
        }
        break;
    }
}
