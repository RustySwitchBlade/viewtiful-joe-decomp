#include "game.h"

void *fn_8009F844(s32);

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0xA4 - 0x91];
    f32 blink;
} Ctl1128;

void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *, GameEntity *, int);
void *fn_8011C894(s32);
void fn_8018E4FC(s32, s32);

void fn_80161128(Ctl1128 *e) {
    f32 step = F32AT(lbl_803381B0, 0x52484);
    GameEntity *obj;
    GameEntity *ent;
    void *part;
    f32 z;

    switch (e->state) {
    case 0:
        obj = (GameEntity *)fn_800F47C8(-1, 0x40047, 0x5C, 0, 0xFF, 0.0f, 748.0f, 110.0f, 10202.0f, 0x1000202, 0);
        if (obj != NULL) {
            F32AT(obj, 0x1B0) = 1.57079637f;
            F32AT(obj, 0x198) = 1.57079637f;
            F32AT(obj, 0x74) = 1.57079637f;
        }
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD1, 2, 0xFF, 0.0f, 0.0f, 0.0f, 4480.0f, 0x202, 0);
        if (obj != NULL) {
            F32AT(obj, 0xA4) = 500.0f;
            F32AT(obj, 0xA8) = 800.0f;
        }
        if (U32AT(lbl_803381B0, 0x124) & 4) {
            U32AT(lbl_803381B0, 0xA90) |= 0x800;
        }
        if (U32AT(lbl_803381B0, 0x124) & 2) {
            U32AT(lbl_803381B0, 0xA90) |= 0x400;
        }
        if (U32AT(lbl_803381B0, 0x124) & 1) {
            U32AT(lbl_803381B0, 0xA90) |= 0x200;
        }
        if (!(U32AT(lbl_803381B0, 0x124) & 4)) {
            ent = fn_8009F3C4(-1, 0x10160007, 0xB6, 3, 0xFF, 0.0f, 100.0f, -124.0f, 7536.0f, 0x1000202, 0xFF, 0);
            if (ent != NULL) {
                S16AT(ent, 0xA2) = 0x14;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 7, 0x16, 0, 0xFF, 0.0f, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (obj != NULL) {
                fn_800EA618((u8 *)obj + 0x250, ent, -1);
                U8AT(obj, 0x277) = 0x80;
                U32AT(obj, 0x8C) |= 0x10;
            }
        }
        if (!(U32AT(lbl_803381B0, 0x124) & 2)) {
            ent = fn_8009F3C4(-1, 0x10160007, 0xB6, 2, 0xFF, 0.0f, 100.0f, 325.0f, 6455.0f, 0x1000202, 0xFF, 0);
            if (ent != NULL) {
                S16AT(ent, 0xA2) = 0x15;
                F32AT(ent, 0x1A8) = 3.14159274f;
                F32AT(ent, 0x190) = 3.14159274f;
                F32AT(ent, 0x6C) = 3.14159274f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 7, 0x16, 0, 0xFF, 0.0f, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (obj != NULL) {
                fn_800EA618((u8 *)obj + 0x250, ent, -1);
                U8AT(obj, 0x277) = 0x80;
                U32AT(obj, 0x8C) |= 0x10;
            }
        }
        if (!(U32AT(lbl_803381B0, 0x124) & 1)) {
            ent = fn_8009F3C4(-1, 0x10160007, 0xB6, 2, 0xFF, 0.0f, 100.0f, 325.0f, 9051.0f, 0x1000202, 0xFF, 0);
            if (ent != NULL) {
                S16AT(ent, 0xA2) = 0x16;
                F32AT(ent, 0x1A8) = 3.14159274f;
                F32AT(ent, 0x190) = 3.14159274f;
                F32AT(ent, 0x6C) = 3.14159274f;
            }
            obj = (GameEntity *)fn_800F47C8(-1, 7, 0x16, 0, 0xFF, 0.0f, -200.0f, 0.0f, 0.0f, 0x1000202, 0);
            if (obj != NULL) {
                fn_800EA618((u8 *)obj + 0x250, ent, -1);
                U8AT(obj, 0x277) = 0x80;
                U32AT(obj, 0x8C) |= 0x10;
            }
        }
        if (U32AT(lbl_803381B0, 0x124) & 0x40) {
            z = 11785.0f;
        } else {
            z = 12900.0f;
        }
        fn_8009F3C4(-1, 0x10140007, 0x5D, 3, 0xFF, 0.0f, 0.0f, -1700.0f, 12900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5D, 2, 0xFF, 0.0f, 0.0f, -1100.0f, 12900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5D, 1, 0xFF, 0.0f, 0.0f, -500.0f, 12900.0f, 0x202, 0xFF, 0);
        fn_8009F3C4(-1, 0x10140007, 0x5D, 0, 0xFF, 0.0f, 0.0f, 100.0f, z, 0x202, 0xFF, 0);
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD1, 0, 0xFF, 0.0f, 0.0f, 400.0f, 12100.0f, 0x202, 0);
        if (obj != NULL) {
            F32AT(obj, 0xA4) = 400.0f;
            F32AT(obj, 0xA8) = 90.0f;
        }
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD1, 0, 0xFF, 0.0f, 0.0f, 400.0f, 12900.0f, 0x202, 0);
        if (obj != NULL) {
            F32AT(obj, 0xA4) = 100.0f;
            F32AT(obj, 0xA8) = 90.0f;
        }
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD1, 0, 0xFF, 0.0f, 0.0f, 400.0f, 13700.0f, 0x202, 0);
        if (obj != NULL) {
            F32AT(obj, 0xA4) = 400.0f;
            F32AT(obj, 0xA8) = 90.0f;
        }
        e->blink = 0.0f;
        e->state++;
        break;
    case 1:
        if (U32AT(lbl_803381B0, 0xA90) & 0x8000) {
            if (!(U32AT(lbl_803381B0, 0xA70) & 0x8000000)) {
                if (U32AT(lbl_803381B0, 0xAB0) & 0x40000000) {
                    F32AT(lbl_803381B0, 0x1B24) = 1000.0f;
                }
                if (U32AT(lbl_803381B0, 0xAB0) & 0x2000000) {
                    F32AT(lbl_803381B0, 0x1B24) = 560.0f;
                }
            }
            fn_8018E4FC(1, 0);
            fn_8018E4FC(3, 1);
        }
        fn_8018E4FC(2, 0);
        if (U32AT(lbl_803381B0, 0xA90) & 0x800) {
            U32AT(lbl_803381B0, 0x124) |= 4;
        }
        if (U32AT(lbl_803381B0, 0xA90) & 0x400) {
            U32AT(lbl_803381B0, 0x124) |= 2;
        }
        if (U32AT(lbl_803381B0, 0xA90) & 0x200) {
            U32AT(lbl_803381B0, 0x124) |= 1;
        }
        part = fn_8011C894(0xAF);
        U32AT(part, 0x8C) &= ~4;
        part = fn_8011C894(0xB0);
        U32AT(part, 0x8C) &= ~4;
        part = fn_8011C894(0xB1);
        U32AT(part, 0x8C) &= ~4;
        part = fn_8011C894(0xB2);
        U32AT(part, 0x8C) &= ~4;
        e->blink += step;
        if (e->blink >= 30.0f) {
            if (!(U32AT(lbl_803381B0, 0x124) & 0x40)) {
                part = fn_8011C894(0xAF);
                U32AT(part, 0x8C) |= 4;
                part = fn_8011C894(0xB1);
                U32AT(part, 0x8C) |= 4;
            } else {
                part = fn_8011C894(0xB0);
                U32AT(part, 0x8C) |= 4;
                part = fn_8011C894(0xB2);
                U32AT(part, 0x8C) |= 4;
            }
            if (e->blink >= 60.0f) {
                e->blink = 0.0f;
            }
        }
        if (U32AT(lbl_803381B0, 0x144) & 0x40000000) {
            U32AT(lbl_803381B0, 0x128) |= 1;
        }
        break;
    }
}

