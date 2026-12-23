#include "types.h"
#include "game_math.h"

typedef struct HitDef {
    s32 id;
    GameVec3 position;
    GameVec3 vector10;
    GameVec3 size;
    u32 flags;
    u16 value2C;
    u8 value2E;
    u8 value2F;
    u8 power;
    u8 pad31[3];
    u32 value34;
} HitDef;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x268 - 0x93];
    GameVec3 offset268;
    u8 pad274[0x2D4 - 0x274];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795;
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    u8 pad7F0[0x106C - 0x7F0];
    void *link106C;
    u8 pad1070[0x10D0 - 0x1070];
    u16 value10D0;
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[2];
    f32 value10D8;
    u8 pad10DC[0x10E4 - 0x10DC];
    u8 value10E4;
    u8 pad10E5[0x10F0 - 0x10E5];
    f32 value10F0;
    u8 pad10F4[0x10FC - 0x10F4];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xEC];
    u8 valueEC;
    u8 padED[0xF4 - 0xED];
    u32 flagsF4;
    u8 padF8[0x160 - 0xF8];
    u8 value160;
    u8 pad161[0xA70 - 0x161];
    u32 flagsA70;
    u8 padA74[0xAA4 - 0xA74];
    u32 flagsAA4;
    u8 padAA8[0x52484 - 0xAA8];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern HitDef lbl_80226C20;
extern HitDef lbl_80226C58;
extern HitDef lbl_80226C90;
extern HitDef lbl_80226CC8;
extern HitDef lbl_80226F30;
extern u8 lbl_80227220[][2];

