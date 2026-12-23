#include "game.h"

/* The entity as this function sees it, with the fields game_entity.h does not name. */
typedef struct Mover {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90;
    u8 state91;
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 valueA4;
    u8 padA8[0xB0 - 0xA8];
    f32 timerB0;
    u8 padB4[0xF4 - 0xB4];
    f32 valueF4;
    u8 padF8[0x174 - 0xF8];
    u32 flags174;
    u8 pad178[0x184 - 0x178];
    GameVec3 position184;
    u8 pad190[0x19C - 0x190];
    GameVec3 vector19C;
    u8 pad1A8[0x214 - 0x1A8];
    f32 angle214;
    u8 pad218[0x2EC - 0x218];
    f32 angle2EC;
    u8 pad2F0[0x794 - 0x2F0];
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0x7E7 - 0x7AC];
    u8 state7E7;
    u8 pad7E8[0x9B4 - 0x7E8];
    s16 mode9B4;
    u8 pad9B6[0xA24 - 0x9B6];
    GameVec3 pointA24;
    GameVec3 pointA30;
    GameVec3 pointA3C;
    s32 valueA48;
} Mover;

typedef struct HitTable {
    u8 pad0[0x1C];
    f32 scaleX, scaleY, scaleZ;
} HitTable;

void fn_8003B2D8(void *, s32);
void fn_800B32FC(void *thing, void (*callback)(void *, s32), u16 duration, u32 limit);
f32 fn_80032E28(Mover *);
f32 fn_800E93E8(f32 current, f32 target, f32 maxStep);
int fn_800A42C4(Mover *, int, int, u32, int);
int fn_80129E1C(Mover *, int, int);
int fn_800E36CC(Mover *);
Mover *fn_800B5A04(Mover *entity, s32 kind);
void fn_800FE808(Mover *, f32 speed, f32 angle);
void fn_800B33B8(Mover *);
void fn_800FE8C0(Mover *, int, int);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_800DD9A0(Mover *, HitTable *);
void fn_8003B5FC(GameVec3 *, s32, s16, s16, s16, s32);
void PSMTXRotRad(GameMatrix, char, f32);
void PSMTXMultVec(GameMatrix, GameVec3 *, GameVec3 *);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);
extern HitTable lbl_8021E644;

#define PLAYER ((Mover *)&lbl_802C6280)

/* Runs the entity's seven states: 0 stores two points, pointA24 100 above the player's vector19C and
   pointA30 offset from that by the entity's own position, raised 50, turned by the player's angle214; 1 calls
   fn_800FE8C0 and returns if pointA3C differs from pointA30, otherwise turns the entity towards the
   angle fn_80032E28 returns and goes on to 2; 2 to 5 wait on valueF4 or valueA4; 6 waits for a bit of
   flags174. In states 1 to 5 the table's scales and the last call's arguments follow timerB0. */
void fn_800AF4A4(Mover *e) {
    f32 step = lbl_803381B0->value52484;

    e->valueA4 += step;
    switch (e->state92) {
    case 0: {
        GameVec3 base;
        GameVec3 offset;
        GameMatrix m;

        base = PLAYER->vector19C;
        base.y += 100.0f;
        offset = e->transform.position;
        offset.y += 50.0f;
        PSMTXRotRad(m, 'y', PLAYER->angle214);
        PSMTXMultVec(m, &offset, &offset);
        PSVECAdd(&base, &offset, &offset);
        e->flags8C |= 0x01000000;
        e->valueA48 = 12;
        e->pointA24 = base;
        e->pointA30 = offset;
        e->flags7A8 |= 1;
        lbl_8021E644.scaleX = 45.0f;
        e->timerB0 = 1.0f;
        e->state92++;
        break;
    }
    case 1:
        if (e->pointA3C.x != e->pointA30.x || e->pointA3C.y != e->pointA30.y
            || e->pointA3C.z != e->pointA30.z) {
            e->state7E7 = 1;
            e->flags7A8 |= 0x20;
            fn_800FE8C0(e, 1, 1);
            return;
        }
        fn_800B32FC(e, fn_8003B2D8, 1000, 0);
        e->angle2EC = fn_80032E28(e);
        e->transform.rotation.y += fn_800E93E8(e->transform.rotation.y, e->angle2EC, 3.1415927f);
        while (e->transform.rotation.y >= 3.1415927f) {
            e->transform.rotation.y -= 6.2831855f;
        }
        while (e->transform.rotation.y <= -3.1415927f) {
            e->transform.rotation.y += 6.2831855f;
        }
        if (e->state91 == 2) {
            fn_800A42C4(e, 0xF, 0, 0, 3);
            fn_80129E1C(e, 0x17, 0);
        } else {
            fn_800A42C4(e, 0x17, 0, 0, 3);
            fn_80129E1C(e, 0x24, 0);
        }
        e->state92++;
    case 2:
        fn_800E36CC(e);
        if (e->valueF4 >= 17.0f) {
            e->mode9B4 |= 1;
            if (e->state91 == 2) {
                fn_800B5A04(e, 0);
            } else {
                fn_800B5A04(e, 1);
            }
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 3:
        if (e->valueA4 > 30.0f) {
            e->valueA4 = 0.0f;
            e->state92++;
            fn_80129E1C(e, 0x37, 0);
        }
        break;
    case 4:
        if (e->state91 == 2) {
            fn_800FE808(e, step * 40.0f, e->transform.rotation.y);
            if (e->valueA4 > 30.0f) {
                e->mode9B4 &= ~1;
                fn_800A42C4(e, 0xF, 0xD, 0, 1);
                e->valueA4 = 0.0f;
                e->state92++;
            }
        } else {
            fn_800FE808(e, step * 45.0f, e->transform.rotation.y);
            if (e->valueA4 > 30.0f) {
                e->mode9B4 &= ~1;
                fn_800A42C4(e, 0xF, 0x11, 0, 1);
                e->valueA4 = 0.0f;
                e->state92++;
            }
        }
        break;
    case 5:
        fn_800E36CC(e);
        if (e->valueA4 > 20.0f) {
            fn_80129E1C(e, 0x38, 0);
            fn_800B33B8(e);
            e->state92++;
        }
        break;
    case 6:
        fn_800E36CC(e);
        if (e->flags174 & 0x10000) {
            fn_800FE8C0(e, 1, 0x23);
        }
        break;
    }
    if (e->state92 >= 1 && e->state92 <= 5) {
        HitTable *table = &lbl_8021E644;
        GameVec3 pos;

        if (lbl_803381B0->flagsAA4 & 0x40000000) {
            e->timerB0 += step * 0.008333334f;
            if (e->timerB0 > 2.0f) {
                e->timerB0 = 2.0f;
            }
        }
        pos = e->position184;
        fn_800067D0(e->group794, e->flags8C & 0x80000, &pos, &e->transform.rotation, 0, &pos, 0, 0);
        table->scaleX = table->scaleY = table->scaleZ = e->timerB0 * 45.0f;
        fn_800DD9A0(e, table);
        fn_8003B5FC(&pos, e->timerB0 + 3.0f, e->timerB0 * 30.0f, e->timerB0 * 20.0f, e->timerB0 * 30.0f, 0x34D);
    }
}