void fn_80161938(void) {
    f32 temp_f0;
    void *temp_r3;
    void *temp_r3_2;

    temp_r3 = fn_8009F844(0xB7);
    if (temp_r3 == NULL) {
        temp_r3_2 = fn_8009F3C4(-1, 0x6B707, 0xB7, 0, 0xFF, 0.0f, 250.0f, -400.0f, 10149.0f, 0x202, 0xFF, 0);
        if (temp_r3_2 != NULL) {
            (*(s32 *)((u8 *)temp_r3_2 + 0xA14)) = (s32) ((*(s32 *)((u8 *)temp_r3_2 + 0xA14)) | 0x20000000);
            (*(f32 *)((u8 *)temp_r3_2 + 0x9F0)) = (f32) -300.0f;
        }
    } else {
        temp_f0 = (*(f32 *)((u8 *)temp_r3 + 0x184)) - 4.0f;
        (*(f32 *)((u8 *)temp_r3 + 0x184)) = temp_f0;
        if ((temp_f0 <= 0.0f)) {
            (*(f32 *)((u8 *)temp_r3 + 0x184)) = (f32) 0.0f;
        }
    }
}

extern void (*lbl_80244190[])(GameEntity *);

void fn_801619FC(GameEntity *entity) {
    lbl_80244190[entity->kind90](entity);
}


typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub91;
    u8 pad92[0xDC - 0x92];
    GameEntity *gateDC;
    GameEntity *gateE0;
    GameEntity *lampE4;
    GameEntity *lampE8;
    GameEntity *lampEC;
    GameEntity *lampF0;
    u8 padF4[0x118 - 0xF4];
    GameEntity *props[14];
} Ctl1A34;

s32 fn_8019CF9C(void *e);

void fn_80161A34(Ctl1A34 *e) {
    u8 sub = e->sub91;

    if (sub == 0) {
        GameEntity *lamp;
        s32 kind = 1;
        if (U32AT(lbl_803381B0, 0x124) & 0x40) {
            kind = 2;
        }
        e->gateDC = fn_8009F3C4(-1, 0x10160007, 0x9F, kind, 0xFF, 0.0f, 0.0f, -4400.0f, 16720.0f, 0x1000202, 0xFF, 0);
        e->gateE0 = fn_8009F3C4(-1, 0x10160007, 0x9F, kind, 0xFF, 0.0f, 0.0f, -4400.0f, 16870.0f, 0x1000202, 0xFF, 0);
        e->props[0] = fn_8009F3C4(-1, 0x160047, 0x45, 0, 0xFF, 0.0f, 0.0f, -2746.0f, 15540.0f, 0x1200202, 0xFF, 0);
        e->props[1] = fn_8009F3C4(-1, 0x160047, 0x45, 1, 0xFF, 0.0f, 0.0f, -3132.0f, 15540.0f, 0x1200202, 0xFF, 0);
        e->props[2] = fn_8009F3C4(-1, 0x160047, 0x45, 2, 0xFF, 0.0f, 0.0f, -3343.0f, 15540.0f, 0x1200202, 0xFF, 0);
        e->props[3] = fn_8009F3C4(-1, 0x160047, 0x45, 3, 0xFF, 3.14159274f, 0.0f, -3537.0f, 15860.0f, 0x1200202, 0xFF, 0);
        e->props[4] = fn_8009F3C4(-1, 0x160047, 0x45, 4, 0xFF, 0.0f, 0.0f, -2938.0f, 15940.0f, 0x1200202, 0xFF, 0);
        e->props[5] = fn_8009F3C4(-1, 0x160047, 0x45, 5, 0xFF, 0.0f, 0.0f, -3344.0f, 15940.0f, 0x1200202, 0xFF, 0);
        e->props[6] = fn_8009F3C4(-1, 0x160047, 0x45, 6, 0xFF, 3.14159274f, 0.0f, -3344.0f, 16260.0f, 0x1200202, 0xFF, 0);
        e->props[7] = fn_8009F3C4(-1, 0x160047, 0x45, 7, 0xFF, 3.14159274f, 0.0f, -3536.0f, 16260.0f, 0x1200202, 0xFF, 0);
        e->props[8] = fn_8009F3C4(-1, 0x160047, 0x45, 8, 0xFF, 0.0f, 0.0f, -2843.0f, 16340.0f, 0x1200202, 0xFF, 0);
        e->props[9] = fn_8009F3C4(-1, 0x160047, 0x45, 9, 0xFF, 0.0f, 0.0f, -3036.0f, 16340.0f, 0x1200202, 0xFF, 0);
        e->props[10] = fn_8009F3C4(-1, 0x160047, 0x45, 10, 0xFF, 0.0f, 0.0f, -3631.0f, 16340.0f, 0x1200202, 0xFF, 0);
        e->props[11] = fn_8009F3C4(-1, 0x160047, 0x45, 11, 0xFF, 3.14159274f, 0.0f, -2940.0f, 16650.0f, 0x1200202, 0xFF, 0);
        e->props[12] = fn_8009F3C4(-1, 0x160047, 0x45, 12, 0xFF, 3.14159274f, 0.0f, -3344.0f, 16650.0f, 0x1200202, 0xFF, 0);
        e->props[13] = fn_8009F3C4(-1, 0x160047, 0x45, 13, 0xFF, 3.14159274f, 0.0f, -3536.0f, 16650.0f, 0x1200202, 0xFF, 0);
        e->lampE4 = (GameEntity *)fn_800F47C8(-1, 0x40047, 0x5C, 0, 0xFF, 0.0f, 0.0f, -4455.0f, 15711.0f, 0x1000202, 0);
        if (e->lampE4 != NULL) {
            U32AT(e->lampE4, 0x804) |= 0x40000000;
        }
        e->lampE8 = (GameEntity *)fn_800F47C8(-1, 0x40047, 0x5C, 0, 0xFF, 0.0f, 0.0f, -4455.0f, 16115.0f, 0x1000202, 0);
        if (e->lampE8 != NULL) {
            U32AT(e->lampE8, 0x804) |= 0x40000000;
        }
        e->lampEC = (GameEntity *)fn_800F47C8(-1, 0x40047, 0x5C, 0, 0xFF, 0.0f, 0.0f, -4455.0f, 16517.0f, 0x1000202, 0);
        if (e->lampEC != NULL) {
            U32AT(e->lampEC, 0x804) |= 0x40000000;
        }
        lamp = (GameEntity *)fn_800F47C8(-1, 0x40007, 0x5C, 1, 0xFF, 0.0f, 0.0f, -2060.0f, 15086.0f, 0x1000202, 0);
        e->lampF0 = lamp;
        if (lamp != NULL) {
            U32AT(lamp, 0x804) |= 0x40000000;
            F32AT(lamp, 0x1B0) = 3.14159274f;
            F32AT(lamp, 0x198) = 3.14159274f;
            F32AT(lamp, 0x74) = 3.14159274f;
        }
        fn_800F47C8(-1, 0x40007, 0x5C, 2, 0xFF, 0.0f, 0.0f, -2450.0f, 16815.0f, 0x1000202, 0);
        e->state++;
        e->sub91 = 0;
    }
    if (U32AT(lbl_803381B0, 0x124) & 0x40) {
        fn_8019CF9C(e);
    }
}



typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub91;
    u8 pad92[0x9C - 0x92];
    s16 count9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *objs[50];
    s16 pick[3];
} StageCtl;

void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A688(s32 *out, s32 value, void *object, s32 arg3, s32 flags);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800A0094(s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_8018A744(void *e, int a);
void fn_801636C0(StageCtl *);
s32 fn_8019D630(void);
extern void *lbl_80338248;
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_801A8898(s32);
GameEntity *fn_8009F8A4(s32, s32);
void fn_8008626C(void *);
void fn_80129D10(s32, s32);
void fn_80003480(void);
void fn_80003FEC(void);
void fn_800D75D4(s32);
s32 fn_8019CF9C(void *e);

void fn_80129E1C_raw(s32, s32, s32) __asm__("fn_80129E1C");

void fn_801620A8(void *arg0) {
    register s16 temp_r9 asm("r9");
    s32 temp_r29;
    u8 temp_r30;

    temp_r29 = (s32)fn_8009F844(0x45);
    temp_r30 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r30) {
    case 0:
        if ((*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) & 0x40000000) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x45, 3, 6);
            fn_800A0094(0x11C, 6);
            fn_800A0094(0x11F, 6);
            fn_800050EC(0, 0, 1);
            fn_80004FF8(17.0f, -3390.0f, 10721.0f, 0.67f, 4.05f, 1090.0f);
            fn_80129E1C_raw(temp_r29, 2, 5);
            (*(u16 *)((u8 *)arg0 + 0x9C)) = (u16) temp_r30;
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
            return;
        }
        return;
    case 1:
        temp_r9 = (*(u16 *)((u8 *)arg0 + 0x9C)) + 1;
        (*(u16 *)((u8 *)arg0 + 0x9C)) = (u16) temp_r9;
        if (temp_r9 > 0x78) {
            (*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) = (s32) ((*(s32 *)((u8 *)lbl_803381B0 + 0xC5C)) | 0x40000000);
            (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
            return;
        }
        break;
    case 2:
        fn_8018A744(arg0, 0);
        (*(u8 *)((u8 *)arg0 + 0x91)) = 0U;
        (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        break;
    }
}

