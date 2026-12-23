#include "game.h"
#include "game_entity.h"

extern u8 lbl_8021696C[];
extern u8 lbl_802169F0[];
extern u8 lbl_80216A28[];
void fn_800DD9A0(GameEntity* entity, const void* table);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
GameEntity* fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800EA618(void* link, GameEntity* entity, int mode);
void* fn_800E6EAC(int a, int b, int c, int d, int e, f32 f, f32 g, f32 h, f32 i, GameEntity* owner);
void fn_800A3118(GameEntity* entity);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_801A8D30(GameEntity* entity, f32 value);

/* Boss initialization: fixed health, two helper spawns and two handles */
void fn_8003D664(GameEntity* entity) {
    GameEntity* child;

    entity->value2E8 = 1000.0f;
    entity->valueB8C = entity->value168;
    entity->valueFAC = 6000;
    entity->maxFAE = 6000;
    if (lbl_803381B0->resetArea[0x11] == 2) {
        entity->valueFAC = 9000;
    }
    if (lbl_803381B0->resetArea[0x11] == 3) {
        entity->valueFAC = (u16)entity->valueFAC * 2;
    }
    entity->maxFAE = entity->valueFAC;
    entity->value2CA = 2;
    entity->tableE4 = lbl_8021696C;
    fn_800DD9A0(entity, lbl_802169F0);
    fn_800DD9A0(entity, lbl_80216A28);
    entity->flags17C &= 0xFE73FFFF;
    fn_800A42C4(entity, 0x80000006, 0, 1, 0);
    if (entity->state95 == 0) {
        child = fn_8009F3C4(-1, 0x2B707, 0x6C, 0, 0xFF, 0.0f, 0.0f, 0.0f, -20.0f, 0x202, 0xFF, 0);
        if (child != NULL) {
            fn_800EA618((u8*)child + 0x250, entity, 1);
            child->flags178 |= 0x80000;
        }
        child = fn_8009F3C4(-1, 0x2B007, 0x6D, 1, 0xFF, 0.0f, 0.0f, 0.0f, -20.0f, 0x202, 0xFF, 0);
        if (child != NULL) {
            fn_800EA618((u8*)child + 0x250, entity, 1);
            child->flags178 |= 0x80000;
        }
    }
    entity->handleB28 = fn_800E6EAC(1, 7, 2, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, entity);
    entity->handleB2C = fn_800E6EAC(1, 7, 3, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, entity);
    fn_800A3118(entity);
    fn_800FE8C0(entity, 1, 1);
    entity->value78 = 1.2f;
    entity->value7C = 1.2f;
    entity->scale80 = 1.2f;
    fn_801A8D30(entity, 1.5f);
}