s32 fn_800C3358(void *, s32);
void fn_800DD9A0(Player *, HitDef *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(void *);
void fn_800E9668(GameTransform *, const GameVec3 *);
void fn_800EA618(void *, Player *, int);
void *fn_800F47C8(f32, int, int, int, int, int, f32, f32, f32, int, u8);
void fn_800F9D48(void *);
s32 fn_800FE750(Player *, u32, u32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F614(Player *, s32, s32, s32);
void fn_8010F9EC(Player *, s32);
void fn_8010FB48(Player *, int);
void *fn_80129D10(s32, s32);
void fn_8019CAC0(void *);

void fn_801003F0(Player *e)
{
    HitDef hit;
    f32 dt;
    GameVec3 *offset;
    void *link;
    void *obj;
    s32 r;

    dt = lbl_803381B0->value52484 * e->value1100;
    e->transform.rotation.y = e->angle2EC;
    switch (e->state92) {
    case 0:
        if (lbl_8026E954[0] & 0x10001) {
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x20002) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        }
        if (e->transform.position.y > e->referenceY + 20.0f) {
            if (e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
        }
        if (e->state7E7 != 0) {
            if (e->value10D2 > lbl_803381B0->valueEC + 4) {
                e->value10D2 = 0;
            }
            e->value10D2 &= 3;
            if (!(lbl_803381B0->flagsF4 & 0x200) || e->value10E4 == 0) {
                e->value10D2 = 0;
            }
            e->value10D2 += 4;
        } else {
            if (e->value10D2 > lbl_803381B0->valueEC) {
                e->value10D2 = 0;
            }
            e->value10D2 &= 3;
        }
        fn_8010F614(e, 0, 0, 0);
        fn_8010F9EC(e, e->value10D2);
        switch (e->value10D2) {
        case 0:
            fn_800E348C(e, 0xC, 0, 0x10, 2);
            break;
        case 1:
            fn_800E348C(e, 0xD, 0, 0x10, 3);
            break;
        case 2:
            fn_800E348C(e, 0xE, 0, 0x10, 3);
            break;
        case 3:
            fn_800E348C(e, 0xF, 0, 0x10, 1);
            break;
        case 4:
            fn_800E348C(e, 0x14, 0, 0x10, 3);
            break;
        case 5:
            fn_800E348C(e, 0x15, 0, 0x10, 3);
            break;
        case 6:
            fn_800E348C(e, 0x16, 0, 0x10, 3);
            break;
        case 7:
            fn_800E348C(e, 0x17, 0, 0x10, 3);
            break;
        }
        fn_80129D10(0, e->value10D2 & 3);
        fn_80129D10(0, (e->value10D2 & 3) + 0x31);
        if (lbl_803381B0->value160 == 8 && e->value10E4 == 0 && (e->value10D2 & 3) == 3) {
            obj = fn_800F47C8(0.0f, -1, 7, 0xF8, 1, 0xFF, -60.0f, 0.0f, 0.0f, 0x202, e->group794);
            if (obj != 0) {
                fn_800EA618((u8 *)obj + 0x250, e, 6);
            }
        }
        e->value796 = e->value10FE = e->value10FC = 0;
        e->value10D0 = e->value10D2 & 3;
        if (e->state7E7 != 0) {
            e->value10D0 = (e->value10D2 & 3) + 4;
        }
        e->value10D2++;
        e->value10D8 = 1.0f;
        e->value10F0 = 0.0f;
        e->state92 = 1;
    case 1:
        offset = &e->offset268;
        if (fn_800FE750(e, lbl_80227220[e->value10D0][0], lbl_80227220[e->value10D0][1]) != 0) {
            switch (e->value10D0) {
            case 0:
                hit = lbl_80226C20;
                break;
            case 1:
                hit = lbl_80226C58;
                break;
            case 2:
                hit = lbl_80226C90;
                break;
            case 3:
                hit = lbl_80226CC8;
                break;
            case 4:
                hit = lbl_80226C20;
                break;
            case 5:
                hit = lbl_80226C58;
                break;
            case 6:
                hit = lbl_80226C58;
                break;
            case 7:
                hit = lbl_80226CC8;
                break;
            }
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                hit.size.x *= 2.8f;
                hit.size.y *= 2.8f;
                hit.size.z *= 2.8f;
            } else {
                hit.size.x *= 1.8f;
                hit.size.y *= 1.8f;
                hit.size.z *= 1.8f;
            }
            if (e->value10E4 != 0 && (lbl_803381B0->flagsAA4 & 0x08000000) && (e->value10D0 & 3) == 3) {
                hit.flags |= 0x400;
            }
            fn_800DD9A0(e, &hit);
            hit = lbl_80226F30;
            if (e->value10E4 != 0 && (lbl_803381B0->flagsAA4 & 0x08000000) && (e->value10D0 & 3) == 3) {
                hit.flags |= 0x400;
            }
            fn_800DD9A0(e, &hit);
        }
        r = fn_800FE750(e, 0, lbl_80227220[e->value10D0][1]);
        if (r != 0) {
            fn_8010FB48(e, e->value10D0);
        } else {
            link = e->link106C;
            if (link != 0) {
                if (fn_800C3358(link, 0x163) != 0) {
                    fn_8019CAC0(link);
                }
                e->link106C = 0;
            }
        }
        if ((lbl_8026E954[0] & 0x100) && e->value7EC > 0.0f) {
            e->value7EC = dt * 1.4f + e->value7EC;
        } else {
            e->value7EC = dt * 0.9f;
        }
        fn_800E9668(&e->transform, offset);
        if (fn_800E36CC(e) != 0) {
            if ((lbl_803381B0->flagsA70 & 0x08000010) != 0x08000000) {
                if (e->value796 == 0) {
                    if (e->value10D2 != 0) {
                        e->value10D4 = 0;
                    }
                    e->value10D2 = 0;
                } else {
                    fn_800F9D48(e);
                }
            }
            e->value796 = 0;
            if (e->transform.position.y > e->referenceY + 20.0f) {
                if (e->state7E7 == 0) {
                    fn_800FE8C0(e, 1, 0xF);
                    return;
                }
            }
            if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}
