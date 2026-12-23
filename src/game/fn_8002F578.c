#include "game.h"
#include "game_entity.h"

typedef struct GrabEntry {
    u32 a;
    u32 b;
} GrabEntry;

extern u8 lbl_80215DD4[];
extern u8 lbl_80215E44[];
extern u8 lbl_80215E7C[];
extern u8 lbl_80215EB4[];
extern u8 lbl_80215EEC[];
extern GrabEntry lbl_80217100[];
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_80129E1C(GameEntity* entity, int sound, int b);
void fn_800FE664(GameEntity* entity, const GrabEntry* entry);
void fn_800A1780(GameEntity* entity, const GameVec3* v, f32 a);
int fn_800FE6DC(GameEntity* entity, const GrabEntry* entry, int a);
int fn_800FAC90(GameEntity* entity, int a, f32 range);
void fn_800FAD58(int target, GameEntity* entity);
int fn_800E36CC(void* object);
void fn_8002DDA0(GameEntity* entity, int a, int b);

/* Grab attempt: lunges, then latches on to a target within range */
void fn_8002F578(GameEntity* entity) {
    GameVec3 v;
    int target;
    f32 z;
    u8 mode;
    f32 range;

    entity->valueA4 += lbl_803381B0->value52484;
    switch (entity->state92) {
    case 0:
        fn_800DD9A0(entity, lbl_80215E44);
        if (entity->state91 == 5) {
            fn_80129E1C(entity, 2, 0);
            fn_800FE664(entity, &lbl_80217100[0]);
            v.x = 0.0f;
            v.y = 110.0f;
            if (entity->transform.rotation.y > 1.5707964f) {
                z = -80.0f;
            } else {
                z = 80.0f;
            }
            mode = 0;
            goto store;
        } else if (entity->state91 == 6) {
            fn_80129E1C(entity, 0, 0);
            fn_800FE664(entity, &lbl_80217100[1]);
            v.x = 0.0f;
            v.y = 30.0f;
            if (entity->transform.rotation.y > 1.5707964f) {
                z = -110.0f;
            } else {
                z = 110.0f;
            }
            mode = 1;
        store:
            v.z = z;
            entity->state93 = mode;
        }
        fn_80129E1C(entity, 0x2A, 0);
        fn_800A1780(entity, &v, 1.1f);
        entity->value796 = 0;
        entity->angle2EC = entity->transform.rotation.y;
        entity->state92++;
    case 1:
        if (fn_800FE6DC(entity, &lbl_80217100[entity->state93], entity->value796) != 0) {
            range = 62500.0f;
            if (entity->state93 == 0) {
                target = fn_800FAC90(entity, 1, range);
                fn_800DD9A0(entity, lbl_80215E7C);
                fn_800DD9A0(entity, lbl_80215EB4);
            } else {
                target = fn_800FAC90(entity, 0, range);
                fn_800DD9A0(entity, lbl_80215EEC);
            }
            if (target > 0) {
                if (entity->value796 == 0) {
                    fn_800FAD58(target, entity);
                }
                entity->value796 = 1;
                entity->state92++;
            }
        }
    case 2:
        fn_800E36CC(entity);
        if (entity->flags174 & 0x10000) {
            fn_800DD9A0(entity, lbl_80215DD4);
            fn_8002DDA0(entity, 1, 0);
        }
        break;
    }
}
