#include "game.h"

typedef void (*EntityHandler)(GameEntity *entity);

extern u8 lbl_802162E0[];
extern u8 lbl_80216388[];
extern u8 lbl_802163C0[];
extern u8 lbl_802163F8[];
extern u8 lbl_80216430[];
extern u8 lbl_80216468[];
extern EntityHandler lbl_8021E36C[];

s32 fn_800B5B84(GameEntity *entity);
void fn_800A28EC(GameEntity *entity, s32 a);
void fn_800B3608(GameEntity *entity);
void fn_8019C7CC(GameEntity *entity);
void fn_8019C5C0(GameEntity *entity);
void fn_800DD9A0(GameEntity *entity, void *table);
void fn_800DD4C4(GameEntity *entity);
void fn_800A0A24(GameEntity *entity, s32 a);

/* Updates one entity: runs the handler lbl_8021E36C holds for kind90 and, while state95 is 0, also
   moves it in y between referenceY and limit2E0, wraps its y rotation to -pi..pi and copies its
   alpha and flag 0x10 to the two linked entities. */
void fn_800AD3DC(GameEntity *entity)
{
    f32 step = lbl_803381B0->value52484;

    entity->value100 = lbl_803381B0->value52478;
    if (entity->state95 == 0) {
        if (entity->kind90 <= 5) {
            if (fn_800B5B84(entity)) {
                lbl_803381B0->value1BC8 = 300.0f;
                lbl_803381B0->value1BB4 = 50.0f;
                lbl_803381B0->value1BA8 = 50.0f;
                lbl_803381B0->flagsA78 |= 0x800000;
            } else {
                lbl_803381B0->value1BB4 = 0.0f;
                lbl_803381B0->value1BA8 = 0.0f;
                lbl_803381B0->value1BC8 = 0.0f;
                lbl_803381B0->flagsA78 &= ~0x800000;
            }
        }
        if (lbl_803381B0->value52430 == 0) {
            entity->mode15B = 0;
        }
        if (entity->mode15B == 0) {
            if (entity->transform.position.y > entity->limit2E0) {
                entity->value260 = entity->transform.position.y = entity->limit2E0;
            }
            if (!(lbl_803381B0->flagsA80 & 0x2000) && !(entity->flags7A8 & 0x20)) {
                entity->value7EC -= step * 1.8f;
                if (entity->value7EC < -22.0f) {
                    entity->value7EC = -22.0f;
                }
                entity->transform.position.y += entity->value7EC * step;
            }
            if (entity->transform.position.y < entity->referenceY) {
                entity->transform.position.y = entity->value260 = entity->referenceY;
                entity->flags7E8 = 0;
                entity->value7EC = 0.0f;
                entity->speed7F0 = 0.0f;
                entity->state7E7 = 0;
            }
            if (!(lbl_803381B0->flagsA80 & 0x2000)) {
                lbl_8021E36C[entity->kind90](entity);
            } else {
                entity->state830 = 0;
            }
            if (entity->flags7A8 & 1) {
                entity->transform.position.x = 0.0f;
            }
        } else if (entity->mode15B == 2) {
            fn_800A28EC(entity, 0);
        }
        while (entity->transform.rotation.y >= GAME_PI) {
            entity->transform.rotation.y -= GAME_TAU;
        }
        while (entity->transform.rotation.y <= -GAME_PI) {
            entity->transform.rotation.y += GAME_TAU;
        }
        if (entity->value9D2 == 0) {
            if (entity->transform.rotation.y > 1.5707963705062866f) {
                entity->flagsD8 |= 0x100;
            } else {
                entity->flagsD8 &= ~0x100;
            }
        }
        if (entity->flags7A8 & 0x80000000) {
            fn_800B3608(entity);
            fn_8019C7CC(entity->link1074);
            fn_8019C7CC(entity->link1078);
            fn_8019C5C0(entity);
            return;
        }
        if (entity->link1074 != NULL) {
            if (entity->flags8C & 0x10) {
                entity->link1074->flags8C |= 0x10;
            } else {
                entity->link1074->flags8C &= ~0x10;
            }
            entity->link1074->alpha277 = entity->alpha277;
            *(GameVec3 *)&entity->link1074->value25C = entity->link1074->transform.position;
        }
        if (entity->link1078 != NULL) {
            if (entity->flags8C & 0x10) {
                entity->link1078->flags8C |= 0x10;
            } else {
                entity->link1078->flags8C &= ~0x10;
            }
            entity->link1078->alpha277 = entity->alpha277;
            *(GameVec3 *)&entity->link1078->value25C = entity->link1078->transform.position;
        }
        if (!(entity->flags7A8 & 0x10)) {
            fn_800DD9A0(entity, lbl_802162E0);
            fn_800DD9A0(entity, lbl_802163C0);
            fn_800DD9A0(entity, lbl_802163F8);
            fn_800DD9A0(entity, lbl_80216388);
            fn_800DD9A0(entity, lbl_80216468);
            fn_800DD9A0(entity, lbl_80216430);
        }
        fn_800DD4C4(entity);
        fn_800A0A24(entity, 2);
    } else {
        if (lbl_803381B0->value52430 == 0) {
            entity->mode15B = 0;
        }
        if (entity->mode15B == 0) {
            if (!(lbl_803381B0->flagsA80 & 0x2000)) {
                lbl_8021E36C[entity->kind90](entity);
            } else {
                entity->state830 = 0;
            }
        } else if (entity->mode15B == 2) {
            fn_800A28EC(entity, 0);
        }
        if (entity->flags7A8 & 0x80000000) {
            fn_8019C5C0(entity);
        }
    }
}
