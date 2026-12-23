#include "game.h"

typedef f32 Mtx34[3][4];

/* Fields the shared GameEntity header does not name yet. */
typedef struct { u8 pad[0x9E]; s16 value9E; } Entity9E;
typedef struct { u8 pad[0x7DB]; u8 value7DB; } Entity7DB;
typedef struct { u8 pad[0xFB6]; s16 valueFB6; } EntityFB6;
#define VALUE9E(e) (((Entity9E *)(e))->value9E)
#define VALUE7DB(e) (((Entity7DB *)(e))->value7DB)
#define VALUEFB6(e) (((EntityFB6 *)(e))->valueFB6)

int fn_800E348C(GameEntity *entity, int a, int b, int c, int d);
int fn_800E36CC(GameEntity *entity);
void fn_800FE808(GameEntity *entity, f32 speed, f32 angle);
u32 fn_8019D630(void);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
void fn_80018CF0(GameEntity *entity, int modeA, int modeB);
void fn_80080E3C(GameEntity *entity);
int fn_80129E1C(GameEntity *entity, int sound, int b);
s32 fn_800C3358(void *object, s32 id);
void fn_8019CAC0(void *object);
void fn_800F89C4(Mtx34 m, GameVec3 rotation);
void fn_80080BF4(GameEntity *entity, Mtx34 m, GameVec3 *a, GameVec3 *b);
void fn_80080DB4(GameEntity *entity, int id, GameVec3 *v);
void fn_800A26D0(GameEntity *entity);
void fn_8007CA90(void *entity);
void fn_800FE8D8(GameEntity *entity, int a, int b, int c, int d);
void fn_800FE8C0(GameEntity *entity, int a, int b);

