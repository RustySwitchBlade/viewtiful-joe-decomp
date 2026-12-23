#include "game.h"
extern const f32 lbl_801FA140[];
extern const f32 lbl_801FA144[];
extern const f32 lbl_801FA148[];
extern u8 lbl_802162E0[];
extern u8 lbl_80216350[];
void fn_800DD9A0(GameEntity *e, void *a);
void fn_801A8D30(GameEntity *e, f32 a);
void fn_8004D6D4(GameEntity *e, u32 a, int b, int c, int d);
int fn_800E36CC(GameEntity *e);
int fn_800FE8C0(GameEntity *e, int a, int b);
void fn_8004C8B8(GameEntity *e) {
    e->valueB8C = e->value168;
    e->value2E8 = lbl_801FA140[0];
    fn_800DD9A0(e, lbl_802162E0);
    if (e->state95 != 0xF) {
        fn_800DD9A0(e, lbl_80216350);
        e->valueFAC = 1000;
        fn_801A8D30(e, lbl_801FA144[0]);
    } else {
        e->valueFAC = 0;
        e->flags8C |= 0x10;
        e->alpha277 = 0xF0;
    }
    e->flags8C |= 0x01000000;
    e->valueAD0 = 3;
    e->valueA48 = 2;
    e->valueA8C = 2;
    e->value78 = lbl_801FA148[0];
    e->value7C = lbl_801FA148[0];
    e->state830 = 0;
    e->valueB14 = 2;
    e->scale80 = lbl_801FA148[0];
    e->state1041 = 0;
    fn_8004D6D4(e, 0x80000000, 0, 0x11, 0);
    fn_800E36CC(e);
    e->flags7A8 |= 1;
    fn_800FE8C0(e, 1, 0);
    if (e->state95 == 0xF) {
        e->kind90 = 7;
        if (lbl_803381B0->flagsA70 & 0x08000000) {
            e->kind90 = 8;
        }
    } else if (e->state95 == 0xE) {
        e->kind90 = 8;
    } else {
        e->kind90 = 1;
    }
}
