#include "game.h"
#include "game_entity.h"

int fn_8019D630(void);
int fn_800E348C(GameEntity* entity, int a, int b, int c, int d);
void fn_800A26D0(GameEntity* entity);
int fn_800E36CC(void* object);
void fn_800FE8C0(GameEntity* entity, int a, int b);
void fn_800FE8D8(GameEntity* entity, int a, int b, int c, int d);
void fn_80018CF0(GameEntity* entity, int modeA, int modeB);

void fn_800189E4(GameEntity* entity) {
    f32 step = lbl_803381B0->value52484;

    switch (entity->state92) {
    case 0:
        entity->count7D4 = 1;
        if (fn_8019D630() & 1) {
            fn_800E348C(entity, 0x23, 0, 1, 3);
        } else {
            fn_800E348C(entity, 0x24, 0, 1, 3);
        }
        if (entity->state1041 == 1) {
            fn_800A26D0(entity);
        }
        entity->flags8C |= 0x9000;
        entity->flags7A8 &= ~0x10;
        entity->state830 = 0;
        if (entity->transform.rotation.y < 1.5707964f) {
            entity->transform.rotation.y = 0.0f;
        } else {
            entity->transform.rotation.y = 3.1415927f;
        }
        entity->state92++;
    case 1:
        entity->timer7E0 = 30.0f;
    case 2:
        fn_800E36CC(entity);
        entity->value7EC = step * 1.8f;
        if (lbl_803381B0->flagsAA4 & 0x01000000) {
            entity->state92 = 1;
            entity->timer7E0 = 30.0f;
        } else {
            entity->state92 = 2;
        }
        if ((entity->timer7E0 -= step) <= 0.0f) {
            if (entity->valueFAC <= 0) {
                fn_800FE8C0(entity, 3, 0);
            } else if (entity->timer7DC <= 0.0f) {
                if (entity->state94 == 0x4C && entity->flag7D5 != 0) {
                    fn_800FE8C0(entity, 1, 0x1E);
                } else if (entity->transform.position.y > entity->referenceY + 20.0f) {
                    fn_800FE8C0(entity, 1, 8);
                } else if (entity->flags7A8 & 4) {
                    fn_800FE8D8(entity, 1, 0x27, 0xA, 0);
                } else {
                    fn_800FE8D8(entity, 1, 1, 1, 0);
                }
            } else {
                fn_800FE8C0(entity, 1, 7);
            }
        } else if (entity->state94 == 0x4C) {
            fn_80018CF0(entity, 2, 2);
            entity->flags17C |= 0xC000;
        } else if (entity->state94 == 0 || entity->state94 == 0xC2 || entity->state94 == 0xC3) {
            if (entity->state95 == 1) {
                fn_80018CF0(entity, 2, 2);
                entity->flags17C |= 0x3000;
            } else {
                fn_80018CF0(entity, 1, 1);
            }
        } else {
            fn_80018CF0(entity, 1, 1);
        }
        break;
    }
}
