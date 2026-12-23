#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
} CtlC3E4;

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop7C8;

typedef struct {
    u8 pad0[0x10A];
    s16 value10A;
} OverlayDF20;

void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
int fn_800EA708(GameEntity **entities, u32 flags, int limit);
void fn_8018E65C(GameEntity *, s32, s32, s32);
void fn_8018D8C0(GameEntity *, s32);
void fn_8018DCA4(GameEntity *, s32);

void fn_8016C3E4(CtlC3E4 *e) {
    f32 step = lbl_803381B0->value52484;
    OverlayDF20 *overlay = (OverlayDF20 *)((u8 *)lbl_803381B0 + 0xDF20);
    Prop7C8 *prop;

    switch (e->state) {
    case 0:
        e->state++;
        break;
    case 1:
        for (prop = *(Prop7C8 **)((u8 *)lbl_803381B0 + 0xC);
             prop < *(Prop7C8 **)((u8 *)lbl_803381B0 + 0xC) + *(u32 *)((u8 *)lbl_803381B0 + 0x40); prop++) {
            if (prop->kind7B8 == 0x10 || prop->kind7B8 == 0x5B) {
                prop->flags178 |= 0x10;
                prop->valueA4 += step * 0.05f;
                if (prop->valueA4 > 1.0f) {
                    prop->valueA4 = 0.0f;
                }
                PSMTXTrans(prop->matrix27C, 0.0f, -prop->valueA4, 1.0f);
            }
        }
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            lbl_803381B0->flagsA98 &= ~0x40000000;
            if (lbl_803381B0->flagsAB0 & 0x10000000) {
                overlay->value10A = 0x40;
                lbl_803381B0->flagsA98 |= 0x40000000;
            }
            if (lbl_803381B0->flagsAB0 & 0x20000000) {
                overlay->value10A = 0x80;
                lbl_803381B0->flagsA98 |= 0x40000000;
            }
        }
        break;
    }
}

void fn_8016C560(CtlC3E4 *e) {
    GameEntity *list[256];
    GameEntity *obj;
    s16 i;
    s32 count;

    switch (e->state) {
    case 0:
        *(f32 *)((u8 *)lbl_803381B0 + 0x52424) = -50.0f;
        e->state++;
        break;
    case 1:
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            count = fn_800EA708(list, 0x22003, 0x20100080);
            for (i = 0; i < count; i++) {
                obj = list[i];
                if (obj->state97 == 1 || obj->state97 == 3) {
                    fn_8018E65C(obj, 3, 4, 1);
                    fn_8018E65C(obj, 2, 0, 1);
                    fn_8018E65C(obj, 2, 1, 1);
                    fn_8018D8C0(obj, 4);
                    fn_8018DCA4(obj, 0);
                    fn_8018DCA4(obj, 1);
                }
            }
        }
        break;
    }
}