typedef struct {
    u8 pad0[0xA90];
    u32 gates[2];
} GameGates;

#define GATES (((GameGates *)lbl_803381B0)->gates)
#define GATE_SET(i) (GATES[(i) >> 5] & (0x80000000u >> ((i) & 0x1F)))

void fn_80162208(StageCtl *e) {
    GameEntity *a = e->objs[1];
    GameEntity *b = e->objs[2];

    if (GATES[0] & 0x8000) {
        if (GATE_SET(e->pick[0]) && GATE_SET(e->pick[1]) && GATE_SET(e->pick[2])) {
            fn_800FE8C0(e, 5, 0);
            return;
        }
        if (GATES[0] & 0x4000) {
            GATES[0] &= ~0x4000;
            fn_800FE8C0(e, 6, 0);
            return;
        }
        {
            GameEntity *lamp = e->objs[3];
            fn_8012A688((s32 *)((u8 *)lamp + 0x848), 0, lamp, 5, 0);
            fn_8012A688((s32 *)((u8 *)lamp + 0x84C), 1, lamp, 5, 0);
        }
    }
    if ((U32AT(a, 0xA14) & 0x20000000) || (U32AT(b, 0xA14) & 0x20000000)) {
        fn_800FE8C0(e, 4, 0);
        return;
    }
    if (!(GATES[0] & 0x8000) && (U32AT(a, 0xA14) & 0x40000000) && (U32AT(b, 0xA14) & 0x40000000)) {
        fn_800FE8C0(e, 3, 0);
    }
}

