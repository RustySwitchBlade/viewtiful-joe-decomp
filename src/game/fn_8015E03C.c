#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x1C4 - 0x91];
    s32 value1C4;
} StageCtl;

int fn_800EA708(GameEntity **entities, u32 flags, int limit);
void *fn_8011C894(s32);
void fn_8012A710(s32 *out, s32 value, s32 arg2, s32 arg3, s32 flags);
void fn_8015E410(GameVec3 *);
void fn_8015E5D8(GameEntity *);
s32 fn_8018A114(GameVec3 *position, s32 index);
void fn_8018E1F4(GameEntity *, s32);

/* Tests the listed entities with state97 1 or 3 against indices 1 and 2 of fn_8018A114. A hit sets that side's object's alpha
   to 255, otherwise 0x60; flag 4 of both objects is set for the second half of each frame-counter period. */
void fn_8015E03C(StageCtl *e) {
    GameVec3 pos;
    GameEntity *list[256];
    GameEntity *obj;
    GameEntity *first;
    GameEntity *second;
    GameVec3 *point;
    s32 left;
    s32 right;
    s32 count;
    s16 i;

    if (lbl_803381B0->flagsA90 & 0x20000000) {
        return;
    }
    switch (e->state) {
    case 0:
        e->state++;
        break;
    case 1:
        right = 0;
        count = fn_800EA708(list, 0x20003, 0x80);
        left = 0;
        for (i = 0; i < count; i++) {
            obj = list[i];
            if (obj->state97 == 1 || obj->state97 == 3) {
                point = &obj->vector19C;
                if (fn_8018A114(point, 1) != 0) {
                    left = 1;
                }
                if (fn_8018A114(point, 2) != 0) {
                    right = 1;
                }
                if (fn_8018A114(point, 1) != 0 || fn_8018A114(point, 2) != 0) {
                    fn_8015E5D8(obj);
                    if (obj->state97 == 1) {
                        fn_8018E1F4(obj, 3);
                    }
                    if (obj->state94 == 4 && obj->state97 == 3) {
                        fn_8018E1F4(obj, 3);
                    }
                    if (obj->state94 == 0xB5 && obj->state97 == 3) {
                        fn_8018E1F4(obj, 3);
                    }
                }
            }
        }
        if (lbl_803381B0->frameCount % (u32)(3.0f / lbl_803381B0->value52478) == 0) {
            if (left) {
                pos.x = 600.0f;
                pos.y = -50.0f;
                pos.z = 1300.0f;
                fn_8015E410(&pos);
                fn_8012A710(&e->value1C4, 1, 0x10, 0, 0);
            }
            if (right) {
                pos.x = 1600.0f;
                pos.y = -50.0f;
                pos.z = 1300.0f;
                fn_8015E410(&pos);
                fn_8012A710(&e->value1C4, 1, 0x10, 0, 0);
            }
        }
        first = fn_8011C894(1);
        second = fn_8011C894(0x1AF);
        if (first != NULL) {
            first->alpha277 = left ? 0xFF : 0x60;
        }
        if (second != NULL) {
            second->alpha277 = right ? 0xFF : 0x60;
        }
        if (lbl_803381B0->frameCount % (u32)(3.0f / lbl_803381B0->value52478) >=
            (u32)(3.0f / lbl_803381B0->value52478) / 2) {
            if (first != NULL) {
                first->flags8C |= 4;
            }
            if (second != NULL) {
                second->flags8C |= 4;
            }
        } else {
            if (first != NULL) {
                first->flags8C &= ~4;
            }
            if (second != NULL) {
                second->flags8C &= ~4;
            }
        }
        break;
    }
}
