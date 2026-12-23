#include "types.h"
#include "game_math.h"

typedef struct ObjectInfo {
    s32 value0;
    u8 kind4;
    u8 state5;
    u8 state6;
    u8 state7;
} ObjectInfo;

typedef struct WorldObject {
    u8 pad0[0x74];
    GameVec3 rotation;
    u8 pad80[0x98 - 0x80];
    f32 value98;
    f32 value9C;
    u8 padA0[0xC4 - 0xA0];
    f32 valueC4;
    u8 padC8[0xD0 - 0xC8];
    u32 flagsD0;
    s16 valueD4;
    u8 padD6[0x10C - 0xD6];
    u32 flags10C;
    u8 pad110[0x114 - 0x110];
    ObjectInfo info114;
    u8 pad11C[0x230 - 0x11C];
    f32 value230;
    f32 value234;
    f32 value238;
} WorldObject;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    s32 value84;
    u8 pad88[0x90 - 0x88];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 pad94[0xA4 - 0x94];
    f32 valueA4;
    u8 padA8[0xAC - 0xA8];
    f32 timerAC;
    u8 padB0[0x174 - 0xB0];
    u32 flags174;
    u8 pad178[0x2D4 - 0x178];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7B0 - 0x797];
    f32 angle7B0;
    u8 pad7B4[0x7E7 - 0x7B4];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 speed7F0;
    u8 pad7F4[0x1044 - 0x7F4];
    WorldObject *object1044;
    u8 pad1048[0x1070 - 0x1048];
    WorldObject *object1070;
    u8 pad1074[0x10D2 - 0x1074];
    u16 value10D2;
    u16 value10D4;
    u8 pad10D6[0x10E4 - 0x10D6];
    u8 value10E4;
    u8 pad10E5[0x10F0 - 0x10E5];
    f32 value10F0;
    u8 pad10F4[0x10FC - 0x10F4];
    u16 value10FC;
    u16 value10FE;
    f32 value1100;
    u8 pad1104[0x110C - 0x1104];
    s32 value110C;
} Player;

