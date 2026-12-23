#include "game.h"

#define PI 3.1415927f

typedef struct {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 step92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    s16 value9E;
    u8 padA0[0xA4 - 0xA0];
    f32 timerA4;
    f32 speedA8;
    f32 valueAC;
    u8 padB0[0xB4 - 0xB0];
    GameVec3 positionB4;
    GameVec3 positionC0;
    u8 padCC[0xD8 - 0xCC];
    GameEntity *objD8;
    GameEntity *objDC;
    u8 padE0[0x1A0 - 0xE0];
    s16 value1A0;
} Ctl;

typedef struct {
    u32 flags;
    GameVec3 position;
} WorkDF20;

/* Fields of the main work area that game.h does not name yet. */
typedef struct {
    u8 pad0[0xAC0];
    u32 flagsAC0;
    u8 padAC4[0x1AF8 - 0xAC4];
    f32 cameraTargetY1AF8;
    f32 cameraTargetZ1AFC;
    u8 pad1B00[0x1B24 - 0x1B00];
    f32 value1B24;
    u8 pad1B28[0xDF20 - 0x1B28];
    WorkDF20 workDF20;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

/* A field GameEntity does not name yet: it points to a flag word. */
#define FLAGS304(e) (*(u32 **)((u8 *)(e) + 0x304))

extern GameEntity lbl_802C6280;

GameEntity *fn_8009F844(s32);
void fn_800D7704(GameVec3, GameVec3, s32, s32);
void fn_8018A744(void *, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800FE808(GameEntity *, f32, f32);
void PSVECSubtract(GameVec3 *, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
void fn_80005378(s32, s32, f32);
void fn_80005108(s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_801455B0(GameEntity *);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, f32, s32, f32, f32, f32, s32, s32, s32);
void fn_800D79D8(void);
void fn_8019CF9C(void *);

/* Steps state91: 0 passes two points to fn_800D7704, the first with its z 400 past that of the owner1060 of the
 * object fn_8009F844(0x24) returns, and places the objects at 0xD8 and 0xDC; 1 waits until value1A0 is set or
 * fn_8012A200 returns nonzero, then calls fn_800FE8C0. */
void fn_80144B70(Ctl *e) {
    WorkDF20 *work = &GW->workDF20;
    GameVec3 position = {284.0f, 550.0f, 24280.0f};
    GameVec3 to = {0.0f, 0.0f, 24500.0f};
    GameVec3 from = {0.0f, 0.0f, 19800.0f};
    GameEntity *entity = fn_8009F844(0x24);

    switch (e->state91) {
    case 0:
        if (entity != NULL) {
            from.z = entity->owner1060->position184.z + 400.0f;
        }
        fn_800D7704(from, to, 3, 1);
        work->flags &= ~1;
        lbl_803381B0->flagsA98 &= ~0x580;
        fn_800FE8C0(e->objDC, 1, 0);
        e->objDC->flags7A8 &= ~0x20;
        e->objD8->position184 = position;
        e->objD8->angle194 = -2.26f;
        e->objD8->flags8C |= 0x10100000;
        e->objD8->flags8C &= ~0x9000;
        *FLAGS304(e->objD8) &= ~0x4000000;
        e->objDC->position184 = e->positionC0;
        fn_8018A744(e, 1);
        lbl_803381B0->flagsC5C |= 0x800000;
        GW->flagsAC0 &= ~8;
        if (e->value1A0 == 0) {
            fn_8012A1C0(0);
        }
        e->state91++;
        break;
    case 1:
        if (e->value1A0 != 0) {
            fn_800FE8C0(e, 3, 0);
        } else if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            fn_800FE8C0(e, 3, 0);
            e->value1A0 = 1;
        }
        break;
    }
}

/* Steps state91 from 0 to 10, setting fields of lbl_802C6280, the main work area and the two objects at
 * 0xD8 and 0xDC; state 11, also entered when fn_8018AC50 returns nonzero, calls fn_800FE8C0. step92
 * makes its own two steps once state91 is past 4. */
void fn_80144E04(Ctl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *objD8 = e->objD8;
    GameEntity *objDC = e->objDC;
    WorkDF20 *work = &GW->workDF20;
    f32 step = lbl_803381B0->value52484;
    GameVec3 v;

    if (fn_8018AC50(e, NULL, NULL)) {
        e->state91 = 11;
    }
    switch (e->state91) {
    case 0:
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        e->state91++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            if (!fn_8012A4B0()) {
                return;
            }
            fn_8012A368(0x18);
            fn_800F93A4(player, 0, 0, 1, 10);
            player->angle194 = player->angle2EC = 0.0f;
            e->timer9C = 50;
            e->state91++;
        }
        break;
    case 2:
        GW->cameraTargetZ1AFC += 4.0f;
        GW->cameraTargetY1AF8 += 4.0f;
        if (--e->timer9C < 0) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2380.0f, 910.0f, 21512.0f, 0.77f, 4.99f, 1720.0f);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.3f;
            lbl_803381B0->flagsA98 |= 0x80;
            e->timer9C = 50;
            e->state91++;
        }
        break;
    case 3:
        if (e->timer9C == 35) {
            lbl_803381B0->flagsA98 &= ~0x80;
        }
        if (--e->timer9C < 0) {
            e->timer9C = 0;
            e->state91++;
        }
        break;
    case 4:
        if (--e->timer9C < 0) {
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 1.0f;
            e->timer9C = 200;
            e->state91++;
        }
        break;
    case 5:
        if (e->timer9C < 120) {
            GW->cameraTargetY1AF8 -= (1607.0f - e->positionB4.y) / 200.0f;
            GW->value1B24 -= 10.0f;
        }
        if (e->timer9C == 60) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2380.0f, 500.0f, 21512.0f, -0.1f, 5.69f, 600.0f);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.8f;
            e->state91++;
        }
        /* fall through */
    case 6:
        fn_801455B0(objD8);
        objD8->valueA8 = 0.005f;
        objD8->angle194 -= 0.010471975f;
        objD8->position184.y -= (1607.0f - e->positionB4.y) / 200.0f;
        objDC->position184.y -= (1607.0f - e->positionB4.y) / 200.0f;
        if (e->timer9C > 60) {
            fn_800FE808(objDC, step * 20.0f, objDC->angle194);
            PSVECSubtract(&objDC->transform.position, &objDC->vector19C, &v);
            PSVECAdd(&v, &objDC->position184, &objDC->position184);
        } else {
            objDC->angle194 += 0.02617994f;
            fn_800FE808(objDC, step * 10.0f, objDC->angle194);
            PSVECSubtract(&objDC->transform.position, &objDC->vector19C, &v);
            PSVECAdd(&v, &objDC->position184, &objDC->position184);
            objDC->position184.x += 7.0f;
        }
        if (e->timer9C == 60) {
            objDC->angle194 = 1.5707964f;
            objDC->flags8C |= 0x800000;
            objDC->position184 = e->positionC0;
            objDC->position184.x -= 800.0f;
            objDC->position184.y += 300.0f;
            objDC->position184.z += 400.0f;
        }
        if (e->timer9C == 59) {
            objDC->flags8C &= ~0x800000;
        }
        if (--e->timer9C < 0) {
            lbl_803381B0->flagsA98 |= 0x100;
            work->flags |= 1;
            v.x = 256.0f;
            v.y = 224.0f;
            v.z = 0.0f;
            work->position = v;
            fn_80005378(2, 30, 20.0f);
            e->timer9C = 20;
            e->state91++;
        }
        break;
    case 7:
        if (--e->timer9C < 0) {
            lbl_803381B0->flagsA98 |= 0x100;
            e->timer9C = 40;
            e->state91++;
        }
        break;
    case 8:
        if (--e->timer9C < 0) {
            work->flags &= ~1;
            lbl_803381B0->flagsA98 &= ~0x400;
            lbl_803381B0->flagsA98 &= ~0x100;
            e->timer9C = 60;
            e->state91++;
        }
        break;
    case 9:
        e->value9E -= 4;
        fn_80004FF8(2380.0f, 500.0f, e->value9E + 0x5408, -0.1f, 5.69f, 600.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 1.0f;
        if (--e->timer9C < 0) {
            fn_800050EC(0, 2, 1);
            fn_80005108(0, 1);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.2f;
            e->timer9C = 15;
            lbl_803381B0->flagsA98 |= 0x80;
            e->state91++;
        }
        break;
    case 10:
        if (--e->timer9C < 0) {
            lbl_803381B0->flagsA98 &= ~0x80;
            e->state91 = 11;
        }
        break;
    case 11:
        fn_800FE8C0(e, 2, 0);
        return;
    }
    switch (e->step92) {
    case 0:
        if (e->state91 > 4) {
            fn_8012A1C0(0);
            e->step92++;
        }
        break;
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            e->value1A0 = 1;
            e->step92++;
        }
        break;
    }
}

