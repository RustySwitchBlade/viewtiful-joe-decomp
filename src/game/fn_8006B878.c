#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))
#define GAME ((GameView *)lbl_803381B0)

/* Fields the shared structs don't name yet; the one at 0x304 points to a flag word. */
#define FLAGS304(e) (*(u32 **)((u8 *)(e) + 0x304))
#define VALUE7F4(e) (*(s16 *)((u8 *)(e) + 0x7F4))
#define VALUE7F6(e) (*(s16 *)((u8 *)(e) + 0x7F6))
#define VALUE103C(e) (*(f32 *)((u8 *)(e) + 0x103C))

/* The game fields used here. */
typedef struct GameView {
    u8 pad0[0x114];
    u32 flags114;
    u8 pad118[0xA70 - 0x118];
    u32 flagsA70;
    u8 padA74[0xAA4 - 0xA74];
    u32 flagsAA4;
    u8 padAA8[0xAF4 - 0xAA8];
    s8 valueAF4;
    u8 padAF5[0xC8C - 0xAF5];
    u8 modeC8C;
    u8 modeC8D;
    u8 padC8E[0x5244E - 0xC8E];
    u8 value5244E;
    u8 pad5244F[0x52484 - 0x5244F];
    f32 value52484;
} GameView;

/* What the hit block's pointer at 0xC0 points to. */
typedef struct HitSource {
    u8 pad0[0x38];
    u32 flags38;
} HitSource;

/* The entity's hit block at 0x5E8. */
typedef struct HitInfo {
    u8 pad0[0xC0];
    HitSource *sourceC0;
    u8 padC4[0x100 - 0xC4];
    s16 value100;
    s16 value102;
} HitInfo;

extern u8 lbl_80218C18[];
extern u8 lbl_80218C50[];
extern u8 lbl_80218CC0[];
extern u8 lbl_80218D68[];
extern u8 lbl_80218DA0[];

void PSMTXMultVec(void *, GameVec3 *, GameVec3 *);
s32 fn_80005378(s32, s32, f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32, s32);
u8 *fn_800C513C(int type, int a, GameVec3 *pos);
void fn_800A3F44(GameEntity *, s32);
void fn_800DD9A0(GameEntity *, const void *);
void fn_800FE8C0(GameEntity *, int, int);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
int fn_80129E1C(GameEntity *, int, int);
s32 fn_8012A0C4(u16, s32);
void fn_8019BF80(s32);
u8 *fn_8019D610(s32, s32);
s32 fn_8019D630(void);
f32 fn_8019D704(void);

/* If the hit block's value102 is not 0, calls fn_800A3F44 and, when bit 0x40000000 of the game's word at 0xAA4 and
   bit 0x40 of the source's flags are set, sets value7EC to 8. */
void fn_8006B878(GameEntity *e)
{
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    HitSource *source;

    if (hit->value102 != 0) {
        source = hit->sourceC0;
        fn_800A3F44(e, 5);
        if ((GAME->flagsAA4 & 0x40000000) && (source->flags38 & 0x40)) {
            e->value7EC = 8.0f;
        }
    }
}

/* Sets the entity's flags and values, calls fn_800DD9A0 for two tables and moves kind90 on by one. */
void fn_8006B8E4(GameEntity *e)
{
    e->flags7A8 = 1;
    e->flags8C |= 0x7B707;
    e->flags8C &= ~0x700;
    e->flags8C |= 0x10100000;
    e->value2E8 = 10000.0f;
    e->flags8C &= ~0x1000;
    e->state830 = 0;
    e->valueFAC = 20000;
    fn_800DD9A0(e, lbl_80218C50);
    fn_800DD9A0(e, lbl_80218D68);
    VALUE7F6(e) = 0;
    VALUE7F4(e) = 1;
    e->referenceY -= 160.0f;
    e->kind90++;
}

/* State 0 waits for bit 0x8000 of the game's word at 0x114. State 1 then moves the entity along z by offset268.z,
   which grows by 0.02 a call up to 6, turns it about x to match, and calls fn_800FE970 for the entity itself each
   time (the first argument, lbl_802C6280, is unused there); countA0 counts down. */
void fn_8006B994(GameEntity *e) {
    f32 dt = GAME->value52484;
    GameEntity *player = &lbl_802C6280;
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    GameVec3 offset = { 0.0f, 0.0f, 0.0f };

    switch (e->state91) {
    case 0:
        if (GAME->valueAF4 == -1 && e->transform.position.y > player->transform.position.y
            && VALUE103C(e) <= 0.0f && e->kind90 <= 1) {
            fn_800DD9A0(e, lbl_80218C18);
        }
        if (FLAGS304(e) != NULL) {
            *FLAGS304(e) |= 0x4000000;
        }
        if (GAME->flags114 & 0x8000) {
            e->state91 = 1;
        }
        break;
    case 1:
        switch (e->state92) {
        case 0:
            if (FLAGS304(e) != NULL) {
                *FLAGS304(e) &= ~0x4000000;
            }
            fn_80129E1C(e, 3, 0);
            e->flags8C &= ~0x1000;
            e->state92++;
            break;
        case 1:
            if (fn_8012A0C4((s8)e->pad795, 3) == 0 && fn_8012A0C4((s8)e->pad795, 5) == 0) {
                fn_80129E1C(e, 5, 0);
            }
            e->transform.position.z += e->offset268.z * dt;
            e->transform.rotation.x += e->offset268.z * dt / 3.0f * GAME_PI / 180.0f;
            if (e->offset268.z < 6.0f) {
                e->offset268.z += 0.02f;
            }
            if (hit->value100 != 0) {
                fn_80005378(2, 5, 10.0f);
                if (!(GAME->flagsA70 & 0x8000000)) {
                    e->offset268.z *= 0.3f;
                    e->countA0 = 30;
                }
            }
            if (e->countA0 < 0) {
                fn_800DD9A0(e, lbl_80218DA0);
            }
            fn_800FE970(player, e, 0, &offset, 180.0f, 0x20005000, 10);
            e->countA0--;
            break;
        }
        break;
    }
}