void fn_800800A8(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 dt = lbl_803381B0->value52484;
    u8 state = e->state92;
    Mtx34 m;
    GameVec3 a;
    GameVec3 b;
    struct GameWorldObject *object;

    switch (state) {
    case 0:
        fn_800E348C(e, 9, 0, 0, 3);
        e->flags8C &= ~0x8000;
        VALUEFB6(e) = 0;
        e->flags7A8 &= ~0x100;
        e->flags7A8 |= 0x10;
        e->state830 = 0xF0;
        e->timer7DC = 0.0f;
        if (e->state93 != 0) {
            if (e->transform.rotation.y < 1.5707964f) {
                e->transform.rotation.y = 3.1415927f;
            } else {
                e->transform.rotation.y = 0.0f;
            }
        } else {
            if (e->transform.rotation.y < 1.5707964f) {
                e->transform.rotation.y = 0.0f;
            } else {
                e->transform.rotation.y = 3.1415927f;
            }
        }
        e->state93 = 0;
        e->value7CC = 0.0f;
        e->state92++;
    case 1:
        if (fn_800E36CC(e)) {
            e->state92++;
        }
        fn_800FE808(e, dt * 4.0f, e->transform.rotation.y);
        break;
    case 2:
        fn_800E348C(e, 10, 0, 4, 1);
        e->index9C = (fn_8019D630() & 3) | 4;
        e->state92++;
    case 3:
        if (fn_800E36CC(e)) {
            e->state93++;
            if (e->state93 >= e->index9C) {
                e->state92 = 4;
            } else {
                e->state92 = 2;
            }
        }
        fn_800FE808(e, dt * 8.0f, e->transform.rotation.y);
        break;
    case 4:
        fn_800E348C(e, 11, 0, 0, 6);
        e->flags8C |= 0x8000;
        e->state92++;
    case 5:
        fn_800FE808(e, dt * 4.0f, e->transform.rotation.y);
        if (fn_800E36CC(e)) {
            e->state92++;
        }
        break;
    case 6:
        fn_800E348C(e, 3, 0, 0x10, 4);
        e->state7E7 = 1;
        if (e->transform.rotation.y < 1.5707964f) {
            e->transform.rotation.y = 0.0f;
        } else {
            e->transform.rotation.y = 3.1415927f;
        }
        e->value7EC = 13.0f;
        e->flags7E8 = 0x80000100;
        if (e->transform.rotation.y <= 1.5707964f) {
            e->flags7E8 = 0x82000100;
        } else {
            e->flags7E8 = 0x81000100;
        }
        e->state92++;
    case 7:
        fn_800E36CC(e);
        e->transform.rotation.y += fn_800E9358(&e->transform.position, &player->transform.position,
                                               e->transform.rotation.y, dt * 0.10471976f * 2.0f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->value7EC > 0.0f) {
            e->value7EC = dt * 1.4f + e->value7EC;
        } else {
            e->value7EC = dt * 1.5999999f + e->value7EC;
        }
        if (e->value7EC < 5.0f) {
            e->state92++;
        }
        break;
    case 8:
        fn_800E348C(e, 0x6D, 0, 1, 4);
        fn_80018CF0(e, 1, 1);
        e->flags17C &= ~0xC000;
        fn_80080E3C(e);
        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->index9C = 0;
        } else {
            e->index9C = 1;
        }
        VALUE9E(e) = 0;
        e->state92++;
    case 9:
        e->value7EC = dt * 1.8f;
        if (fn_800E36CC(e)) {
            VALUE9E(e)++;
            if (VALUE9E(e) > 1) {
                e->state92 = 10;
            } else {
                fn_80129E1C(e, 0x27, 0);
            }
        } else if ((lbl_803381B0->flagsAA4 & 0x40000000) && e->index9C != 0) {
            e->state92 = 10;
        }
        break;
    case 10:
        fn_800E348C(e, 0x6A, 0, 0, 4);
        fn_80018CF0(e, 2, 2);
        e->flags17C |= 0xC000;
        e->flags7A8 &= ~0x100;
        e->flags7A8 &= ~0x10;
        e->state830 = 0;
        e->countFB4 = 0;
        object = e->objectFE8;
        if (object != NULL && fn_800C3358(object, 0x297)) {
            fn_8019CAC0(object);
        }
        e->objectFE8 = NULL;
        object = e->objectFE4;
        if (object != NULL && fn_800C3358(object, 0x297)) {
            fn_8019CAC0(object);
        }
        e->objectFE4 = NULL;
        if (e->state94 == 0x14) {
            e->flag7D0 = 0;
        } else {
            e->flag7D0 += 6;
        }
        VALUE7DB(e) ^= 1;
        e->state92++;
    case 11:
        e->value7EC = dt * 1.8f;
        if (fn_800E36CC(e)) {
            e->state92 = 10;
        }
        if (e->valueF4 == 7.0f && VALUE7DB(e) != 0) {
            fn_800F89C4(m, e->transform.rotation);
            a.x = -9.0f;
            a.y = 163.0f;
            a.z = 26.0f;
            b.x = a.x;
            b.y = a.y + 100.0f;
            b.z = a.z;
            fn_80080BF4(e, m, &a, &b);
            a.x = -9.0f;
            a.y = 6.0f;
            a.z = 26.0f;
            b.x = a.x;
            b.y = a.y - 100.0f;
            b.z = a.z;
            fn_80080BF4(e, m, &a, &b);
        } else if (e->valueF4 == 10.0f && VALUE7DB(e) == 0) {
            fn_800F89C4(m, e->transform.rotation);
            a.x = -9.0f;
            a.y = 153.0f;
            a.z = 96.0f;
            b.x = a.x;
            b.y = a.y + 100.0f;
            b.z = a.z + 100.0f;
            fn_80080BF4(e, m, &a, &b);
            a.x = -9.0f;
            a.y = 43.0f;
            a.z = -26.0f;
            b.x = a.x;
            b.y = a.y - 100.0f;
            b.z = a.z - 100.0f;
            fn_80080BF4(e, m, &a, &b);
        } else if (e->valueF4 == 13.0f && VALUE7DB(e) != 0) {
            fn_800F89C4(m, e->transform.rotation);
            a.x = -9.0f;
            a.y = 96.0f;
            a.z = 116.0f;
            b.x = a.x;
            b.y = a.y;
            b.z = a.z + 100.0f;
            fn_80080BF4(e, m, &a, &b);
            a.x = -9.0f;
            a.y = 96.0f;
            a.z = -46.0f;
            b.x = a.x;
            b.y = a.y;
            b.z = a.z - 100.0f;
            fn_80080BF4(e, m, &a, &b);
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
        } else if (e->valueF4 == 16.0f && VALUE7DB(e) == 0) {
            fn_800F89C4(m, e->transform.rotation);
            a.x = -9.0f;
            a.y = 43.0f;
            a.z = 96.0f;
            b.x = a.x;
            b.y = a.y - 100.0f;
            b.z = a.z + 100.0f;
            fn_80080BF4(e, m, &a, &b);
            a.x = -9.0f;
            a.y = 153.0f;
            a.z = -26.0f;
            b.x = a.x;
            b.y = a.y + 100.0f;
            b.z = a.z - 100.0f;
            fn_80080BF4(e, m, &a, &b);
            if (e->state1041 == 1) {
                fn_800A26D0(e);
            }
        } else {
            goto skip;
        }
        a.x = 60.0f;
        a.y = 0.0f;
        a.z = 10.0f;
        fn_80080DB4(e, 12, &a);
        a.x = -55.0f;
        a.y = -5.0f;
        a.z = 0.0f;
        fn_80080DB4(e, 8, &a);
        fn_80129E1C(e, 0x18, 0);
        e->flags7A8 &= ~0x100;
    skip:
        if (e->valueF4 >= 32.0f) {
            if (e->state94 == 0x14) {
                fn_8007CA90(e);
            }
            if (e->flag7D0 > 4) {
                e->flag7D0 = 4;
            }
            fn_800FE8D8(e, 1, 1, 7, 0);
        }
        break;
    case 12:
        fn_800E36CC(e);
        if (e->transform.position.y <= e->referenceY && e->state7E7 == 0 && e->value7EC <= 0.0f) {
            if (e->state94 != 0x14 && e->flag7D0 > 5) {
                fn_800FE8C0(e, 1, 0x1E);
            } else {
                fn_800FE8C0(e, 1, 1);
            }
        } else {
            e->value7EC = dt * 0.79999995f + e->value7EC;
        }
        break;
    }
}