void fn_80162378(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->objs[1];
    GameEntity *b = e->objs[2];
    GameVec3 vec;
    GameEntity *lamp;

    switch (e->sub91) {
    case 0:
        fn_800FE8C0(a, 1, 3);
        fn_800FE8C0(b, 1, 3);
        fn_80129E1C(a, 5, 5);
        fn_8018A344(3, 3);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x9F, 3, 6);
        fn_8009FEC0(0xCE, 4, 6);
        fn_8009FEC0(0x5C, 4, 6);
        fn_800A0094(0x11C, 6);
        fn_800A0094(0x11F, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(201.0f, -4270.0f, 11681.0f, 0.08f, 4.36f, 340.0f);
        e->timerA4 = 0.0f;
        e->sub91++;
        break;
    case 1:
        vec = *(GameVec3 *)((u8 *)player + 0x19C);
        vec.y += 100.0f;
        {
            u8 *overlay = (u8 *)lbl_80338248;
            U32AT(overlay, 0) |= 1;
            fn_8019D768(vec, (GameVec3 *)(overlay + 4));
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            U32AT(game, 0xA98) |= 0x100;
            e->timerA4 += 1.0f;
            if (e->timerA4 >= 60.0f) {
                U32AT(lbl_80338248, 0) &= ~1;
                U32AT(game, 0xA98) &= ~0x100;
                if (U32AT(game, 0xA90) & 0x8000) {
                    fn_8018A744(e, 0);
                    fn_800FE8C0(e, 2, 0);
                } else {
                    e->sub91++;
                }
            }
        }
        break;
    case 2:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(238.0f, -4340.0f, 11290.0f, -0.48f, 5.31f, 850.0f);
        lamp = e->objs[3];
        U32AT(lamp, 0x804) &= ~0x40000000;
        lamp = e->objs[4];
        U32AT(lamp, 0x804) &= ~0x40000000;
        lamp = e->objs[5];
        U32AT(lamp, 0x804) &= ~0x40000000;
        lamp = e->objs[6];
        U32AT(lamp, 0x804) &= ~0x40000000;
        fn_80129E1C(lamp, 2, 5);
        e->timerA4 = 0.0f;
        e->sub91++;
        break;
    case 3:
        e->timerA4 += 1.0f;
        if (e->timerA4 > 40.0f) {
            fn_801636C0(e);
            U32AT(lbl_803381B0, 0xA90) |= 0x8000;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(200.0f, -3190.0f, 11121.0f, 0.39f, 4.71f, 1630.0f);
            e->pick[0] = fn_8019D630() & 3;
            e->pick[1] = (fn_8019D630() & 3) | 4;
            {
                u32 roll = fn_8019D630();
                u8 *game = (u8 *)lbl_803381B0;
                e->pick[2] = (u8)(roll % 6) + 8;
                lamp = e->objs[e->pick[0] + 0x10];
                U32AT(lamp, 0xA14) |= 0x40000000;
                lamp = e->objs[e->pick[1] + 0x10];
                U32AT(lamp, 0xA14) |= 0x40000000;
                lamp = e->objs[e->pick[2] + 0x10];
                U32AT(lamp, 0xA14) |= 0x40000000;
                U32AT(game, 0xA90) |= 0x2000;
            }
            e->timerA4 = 0.0f;
            e->sub91++;
        }
        break;
    case 4:
        e->timerA4 += 1.0f;
        if (e->timerA4 > 120.0f) {
            U32AT(lbl_803381B0, 0xA90) &= ~0x2000;
            fn_8018A744(e, 0);
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}

void fn_801627F8(StageCtl *e) {
    int sub = e->sub91;
    GameEntity *a = e->objs[1];
    GameEntity *b = e->objs[2];
    GameEntity *lamp;

    switch ((u8)sub) {
    case 0:
        fn_800FE8C0(a, 1, 2);
        fn_800FE8C0(b, 1, 2);
        fn_80129E1C(a, 4, 5);
        fn_8018A344(3, 3);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x9F, 3, 6);
        fn_8009FEC0(0xCE, 4, 6);
        fn_8009FEC0(0x5C, 4, 6);
        fn_800A0094(0x11C, 6);
        fn_800A0094(0x11F, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(201.0f, -4270.0f, 11681.0f, 0.08f, 4.36f, 340.0f);
        e->timerA4 = 0.0f;
        e->sub91++;
        break;
    case 1:
        e->timerA4 += 1.0f;
        if (e->timerA4 >= 60.0f) {
            if (U32AT(lbl_803381B0, 0xA90) & 0x8000) {
                e->sub91 = sub + 1;
            } else {
                fn_8018A744(e, 0);
                fn_800FE8C0(e, 2, 0);
            }
        }
        break;
    case 2:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(238.0f, -4340.0f, 11290.0f, -0.48f, 5.31f, 850.0f);
        lamp = e->objs[3];
        U32AT(lamp, 0x804) |= 0x40000000;
        lamp = e->objs[4];
        U32AT(lamp, 0x804) |= 0x40000000;
        lamp = e->objs[5];
        U32AT(lamp, 0x804) |= 0x40000000;
        lamp = e->objs[6];
        U32AT(lamp, 0x804) |= 0x40000000;
        fn_80129E1C(lamp, 3, 5);
        e->timerA4 = 0.0f;
        e->sub91++;
        break;
    case 3:
        e->timerA4 += 1.0f;
        if (e->timerA4 > 60.0f) {
            fn_801636C0(e);
            fn_8018A744(e, 0);
            fn_800FE8C0(e, 2, 0);
        }
        break;
    }
}

void fn_80162A94(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameVec3 spots[4] = {
        {0.0f, 100.0f, 12900.0f},
        {0.0f, -500.0f, 12900.0f},
        {0.0f, -1100.0f, 12900.0f},
        {0.0f, -1700.0f, 12900.0f},
    };
    GameVec3 vec;
    GameEntity *lamp;
    GameEntity *ent;
    s16 i;

    switch (e->sub91) {
    case 0:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x5D, 3, 4);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x5C, 4, 6);
        fn_800A0094(0x11C, 6);
        fn_800A0094(0x11F, 6);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(200.0f, -3190.0f, 11121.0f, 0.39f, 4.71f, 1630.0f);
        e->timerA4 = 0.0f;
        e->sub91++;
        break;
    case 1:
        vec = *(GameVec3 *)((u8 *)player + 0x19C);
        vec.y += 100.0f;
        {
            u8 *overlay = (u8 *)lbl_80338248;
            U32AT(overlay, 0) |= 1;
            fn_8019D768(vec, (GameVec3 *)(overlay + 4));
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            U32AT(game, 0xA98) |= 0x100;
            e->timerA4 += 1.0f;
            if (e->timerA4 >= 60.0f) {
                U32AT(lbl_80338248, 0) &= ~1;
                U32AT(game, 0xA98) &= ~0x100;
                e->count9C = fn_800E28FC(0x4000000, 0, 0xFF, 0x1E, 0);
                e->sub91++;
            }
        }
        break;
    case 2:
        if (fn_800E2A20(e->count9C) != 0) {
            fn_800E2A5C(e->count9C);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x1E, 0);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(200.0f, 70.0f, 6200.0f, 0.15f, 3.63f, 540.0f);
            lamp = e->objs[3];
            U32AT(lamp, 0x804) |= 0x40000000;
            lamp = e->objs[4];
            U32AT(lamp, 0x804) |= 0x40000000;
            lamp = e->objs[5];
            U32AT(lamp, 0x804) |= 0x40000000;
            lamp = e->objs[6];
            U32AT(lamp, 0x804) |= 0x40000000;
            fn_801636C0(e);
            fn_801A8898(4);
            U32AT(lbl_803381B0, 0xA70) |= 0x80000;
            for (i = 0; i < 4; i++) {
                ent = fn_8009F8A4(0x5D, i);
                if (ent != NULL) {
                    *(GameVec3 *)((u8 *)ent + 0x184) = spots[i];
                    fn_8008626C(ent);
                }
            }
            fn_80129D10(1, 0xD);
            e->count9C = 0;
            e->timerA4 = 10.0f;
            e->sub91++;
        }
        break;
    case 3:
        ent = fn_8009F8A4(0x5D, 0);
        F32AT(ent, 0x18C) -= e->timerA4;
        if (e->count9C > 0x3C) {
            u32 range;
            e->timerA4 -= 0.1f;
            if (e->timerA4 < 0.0f) {
                e->timerA4 = 0.0f;
            }
            range = (u32)e->timerA4 >> 1;
            if (range == 0) {
                range = 1;
            }
            if (e->timerA4 > 0.0f) {
                F32AT(ent, 0x194) = (f32)((u32)fn_8019D630() % range) * 3.14159274f / 180.0f;
            }
        }
        if (++e->count9C > 0xF0) {
            e->count9C = fn_800E28FC(0x4000000, 0, 0xFF, 0x1E, 0);
            e->sub91++;
        }
        break;
    case 4:
        if (fn_800E2A20(e->count9C) != 0) {
            fn_800E2A5C(e->count9C);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x1E, 0);
            U32AT(lbl_803381B0, 0xA70) &= ~0x80000;
            fn_800050EC(0, 2, 0);
            fn_80003480();
            fn_80003FEC();
            e->sub91++;
        }
        break;
    case 5:
        fn_800D75D4(0xD);
        U32AT(lbl_803381B0, 0x124) |= 0x40;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_80163018(void *arg0) {
    f32 temp_f0;
    u8 temp_r0;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    switch ((s32) temp_r0) {
    case 0:
        fn_8018A344(3, 3);
        fn_8009FEC0(0x45, 3, 6);
        fn_8009FEC0(0x5C, 4, 6);
        fn_800A0094(0x11C, 6);
        fn_800A0094(0x11F, 6);
        (*(f32 *)((u8 *)arg0 + 0xA4)) = (f32) 0.0f;
        (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
        return;
    case 1:
        temp_f0 = (*(f32 *)((u8 *)arg0 + 0xA4)) + 1.0f;
        (*(f32 *)((u8 *)arg0 + 0xA4)) = temp_f0;
        if ((temp_f0 >= 60.0f)) {
            fn_800FE8C0(arg0, 4, 0);
        }
        return;
    }
}

void fn_8018A220(s32, s32, s32, f32, f32, f32);

void fn_801630F0(void) {
    if (!(lbl_803381B0->flagsA70 & 0x08000000) && ((s32) (*(s32 *)((u8 *)lbl_803381B0 + 0xAB0)) < 0)) {
        fn_8018A220(3, 1, 1, 0.0f, 738.0f, 4000.0f);
    }
}

s32 fn_80005378(s32, s32, f32);
s32 fn_800E99CC(s32, void *, s32);

void fn_80163150(StageCtl *e) {
    u8 sub = e->sub91;
    GameEntity *player = &lbl_802C6280;
    f32 step = F32AT(lbl_803381B0, 0x52484);
    GameEntity *x = e->objs[0];
    GameEntity *y = e->objs[1];
    GameEntity *z = e->objs[2];
    GameEntity *obj;
    s32 hit;

    switch (sub) {
    case 0:
        x = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, 0.0f, 100.0f, -955.0f, 9790.0f, 0x1000202, 0);
        e->objs[0] = x;
        if (x != NULL) {
            x->position184.y -= 450.0f;
            x->transform.rotation.x = 3.14159274f;
        }
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0x94, 0, 0xFF, 0.0f, 100.0f, -955.0f, 9790.0f, 0x1000202, 0);
        if (obj != NULL) {
            F32AT(obj, 0x190) = 3.14159274f;
        }
        x = (GameEntity *)fn_800F47C8(-1, 0x40007, 0xD3, 0, 0xFF, 0.0f, 100.0f, -955.0f, 9510.0f, 0x1000202, 0);
        e->objs[0] = x;
        if (x != NULL) {
            F32AT(x, 0xA4) = x->position184.y;
            x->transform.rotation.x = 3.14159274f;
        }
        obj = (GameEntity *)fn_800F47C8(-1, 0x40007, 0x94, 0, 0xFF, 0.0f, 100.0f, -955.0f, 9510.0f, 0x1000202, 0);
        if (obj != NULL) {
            F32AT(obj, 0x190) = 3.14159274f;
        }
        y = fn_8009F3C4(-1, 0x6B707, 0x8A, 0, 0xFF, 0.0f, 0.0f, -850.0f, 9228.0f, 0x202, 0xFF, 0);
        e->objs[1] = y;
        U32AT(y, 0x8C) &= ~0x1000;
        z = fn_8009F3C4(-1, 0x6B707, 0xB8, 0, 0xFF, 0.0f, 0.0f, -720.0f, 9320.0f, 0x202, 0xFF, 0);
        e->objs[2] = z;
        if (z != NULL) {
            F32AT(z, 0x190) = 3.14159274f;
        }
        e->count9C = 0;
        e->sub91++;
        break;
    case 1:
        if (y->position184.y <= -1000.0f) {
            y->value9EC = 9150.0f;
            y->value9E0 = 0.0f;
            y->position184.z = 9150.0f;
        }
        if (y->position184.y > -1000.0f && y->position184.y < -900.0f) {
            f32 t = (y->position184.y - -900.0f) / -100.0f;
            y->value9EC = t * -78.0f + 9228.0f;
            y->value9E0 = t * -100.0f + 100.0f;
        }
        if (y->position184.y >= -900.0f) {
            y->value9EC = 9228.0f;
            y->value9E0 = 100.0f;
        }
        hit = 0;
        if ((y->flags174 & 0x200000) && fn_800E99CC(U32AT(z, 0x304), y, 1) != 0) {
            hit = 1;
        }
        if ((player->flags174 & 0x200000) && fn_800E99CC(U32AT(z, 0x304), player, 1) != 0) {
            hit = 1;
        }
        if (hit) {
            z->position184.y += step * 0.4f;
        } else {
            z->position184.y -= step * 0.4f;
        }
        if (z->position184.y > -710.0f) {
            z->position184.y = -710.0f;
            if (!(GATES[0] & 0x1000)) {
                fn_80005378(2, 10, 10.0f);
                fn_80129D10(1, 5);
            }
            GATES[0] |= 0x1000;
        } else {
            GATES[0] &= ~0x1000;
        }
        if (z->position184.y < -720.0f) {
            z->position184.y = -720.0f;
        }
        if (GATES[0] & 0x1000) {
            if (x->position184.y != F32AT(x, 0xA4) - 450.0f) {
                x->position184.y -= step * 10.0f;
                if (x->position184.y <= F32AT(x, 0xA4) - 450.0f) {
                    x->position184.y = F32AT(x, 0xA4) - 450.0f;
                    fn_80005378(2, 0x14, 20.0f);
                    fn_80129E1C(x, 2, 5);
                }
            }
            if (e->count9C != 1) {
                fn_80129E1C(x, 0, 5);
            }
            e->count9C = 1;
        } else {
            if (x->position184.y != F32AT(x, 0xA4)) {
                x->position184.y += step * 30.0f;
                if (x->position184.y >= F32AT(x, 0xA4)) {
                    x->position184.y = F32AT(x, 0xA4);
                    fn_80005378(2, 0x14, 20.0f);
                    fn_80129E1C(x, 2, 5);
                }
            }
            if (e->count9C != 0) {
                fn_80129E1C(x, 0, 5);
            }
            e->count9C = 0;
        }
        break;
    }
}

void fn_801636C0(StageCtl *e) {
    s16 i;
    GameGates *game = (GameGates *)lbl_803381B0;

    game->gates[0] &= ~0xE000;
    for (i = 0; i < 14; i++) {
        game->gates[i >> 5] &= ~(0x80000000u >> (i & 0x1F));
        U32AT(e->objs[i + 0x10], 0xA14) &= ~0x40000000;
    }
}
