#include "game_entity.h"

void fn_800E7168(GameEntity *entity, int a, int b, int c, void *d, void *e, int f, void *g, f32 x, f32 y, void *h, s32 i,
                 int j);

extern u8 lbl_8022348C[];
extern u8 lbl_8022356C[];
extern u8 lbl_80223570[];
extern u8 lbl_80223730[];
extern u8 lbl_802237F8[];
extern u8 lbl_802238D8[];
extern u8 lbl_802238DC[];
extern u8 lbl_80223A9C[];
extern s32 lbl_80337680;
extern s32 lbl_80337684;
extern s32 lbl_80337688;
extern s32 lbl_8033768C;

/* Calls fn_800E7168 with the arguments for the entity's state94; states 2 to 5 also clear bit 0x100 of flags8C. */
void fn_800E5ED0(GameEntity *entity)
{
    if (entity->state94 == 0) {
        fn_800E7168(entity, 3, 9, lbl_80337680, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 29.0f, -5.0f,
                    lbl_80223730, entity->unk250, 2);
    }
    if (entity->state94 == 1) {
        fn_800E7168(entity, 9, 9, lbl_80337680, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 21.0f, -16.0f,
                    lbl_80223730, entity->unk250, 2);
    }
    if (entity->state94 == 2) {
        fn_800E7168(entity, 5, 9, 0, lbl_8022348C, lbl_8022356C, 0, lbl_80223570, -5.0f, 17.0f,
                    lbl_80223730, entity->unk250, 0);
    }
    if (entity->state94 == 3) {
        fn_800E7168(entity, 9, 9, 0, lbl_8022348C, lbl_8022356C, 0, lbl_80223570, -4.0f, -11.0f,
                    lbl_80223730, entity->unk250, 0);
    }
    if (entity->state94 == 4) {
        fn_800E7168(entity, 7, 5, lbl_80337688, lbl_802237F8, lbl_802238D8, lbl_8033768C, lbl_802238DC, -9.0f, 1.0f,
                    lbl_80223A9C, entity->unk250, 2);
    }
    if (entity->state94 == 5) {
        fn_800E7168(entity, 2, 7, 0, lbl_802237F8, lbl_802238D8, 0, lbl_802238DC, 15.0f, -7.0f,
                    lbl_80223A9C, entity->unk250, 4);
    }
    if (entity->state94 == 6) {
        fn_800E7168(entity, 3, 9, lbl_80337680, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 34.0f, -8.0f,
                    lbl_80223730, entity->unk250, 4);
    }
    if (entity->state94 == 7) {
        fn_800E7168(entity, 9, 9, lbl_80337680, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 21.0f, -16.0f,
                    lbl_80223730, entity->unk250, 2);
    }
    if (entity->state94 == 8) {
        fn_800E7168(entity, 3, 9, lbl_80337680, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 34.0f, -8.0f,
                    lbl_80223730, entity->unk250, 4);
    }
    if (entity->state94 == 9) {
        fn_800E7168(entity, 3, 9, lbl_80337680, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 29.0f, -5.0f,
                    lbl_80223730, entity->unk250, 2);
    }
    if (entity->state94 == 10) {
        fn_800E7168(entity, 3, 9, 0, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 50.0f, -10.0f,
                    lbl_80223730, entity->unk250, 0);
    }
    if (entity->state94 == 11) {
        fn_800E7168(entity, 9, 9, 0, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 40.0f, -15.0f,
                    lbl_80223730, entity->unk250, 0);
    }
    if (entity->state94 == 12) {
        fn_800E7168(entity, 3, 9, 0, lbl_8022348C, lbl_8022356C, lbl_80337684, lbl_80223570, 80.0f, -10.0f,
                    lbl_80223730, entity->unk250, 0);
    }
    if (entity->state94 == 2) {
        entity->flags8C &= ~0x100;
    }
    if (entity->state94 == 3) {
        entity->flags8C &= ~0x100;
    }
    if (entity->state94 == 4) {
        entity->flags8C &= ~0x100;
    }
    if (entity->state94 == 5) {
        entity->flags8C &= ~0x100;
    }
}