/* Moves the entity along a quadratic Bezier curve in x and z, from (value7AC, value7B4) to (value7C4, value7CC)
 * with the control point (405, 27000). timerB0 is the curve's parameter and grows by valueA8 per frame step. */
void fn_801455B0(GameEntity *e) {
    f32 step = lbl_803381B0->value52484;
    f32 y = 0.0f;
    f32 x = 405.0f;
    f32 z = 27000.0f;
    f32 t = e->timerB0;
    f32 s = 1.0f - t;

    e->flags7A8 |= 0x20;
    e->target7B8.x = x;
    e->target7B8.y = y;
    e->target7B8.z = z;
    e->position184.x = s * s * e->value7AC + 2.0f * t * s * x + t * t * e->value7C4;
    e->position184.z = s * s * e->value7B4 + 2.0f * t * s * z + t * t * e->value7CC;
    e->timerB0 += e->valueA8 * step;
}

/* Steps state91 from 0 to 6: moves the object at 0xD8 to a fixed position, slides and turns it at a
 * changing speed until its x is under 10, stores the object fn_8009F3C4 returns in its place, then
 * waits on that object's flags7A8 and on fn_8012A200 before calling fn_8019CF9C. */
void fn_8014564C(Ctl *e) {
    GameEntity *obj = e->objD8;
    GameEntity *other = e->objDC;
    GameVec3 v = {284.0f, 550.0f, 24280.0f};
    f32 step = lbl_803381B0->value52484;

    switch (e->state91) {
    case 0:
        if (other == NULL || !(other->flags8C & 1)) {
            e->state91++;
        }
        if (e->state91 == 1) {
            e->timerA4 = 60.0f;
        }
        break;
    case 1:
        e->timerA4 -= step;
        if (e->timerA4 < 0.0f) {
            fn_8018A344(1, 0);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_8009FEC0(0x18, 3, 6);
            fn_8009FEC0(0x6A, 3, 6);
            fn_8009FEC0(0x6B, 3, 6);
            fn_8009FEC0(0x93, 3, 6);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2386.0f, 590.0f, 20558.0f, 0.15f, 4.71f, 440.0f);
            e->positionB4 = obj->position184;
            obj->position184 = v;
            e->state91++;
        }
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(2473.0f, 540.0f, 20606.0f, -0.51f, 3.94f, 730.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 2.0f;
        lbl_803381B0->flagsA78 |= 0x8000000;
        if (obj->position184.x > e->positionB4.x * 0.5f) {
            e->speedA8 += 0.1f;
            e->valueAC += 0.01f;
        } else {
            e->speedA8 -= 0.1f;
            e->valueAC -= 0.01f;
        }
        obj->position184.x -= e->speedA8;
        obj->angle194 -= e->valueAC * PI / 180.0f;
        if (obj->position184.x < 10.0f) {
            e->timer9C = 120;
            fn_800FE8C0(obj, 1, 8);
            e->state91++;
        }
        break;
    case 3:
        if (--e->timer9C < 0) {
            e->state91++;
        }
        break;
    case 4:
        if (obj != NULL) {
            obj->flags7A8 |= 0x80000000;
        }
        e->objD8 = fn_8009F3C4(-1, 0x6B707, 0x18, 0, PI, 0xFF, 0.0f, 300.0f, e->positionB4.z, 0x300201, 2, 0);
        if (e->objD8 != NULL) {
            e->objD8->flagsA14 |= 0x20000;
            e->objD8->valueA0C = 0.0f;
            e->objD8->value9EC = 15.0f;
            fn_8018A744(e, 0);
            e->state91++;
        }
        break;
    case 5:
        if ((s32)obj->flags7A8 < 0) {
            fn_800D79D8();
            fn_8012A1C0(0);
            e->state91++;
        }
        break;
    case 6:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}