/* While state91 is 1, runs a state machine on state92: state 0 sets value7EC to 16, state 1 changes value7EC by
   1.4 per time step until position.y is at most referenceY + 160, and state 2 calls fn_800FE8C0. In any other
   state91 it calls fn_80129E1C and fn_800FE8C0 at once. */
void fn_8006BC38(GameEntity *e)
{
    HitInfo *hit = (HitInfo *)((u8 *)e + 0x5E8);
    f32 dt = GAME->value52484;
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset = { 0.0f, 0.0f, 0.0f };

    if (GAME->modeC8C == 0 && GAME->modeC8D == 1 && GAME->valueAF4 == 0) {
        e->state91 = 0;
    }
    if (e->state91 == 1) {
        switch (e->state92) {
        case 0:
            fn_8019BF80(10);
            e->value7EC = 16.0f;
            e->timerB0 = 0.0f;
            e->state92++;
            break;
        case 1:
            if (e->value7EC < 0.0f) {
                if (GAME->flagsAA4 & 0x40000000) {
                    e->value7EC += 0.05f;
                }
                e->value7EC -= dt * 1.4f;
                e->timerB0 -= dt;
                if (hit->value100 > 0) {
                    e->timerB0 = 30.0f;
                }
                if (e->timerB0 < 0.0f) {
                    fn_800DD9A0(e, lbl_80218CC0);
                }
                fn_800FE970(player, e, 0, &offset, 150.0f, 0x20004000, 10);
            } else {
                if (GAME->flagsAA4 & 0x40000000) {
                    e->value7EC += 0.05f;
                }
                e->value7EC += dt * 1.4f;
            }
            if (e->transform.position.y <= e->referenceY + 160.0f) {
                e->state92++;
            }
            break;
        case 2:
            fn_800FE8C0(e, 0, 0);
            fn_80005378(2, 30, 20.0f);
            break;
        }
    } else {
        if (GAME->flagsAA4 & 0x01000000) {
            if (GAME->value5244E > 1) {
                fn_80129E1C(e, 1, 0);
            } else {
                fn_80129E1C(e, 0, 0);
            }
        } else {
            fn_80129E1C(e, 0, 0);
        }
        fn_800FE8C0(e, 0, 0);
        fn_8019BF80(10);
    }
    e->valueFAC = 20000;
    e->state830 = 0;
}

void fn_8006BEE0(GameEntity *obj)
{
    GameVec3 v;
    u8 *o;
    s16 i;

    fn_80129E1C(obj, 4, 0);
    fn_800067D0(AT(s8, obj, 0x794), obj->flags8C & 0x80000, &obj->transform.position, &obj->transform.rotation, 0, &v, 0, 0);
    o = fn_800C513C(0x126, 1, &v);
    if (o) {
        AT(f32, o, 0x9C) = 0.2f;
        AT(f32, o, 0x98) = 4.0f;
    }
    for (i = 0; i <= 5; i++) {
        o = fn_800C513C(i + 0x221, 2, &v);
        if (o) {
            f32 t;
            AT(f32, o, 0xC4) = 0.97f;
            AT(f32, o, 0x70) = -1.3f;
            t = (f32)(i + 1);
            AT(f32, o, 0x88) = t * 360.0f * (1.0f / 4096.0f);
            AT(f32, o, 0x5C) = 20.0f - (f32)(i * (fn_8019D630() & 5));
            AT(f32, o, 0x58) = fn_8019D704() * t * 15.0f;
            AT(f32, o, 0x60) = fn_8019D704() * t * 15.0f;
            AT(f32, o, 0x98) = 3.0f;
        }
    }
    obj->flags7A8 |= 0x80000000;
}

void fn_8006C0B0(void)
{
}

void fn_8006C0B4(u8 *obj)
{
    GameVec3 v;
    u8 *m = fn_8019D610(AT(s32, obj, 0x84), 0);
    u8 *o;

    v.x = AT(f32, m, 0x60);
    v.y = AT(f32, m, 0x64) - 200.0f;
    v.z = AT(f32, m, 0x68) - 100.0f;
    PSMTXMultVec(m, &v, &v);
    o = fn_800C513C(0x204, 1, &v);
    if (o) {
        AT(u32, o, 0xD0) |= 0x2000;
        AT(f32, o, 0x9C) = 0.1f;
    }
    v.x = AT(f32, m, 0x60);
    v.y = AT(f32, m, 0x64) - 200.0f;
    v.z = AT(f32, m, 0x68) + 100.0f;
    PSMTXMultVec(m, &v, &v);
    o = fn_800C513C(0x204, 1, &v);
    if (o) {
        AT(u32, o, 0xD0) |= 0x2004;
        AT(f32, o, 0x9C) = 0.1f;
    }
}
