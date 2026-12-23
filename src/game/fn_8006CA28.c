#include "game.h"

/* The object fn_8006CA28 updates; only the fields used here. */
typedef struct FallingObject {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 state94;
    u8 state95;
    u8 pad96[0x9C - 0x96];
    s16 timer9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 angleA4;
    u8 padA8[0x250 - 0xA8];
    GameEntity *link250;
    u8 pad254[0x270 - 0x254];
    f32 speed270;
    u8 pad274[0x2AC - 0x274];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    s8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0x2D4 - 0x2C0];
    f32 referenceY;
    u8 pad2D8[0x2E0 - 0x2D8];
    f32 limit2E0;
    u8 pad2E4[0x7EC - 0x2E4];
    f32 speed7EC;
} FallingObject;

/* The part of a hit block entry used here. */
typedef struct HitSource {
    u8 pad0[0x28];
    FallingObject *owner28;
} HitSource;

/* The hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0x40];
    HitSource *source40;
    u8 pad44[0x100 - 0x44];
    s16 count100;
} HitInfo;

u32 fn_8019D630(void);
f64 fn_801B527C(f64);
void fn_800FE8C0(FallingObject *, s32, s32);

/* Updates the object by its state95: 0xF swings rotation.y and lets an unlinked object fall to referenceY; 0 moves it
   along z until its hit block has an entry. With state94 0x1F, 0x21 or 0x23 it also steps value2B4 every 11 calls. */
void fn_8006CA28(FallingObject *e)
{
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    f32 step = lbl_803381B0->value52484;

    switch (e->state95) {
    case 0xF:
        e->angleA4 += (f32)(s32)(u8)((fn_8019D630() & 3) / 100) + 0.02f;
        e->transform.rotation.y = fn_801B527C(e->angleA4) * 0.15f + 1.5707964f;
        if (e->link250 == NULL) {
            if (e->transform.position.y > e->limit2E0) {
                e->transform.position.y = e->limit2E0;
            }
            e->speed7EC -= step * 1.8f;
            if (e->speed7EC < -20.0f) {
                e->speed7EC = -20.0f;
            }
            e->transform.position.y += e->speed7EC * step;
            if (e->transform.position.y <= e->referenceY) {
                fn_800FE8C0(e, 3, 0);
            }
        }
        break;
    case 0:
        e->flags8C &= ~0x1000;
        e->transform.position.z += e->speed270 * step;
        if (hit->count100 > 0) {
            if (hit->source40->owner28->state95 == 0xF) {
                fn_800FE8C0(hit->source40->owner28, 2, 0);
            }
            fn_800FE8C0(e, 3, 0);
        }
        break;
    }
    switch (e->state94) {
    case 0x1F:
    case 0x21:
    case 0x23:
        if (++e->timer9C > 10) {
            e->timer9C = 0;
            e->value2BF = 1;
            e->value2AC = 0;
            e->value2B4++;
            if (e->state94 == 0x21) {
                if (e->value2B4 == 1) {
                    e->value2B4++;
                }
                if (e->value2B4 > 3) {
                    e->value2B4 = 0;
                }
            } else {
                if (e->value2B4 > 2) {
                    e->value2B4 = 0;
                }
            }
        }
        break;
    }
}