typedef struct GameWork {
    u8 pad0[0xAA4];
    u32 flagsAA4;
    u8 padAA8[0x52452 - 0xAA8];
    u8 value52452;
    u8 pad52453[0x52484 - 0x52453];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern u8 lbl_80226E50[];

s32 fn_800C3358(void *, s32);
WorldObject *fn_800C503C(s32, s32, s32, s32);
void fn_800DD9A0(Player *, void *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
f32 fn_800E93E8(f32, f32, f32);
f32 fn_800E9F74(f32, int);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010FF68(Player *, int);
void *fn_80129D10(s32, s32);
void fn_8019CAC0(void *);

/*
 * State machine on state92. State 0 sets up and spawns the objects linked at 0x1044 and 0x1070, state 1 moves the
 * entity along angle2EC at a speed that doubles each call up to 12, and it leaves through fn_800FE8C0/fn_800FE8D8.
 * The products by 1.5f give the original's rounding of 10.8 and 10.2.
 */
void fn_801053C0(Player *e)
{
    f32 dt;
    f32 step;
    WorldObject *obj;

    dt = lbl_803381B0->value52484;
    step = dt * e->value1100;
    switch (e->state92) {
    case 0:
        fn_80129D10(0, 0x10);
        fn_80129D10(0, 0x41);
        fn_800E348C(e, 0x27, 0, 0, 1);
        e->value796 = e->value10FE = e->value10FC = 0;
        e->value10D2 = 0;
        e->value10D4 = 0;
        if (lbl_8026E954[0] & 0x04000000) {
            e->angle2EC = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x08000000) {
            e->angle2EC = 0.0f;
        }
        e->transform.rotation.y = e->angle2EC;
        e->timerAC = 0.0f;
        e->valueA4 = 1.0f;
        if (e->flags7E8 & 0x400) {
            e->flags7E8 |= 0x800;
        }
        e->flags7E8 |= 0x400;
        if (e->flags7E8 & 0x800) {
            e->flags7E8 |= 0x200;
        }
        e->speed7F0 = 1.0f;
        obj = fn_800C503C(0x124, 1, e->value84, 1);
        if (obj != NULL) {
            obj->flagsD0 |= 0x2000;
            obj->valueC4 = 0.9f;
            if (e->angle2EC == 3.1415927f) {
                obj->flagsD0 |= 4;
            }
            obj->rotation.x = 1.5707964f;
            obj->value98 = 2.0f;
        }
        if ((lbl_803381B0->flagsAA4 & 0x40000000) || (e->value10E4 != 0 && (e->value10D2 & 3) == 3)) {
            obj = e->object1070;
            if (obj != NULL && fn_800C3358(obj, 0x163) != 0) {
                fn_8019CAC0(obj);
            }
            obj = fn_800C503C(0x163, 0x2D, e->value84, 0x13);
            if (obj != NULL) {
                ObjectInfo *info = &obj->info114;

                obj->flags10C = 0x01040100;
                obj->value98 = 1.5f;
                obj->value9C = 0.02f;
                obj->value238 = 10.0f;
                obj->valueD4 = -1;
                info->value0 = 1;
                info->kind4 = e->kind90;
                info->state5 = e->state91;
                info->state6 = e->state92;
                info->state7 = e->state93;
            }
            e->object1070 = obj;
        }
        if (e->value110C != 0) {
            obj = e->object1044;
            if (obj != NULL) {
                fn_8019CAC0(obj);
            }
            if (lbl_803381B0->value52452 > 1) {
                obj = fn_800C503C(0x112, 0x2D, e->value84, 0x13);
            } else {
                obj = fn_800C503C(0x10F, 0x2D, e->value84, 0x13);
            }
            if (obj != NULL) {
                ObjectInfo *info = &obj->info114;

                obj->flags10C = 0x01040100;
                if (lbl_803381B0->value52452 > 1) {
                    obj->value98 = 3.0f;
                } else {
                    obj->value98 = 1.4f;
                }
                obj->value9C = 0.02f;
                if (e->angle2EC == 3.1415927f) {
                    obj->rotation.z = 0.7853982f;
                    obj->value230 = 20.0f;
                    obj->flagsD0 |= 4;
                } else {
                    obj->rotation.z = -0.7853982f;
                    obj->value230 = -20.0f;
                }
                obj->value234 = 20.0f;
                obj->value238 = 10.0f;
                obj->valueD4 = -1;
                info->value0 = 1;
                info->kind4 = e->kind90;
                info->state5 = e->state91;
                info->state6 = e->state92;
                info->state7 = e->state93;
            }
            e->object1044 = obj;
        }
        e->value10F0 = 0.0f;
        e->state92++;
    case 1:
        e->transform.rotation.y = e->angle2EC;
        e->speed7F0 *= 2.0f;
        if (e->speed7F0 > 12.0f) {
            e->speed7F0 = 12.0f;
        }
        if (e->flags174 & 0x20) {
            e->speed7F0 = 1.0f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->transform.rotation.y);
        if (e->flags174 & 0x20) {
            e->value7EC = -7.2f * 1.5f;
        } else {
            e->value7EC = -7.2f;
        }
        fn_800E36CC(e);
        fn_8010FF68(e, 8);
        if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
            obj = e->object1070;
            if (obj != NULL) {
                if (fn_800C3358(obj, 0x163) != 0) {
                    fn_8019CAC0(obj);
                }
                e->object1070 = NULL;
            }
        }
        if (e->timerAC >= 5.0f && e->value796 == 0) {
            fn_800DD9A0(e, lbl_80226E50);
        }
        e->timerAC = fn_800E9F74(e->timerAC + dt, 2);
        if (e->value10E4 == 0) {
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        } else if (e->value796 != 0) {
            if (!(e->flags7E8 & 0x200) || e->state93 != 0) {
                e->speed7F0 = -4.2f;
                e->state92++;
            } else {
                e->speed7F0 = 4.2f;
                e->state92 = 4;
                if (e->angle2EC >= 1.5707964f) {
                    e->angle2EC = 0.0f;
                } else {
                    e->angle2EC = 3.1415927f;
                }
                e->transform.rotation.y = e->angle2EC;
            }
            e->angle7B0 = e->angle2EC;
            obj = e->object1070;
            if (obj != NULL) {
                if (fn_800C3358(obj, 0x163) != 0) {
                    fn_8019CAC0(obj);
                }
                e->object1070 = NULL;
            }
            e->state7E7 = 1;
            e->value7EC = 6.8f * 1.5f;
            e->flags7E8 |= 0x80000500;
        } else if (e->transform.position.y <= e->referenceY) {
            e->state92 = 6;
        }
        break;
    case 2:
        fn_800E348C(e, 5, 0, 0, 6);
        e->state92++;
        break;
    case 4:
        fn_800E348C(e, 6, 0, 0, 6);
        e->state92++;
    case 3:
    case 5:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, step * 0.41887903f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        fn_800FE808(e, e->speed7F0 * step, e->angle7B0);
        if (e->transform.position.y <= e->referenceY && e->value7EC <= 0.0f) {
            fn_80129D10(0, 0x5A);
            fn_800FE8C0(e, 1, 1);
        } else {
            if (e->value7EC > 0.0f) {
                e->value7EC += step * 1.4f;
            } else {
                e->value7EC += step * 0.7f;
            }
        }
        break;
    case 6:
        fn_800E348C(e, 0x28, 0, 0, 2);
        obj = e->object1070;
        if (obj != NULL) {
            if (fn_800C3358(obj, 0x163) != 0) {
                fn_8019CAC0(obj);
            }
            e->object1070 = NULL;
        }
        e->valueA4 = 0.0f;
        e->state92++;
    case 7:
        fn_800E36CC(e);
        e->valueA4 += step;
        if (e->valueA4 > 5.0f) {
            e->state92++;
        }
        break;
    case 8:
        fn_800E348C(e, 1, 0, 1, 6);
        fn_80129D10(0, 0x5A);
        e->valueA4 = 0.0f;
        e->state92++;
    case 9:
        fn_800E36CC(e);
        e->valueA4 = fn_800E9F74(e->valueA4 + dt, 2);
        if (e->valueA4 > 5.0f) {
            fn_800FE8C0(e, 1, 5);
        }
        break;
    }
}
