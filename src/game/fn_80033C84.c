#include "game.h"
#include "game_entity.h"

typedef struct Flags17C {
    u32 high : 8;
    u32 bit23 : 1;
    u32 bit22 : 1;
    u32 bit21 : 1;
    u32 low : 21;
} Flags17C;

extern u8 lbl_802162E0[];
extern u8 lbl_80216350[];
extern u8 lbl_80216848[];
void fn_800DD9A0(GameEntity* entity, const void* table);
void fn_800A0740(GameEntity* entity, int health);
void fn_8003D1DC(GameEntity* entity, int a);
void fn_800A3118(GameEntity* entity);
void* fn_800E6EAC(int a, int b, int c, int d, int e, f32 f, f32 g, f32 h, f32 i, GameEntity* owner);
int fn_800A42C4(GameEntity* entity, u32 a, int b, u32 flags, int c);
void fn_801A8D30(GameEntity* entity, f32 value);
int fn_800E36CC(GameEntity* entity);

/* Enemy initialization: health by variant, effect handle, scale and kind */
void fn_80033C84(GameEntity* entity) {
    Flags17C* flags;

    entity->valueB8C = entity->value168;
    entity->value2E8 = 100.0f;
    fn_800DD9A0(entity, lbl_802162E0);
    if (entity->state95 != 0xF) {
        if (entity->state94 == 0xDA) {
            entity->state94 = 6;
        }
        fn_800DD9A0(entity, lbl_80216350);
        if (entity->state94 == 6) {
            switch (entity->state95) {
            case 5:
                fn_800A0740(entity, 100);
                entity->state95 = 0;
                break;
            case 0:
                fn_800A0740(entity, 500);
                break;
            case 1:
                fn_800A0740(entity, 1500);
                break;
            default:
                fn_800A0740(entity, 3000);
                break;
            }
        } else {
            if (entity->state94 == 0xC) {
                fn_8003D1DC(entity, 1);
                entity->value832 = 50;
                entity->value1265 = 1;
            }
            fn_800A0740(entity, 1200);
        }
        if (entity->state94 == 6) {
            if (entity->state95 != 5) {
                fn_800A3118(entity);
            }
            entity->handleB28 = fn_800E6EAC(1, 7, 1, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, entity);
            if (!(*(u32*)&lbl_803381B0->modeC8C & 0xFFFF0000) && entity->state95 == 0) {
                entity->flags8C |= 0x08000000;
            }
            entity->flags790 |= 0x200000;
            fn_800A42C4(entity, 0x80000002, 0, 0x80000001, 0);
        } else {
            fn_800A42C4(entity, 0x80000000, 0, 0x80000001, 0);
        }
        fn_801A8D30(entity, 1.5f);
        entity->value9EC = 1.0f;
    } else {
        entity->valueFAC = 100;
        entity->alpha277 = 0xF0;
        entity->flags8C |= 0x10100010;
        if (entity->state94 == 6) {
            fn_800A42C4(entity, 0x80000004, 0, 1, 0);
        } else {
            fn_800A42C4(entity, 0x80000001, 0, 1, 0);
        }
    }
    entity->tableE4 = lbl_80216848;
    entity->flags8C |= 0x01000000;
    entity->valueAD0 = 3;
    entity->valueA48 = 2;
    entity->valueA8C = 2;
    entity->valueB14 = 2;
    if (entity->state94 == 6) {
        flags = (Flags17C*)&entity->flags17C;
        flags->bit23 = 0;
        flags->bit21 = 0;
    }
    entity->value78 = 1.2f;
    entity->value7C = 1.2f;
    entity->scale80 = 1.2f;
    entity->state830 = 0;
    entity->state1041 = 0;
    if (entity->state95 == 0xF) {
        entity->kind90 = 7;
        if (lbl_803381B0->flagsA70 & 0x08000000) {
            entity->kind90 = 8;
        }
    } else if (entity->state95 == 0xE) {
        entity->kind90 = 8;
    } else {
        entity->kind90 = 1;
    }
    fn_800E36CC(entity);
}
