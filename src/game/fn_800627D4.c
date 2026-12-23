#include "game.h"

s32 fn_80005378(s32, s32, f32);
void fn_80063B2C(GameEntity *, f32, f32, f32);
void fn_80063C74(GameEntity *);
void fn_800658AC(GameEntity *);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
extern f32 lbl_8033810C;

/* State handler: state92 steps through the phases. valueA4 times 1, 2 and 4; 3 and 5 move link1070 in z. */
void fn_800627D4(GameEntity *e)
{
    GameEntity *link = e->link1070;

    switch (e->state92) {
    case 0:
        if (lbl_803381B0->flagsA70 & 0x08000000) {
            fn_800FE8D8(e->owner1068, 1, 0, 0, 0);
            fn_800FE8D8(e->link106C, 1, 0, 0, 0);
            fn_800FE8D8(e->link1078, 1, 0, 0, 0);
            fn_800FE8D8(e->link1074, 1, 2, 0, 0);
            e->flagsA14 |= 0x40000000;
        } else {
            fn_800FE8D8(e->owner1068, 1, 2, 0, 0);
            fn_800FE8D8(e->link106C, 1, 2, 0, 0);
            fn_800FE8D8(e->link1078, 1, 2, 0, 0);
            fn_800FE8D8(e->link1074, 1, 2, 0, 0);
        }
        fn_80129E1C(e, 0x10, 0);
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->countA2 = 0;
        } else {
            e->countA2 = 1;
        }
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 1:
        if (lbl_803381B0->flagsA70 & 0x08000000) {
            e->valueA4 = 60.0f;
        }
        e->valueA4 += lbl_8033810C;
        if (!(e->flagsA14 & 0x40000000)) {
            break;
        }
        if (e->valueA4 >= 60.0f || ((lbl_803381B0->flagsAA4 & 0x40000000) && e->countA2 != 0)) {
            fn_800FE8D8(e->owner1068, 1, 0, 0, 0);
            fn_800FE8D8(e->link106C, 1, 0, 0, 0);
            fn_800FE8D8(e->link1078, 1, 0, 0, 0);
            fn_800FE8D8(e->link1074, 1, 2, 0, 0);
            e->mode9B4 = fn_80005378(2, -1, 6.0f);
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        e->flags8C |= 0x10;
        e->value275 = 255.0f - e->valueA4 * 191.0f / 60.0f;
        e->value276 = e->value275;
        e->valueA4 += lbl_8033810C;
        if (e->valueA4 >= 60.0f || ((lbl_803381B0->flagsAA4 & 0x40000000) && e->countA2 != 0)) {
            e->flags8C |= 0x10;
            e->value275 = 0x40;
            e->value276 = 0x40;
            fn_800658AC(e);
            fn_80005378(2, 0x1E, 30.0f);
            fn_80063B2C(link, 360.0f, 20.0f, 5.0f);
            fn_80063B2C(link, 300.0f, 15.0f, 4.0f);
            fn_80063B2C(link, 240.0f, 10.0f, 3.0f);
            fn_80063B2C(link, 180.0f, 5.0f, 2.0f);
            fn_80063B2C(link, 120.0f, 1.0f, 1.0f);
            fn_80063B2C(link, 120.0f, -3.0f, 2.0f);
            fn_80063C74(e);
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                fn_80129E1C(e, 0xE, 0);
            } else {
                fn_80129E1C(e, 0xC, 0);
            }
            e->state92++;
        }
        break;
    case 3:
        link->transform.position.z -= lbl_8033810C * 50.0f;
        if (link->transform.position.z <= -80.0f) {
            link->transform.position.z = -80.0f;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 4: {
        u32 value;

        e->flags8C |= 0x10;
        value = e->value275;
        value += 0x30;
        if (value > 0xFF) {
            value = 0xFF;
        }
        e->value275 = value;
        e->value276 = value;
        e->valueA4 += lbl_8033810C;
        if (e->valueA4 >= 20.0f) {
            e->flags8C &= ~0x10;
            e->value274 = 0xFF;
            e->value275 = 0xFF;
            e->value276 = 0xFF;
            e->state92++;
        }
        break;
    }
    case 5:
        link->transform.position.z += lbl_8033810C * 4.0f;
        if (link->transform.position.z >= 0.0f) {
            link->transform.position.z = 0.0f;
            e->timer9D8 = 60.0f;
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}
