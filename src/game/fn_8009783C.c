/* A hovering platform that follows the player: its setup (fn_8009783C) and update (fn_800979A4).
   The setup's pool holds a double and starts this file's 8-aligned .rodata at 0x801FE540; the
   update's pool follows it at 0x801FE55C. */
#include "game.h"
#include "game_entity.h"

#define PI 3.1415927f
#define ABS(x) ((x) < 0.0f ? -(x) : (x))

#define GAME lbl_803381B0

/* The entity fields this file touches, by offset: a hovering platform that follows the player. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x91 - 0x78];
    u8 state91;
    u8 pad92[2];
    u8 state94;
    u8 pad95[0x174 - 0x95];
    u32 flags174;
    u8 pad178[4];
    u32 flags17C;
    u8 pad180[0x19C - 0x180];
    GameVec3 vector19C;
    u8 pad1A8[0x25C - 0x1A8];
    GameVec3 origin25C;
    u8 pad268[8];
    f32 value270;
    u8 pad274[0x2D4 - 0x274];
    f32 referenceY;
    u8 pad2D8[8];
    f32 limit2E0;
    u8 pad2E4[0x304 - 0x2E4];
    void *link304;
    u8 pad308[0x58C - 0x308];
    f32 value58C;
    u8 pad590[0x5A4 - 0x590];
    f32 value5A4;
    u8 pad5A8[0x795 - 0x5A8];
    s8 group795;
    u8 pad796[0x7EC - 0x796];
    f32 value7EC;
    u8 pad7F0[0x9D4 - 0x7F0];
    f32 angle9D4;
    f32 angle9D8;
    u8 pad9DC[4];
    f32 value9E0;
    f32 value9E4;
    f32 value9E8;
    f32 value9EC;
    f32 value9F0;
    f32 value9F4;
    u8 pad9F8[4];
    f32 value9FC;
    f32 valueA00;
    f32 valueA04;
    u8 padA08[0xA14 - 0xA08];
    u32 flagsA14;
    u8 padA18[0xB34 - 0xA18];
    u32 soundB34;
    u32 soundB38;
    u32 soundB3C;
    u8 padB40[0xFB4 - 0xB40];
    struct Actor *targetFB4;
    u8 padFB8[0x1060 - 0xFB8];
    struct Actor *links1060[3];
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

extern f32 lbl_80338158;
extern f32 lbl_8021C748[];
extern f32 lbl_8021C780[];
extern GameVec3 lbl_802C641C;

f32 fn_800E90EC(const GameVec3 *, const GameVec3 *);
f32 sqrtf(f32);
void fn_8012A78C(void *);
void fn_8012A688(void *, s32, Actor *, s32, s32);
s32 fn_80126AC0(u16, s32);
void fn_8012A7CC(void *, GameVec3 *, s32, s16);
s32 fn_800E9938(void *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, s32, s32, s32, f32, f32, f32, f32);
s32 fn_80129E1C(Actor *, s32, s32);
void fn_80005378(s32, s32, f32);
f64 fn_801B5398(f64);
f64 fabs(f64);
f32 fabsf(f32);
void fn_800E9730(void *, GameVec3 *, s32, s32);

/* fn_8009783C, the setup routine of the platform below; its pool starts this file's .rodata. */
#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern u8 lbl_8021C710[];
void fn_800A3E34(GameEntity *entity, s32, s32, s32, s32, s32);
void fn_800DDA94(GameEntity *entity, void *table, s32);
GameEntity *fn_800F47C8(s32 a, s32 b, s32 c, s32 d, s32 e, f32 x, f32 y, f32 z, f32 w, s32 f, u8 group);
void fn_800EA618(void *link, GameEntity *entity, s32 mode);
void fn_801A8D30(GameEntity *entity, f32);

void fn_8009783C(GameEntity *entity)
{
    GameEntity *child;

    fn_800A3E34(entity, 200, 1, 0, 0, 0);
    entity->flags8C = 0x1017B007;
    fn_800DDA94(entity, lbl_8021C710, 1);
    fn_800DDA94(entity, lbl_8021C748, 1);
    AT(u32, entity, 0x5E4) |= 0x40;
    child = fn_800F47C8(-1, 7, 0xBC, 0, AT(s32, entity, 0x2D0), 0.0f, 0.0f, 0.0f, 0.0f, AT(s32, entity, 0x790),
                        AT(u8, entity, 0x794));
    AT(GameEntity *, entity, 0x1060) = child;
    if (child != NULL) {
        fn_800EA618((u8 *)child + 0x250, entity, 0);
    }
    if (AT(GameEntity *, entity, 0x1060) == NULL) {
        entity->flags7A8 |= 0x80000000;
    }
    AT(f32, entity, 0x9E4) = entity->transform.position.y;
    AT(f32, entity, 0x9E8) = entity->transform.position.y;
    AT(f32, entity, 0x9EC) = entity->transform.position.z;
    fn_801A8D30(entity, 1.5f);
    AT(f32, entity, 0x2E0) = 32000.0f;
    AT(f32, entity, 0x2D4) = -32000.0f;
    AT(f32, entity, 0x9E0) = (f32)(s32)entity->state95 * 50.0f;
    entity->kind90++;
}



/* One of the four sparkles the platform throws when it is boosted. */
#define SPARKLE(X, Y, Z, frame)                                                   \
    v.x = X;                                                                      \
    v.y = Y;                                                                      \
    v.z = Z;                                                                      \
    o = fn_800C513C(0x128, 0, &v);                                                \
    if (o != NULL) {                                                              \
        fn_800C52FC(o, 0x8000, 0xF0, frame, 1, 0.9f, 2.0f, 0.06f, 0.0f);         \
        o->flagsD0 |= 8;                                                          \
    }

/* A hovering platform that follows the player: picks its speed from the game's mode, keeps
   the right engine sound playing, rises or sinks toward its target height within its limits,
   and bobs and drifts in z while it waits. */
void fn_800979A4(Actor *e) {
    GameVec3 v;
    Actor *p = PLAYER;
    Actor *link = e->links1060[0];
    f32 wobble = 0.0f;
    s32 dir = 0;
    s32 mode;
    s32 kind;
    s32 flag;
    f32 base;
    f32 range;
    f32 limit;
    f32 d;
    f32 *tbl;
    GameWorldObject *o;

    switch (e->state91) {
    case 0:
        e->state91++;
        break;
    case 1:
        mode = 0;
        if (GAME->flagsAA4 & 0x08000000) {
            mode = 1;
        }
        if (GAME->flagsAA4 & 0x40000000) {
            mode = 2;
        }
        kind = (p->targetFB4 != NULL) ? p->targetFB4->state94 : 0;
        if ((e->flagsA14 & 0x08000000) && (GAME->flagsA8C & 0x2000) && kind == 0xB1) {
            e->value9E8 = e->value9FC;
            flag = 1;
        } else {
            flag = 0;
        }
        if (e->state94 == 0xB7) {
            if (flag != 0) {
                e->flags17C |= 0x20000000;
                e->flags17C &= ~0x08000000;
            } else {
                e->flags17C &= ~0x20000000;
                e->flags17C |= 0x08000000;
            }
        }
        if (flag != 0) {
            range = 800.0f;
        } else {
            range = 500.0f;
        }
        if (sqrtf(fn_800E90EC(&lbl_802C641C, &e->vector19C)) > range) {
            mode = 0;
        }
        if (GAME->flagsA70 & 0x08000000) {
            fn_8012A78C(&e->soundB34);
            fn_8012A78C(&e->soundB38);
            fn_8012A78C(&e->soundB3C);
        } else {
            if (mode == 0) {
                fn_8012A78C(&e->soundB38);
                fn_8012A78C(&e->soundB3C);
                fn_8012A688(&e->soundB34, 4, e, 2, 0);
                fn_8012A7CC(&e->soundB34, &e->vector19C, 0, fn_80126AC0(e->group795, 4));
            }
            if (mode == 1) {
                fn_8012A78C(&e->soundB34);
                fn_8012A78C(&e->soundB3C);
                fn_8012A688(&e->soundB38, 5, e, 2, 0);
                fn_8012A7CC(&e->soundB38, &e->vector19C, 0, fn_80126AC0(e->group795, 5));
            }
            if (mode == 2 && (GAME->flagsAA4 & 0x20000000)) {
                fn_8012A78C(&e->soundB34);
                fn_8012A78C(&e->soundB38);
                fn_8012A688(&e->soundB3C, 1, e, 2, 0);
                fn_8012A7CC(&e->soundB3C, &e->vector19C, 0, fn_80126AC0(e->group795, 1));
            }
        }
        if (link != NULL) {
            switch (mode) {
            case 0:
                link->rotation.y += 10.0f * PI / 180.0f;
                break;
            case 1:
                link->rotation.y += 20.0f * PI / 180.0f;
                break;
            case 2:
                link->rotation.y += 0.4f * PI / 180.0f;
                break;
            }
        }
        if (fn_800E9938(e->link304, 0) == 0) {
            tbl = lbl_8021C780;
        } else {
            tbl = lbl_8021C748;
        }
        e->value58C = tbl[2];
        e->value5A4 = tbl[8];
        switch (mode) {
        case 0:
            if (e->value9E4 < e->value9E8) {
                e->value7EC += 0.05f;
                dir = 1;
            }
            if (e->value9E4 > e->value9E8) {
                e->value7EC -= 0.05f;
                dir = 2;
            }
            if (e->value7EC > 2.0f) {
                e->value7EC = 2.0f;
            }
            if (e->value7EC < -2.0f) {
                e->value7EC = -2.0f;
            }
            break;
        case 1:
            e->value7EC += lbl_80338158 * 0.5f;
            if (e->value7EC > 6.0f) {
                e->value7EC = 6.0f;
            }
            break;
        case 2:
            e->value7EC -= lbl_80338158 * 0.5f;
            if (e->value7EC < -6.0f) {
                e->value7EC = -6.0f;
            }
            break;
        }
        e->value9E4 += e->value7EC;
        if (mode == 0) {
            if (dir == 1 && e->value9E4 >= e->value9E8) {
                e->value9E4 = e->value9E8;
                e->value7EC = 0.0f;
                e->angle9D8 = 0.0f;
            }
            if (dir == 2 && e->value9E4 <= e->value9E8) {
                e->value7EC = 0.0f;
                e->value9E4 = e->value9E8;
                e->angle9D8 = 180.0f;
            }
        }
        if (e->flagsA14 & 0x20000000) {
            if (e->value9E4 >= e->value9F0) {
                e->value9E4 = e->value9F0;
            }
        } else {
            if (e->value9E4 >= e->value9E8 + 2000.0f) {
                e->value9E4 = e->value9E8 + 2000.0f;
            }
        }
        if (e->flagsA14 & 0x10000000) {
            if (e->value9E4 <= e->value9F4) {
                e->value9E4 = e->value9F4;
            }
        } else {
            if (e->value9E4 <= e->value9E8 - 2000.0f) {
                e->value9E4 = e->value9E8 - 2000.0f;
            }
        }
        e->flags174 &= ~0x00300000;
        if (e->value9E4 > e->limit2E0) {
            e->value9E4 = e->limit2E0;
            e->flags174 |= 0x00200000;
            e->value7EC = 0.0f;
        }
        if (e->flagsA14 & 0x01000000) {
            e->flagsA14 &= ~0x01000000;
            if (!(e->flags174 & 0x40)) {
                SPARKLE(e->vector19C.x + 50.0f, e->vector19C.y, e->vector19C.z, 8)
                SPARKLE(e->vector19C.x - 50.0f, e->vector19C.y, e->vector19C.z, 9)
                SPARKLE(e->vector19C.x, e->vector19C.y, e->vector19C.z + 50.0f, 8)
                SPARKLE(e->vector19C.x, e->vector19C.y, e->vector19C.z - 50.0f, 9)
            }
        }
        limit = e->referenceY - (-lbl_8021C748[8] + lbl_8021C748[2]);
        if (e->value9E4 <= limit) {
            e->flags174 |= 0x00100000;
            e->value7EC = 0.0f;
            e->value9E4 = limit;
            if (limit <= e->valueA00) {
                if (e->flagsA14 & 0x40000000) {
                    goto settled;
                }
                e->flagsA14 |= 0x40000000;
                fn_80129E1C(e, 2, 0);
                fn_80005378(2, 10, 10.0f);
                e->flagsA14 |= 0x01000000;
            }
        } else {
            e->flagsA14 &= ~0x40000000;
        }
        if (!(e->flagsA14 & 0x40000000)) {
            if (e->value9E4 == e->value9E8 && e->value7EC == 0.0f && mode == 0) {
                e->angle9D8 += lbl_80338158 + lbl_80338158;
                if (e->angle9D8 >= 360.0f) {
                    e->angle9D8 -= 360.0f;
                }
                wobble = fn_801B5398(e->angle9D8 * PI / 180.0f) * 5.0 * lbl_80338158;
            } else {
                wobble = 0.0f;
            }
        }
    settled:
        e->valueA00 = e->value9E4;
        e->position.y = e->value9E4 + wobble;
        if (!(e->flagsA14 & 0x04000000) && !(e->flags174 & 0x00300000)) {
            if (flag == 0) {
                e->angle9D4 += lbl_80338158;
                if (e->angle9D4 >= 360.0f) {
                    e->angle9D4 -= 360.0f;
                }
                base = e->value9EC;
                e->position.z = fn_801B5398(e->angle9D4 * PI / 180.0f) * e->value9E0 + base;
            } else {
                e->valueA04 -= lbl_80338158;
                if (e->valueA04 <= 1.1920929e-07f) {
                    e->valueA04 = 180.0f;
                    fn_80129E1C(e, 0, 0);
                }
                d = p->position.z - e->position.z;
                if (fabsf(d) > 150.0f && fabsf(d) < 800.0f) {
                    if (e->position.z < p->position.z) {
                        e->value270 = lbl_80338158 * 0.2f + e->value270;
                        if (e->value270 > 8.0f) {
                            e->value270 = 8.0f;
                        }
                    } else {
                        e->value270 -= lbl_80338158 * 0.2f;
                        if (e->value270 < -8.0f) {
                            e->value270 = -8.0f;
                        }
                    }
                } else {
                    if (fabs(e->value270) > 1.1920929e-07f) {
                        if (e->value270 > 0.0f) {
                            e->value270 -= lbl_80338158 * 0.2f;
                            if (e->value270 < 0.0f) {
                                e->value270 = 0.0f;
                            }
                        } else {
                            e->value270 = lbl_80338158 * 0.2f + e->value270;
                            if (e->value270 > 0.0f) {
                                e->value270 = 0.0f;
                            }
                        }
                    }
                }
                e->position.z += e->value270 * lbl_80338158;
            }
        }
        if (!(e->flags174 & 0x20)) {
            v.x = e->position.x - e->origin25C.x;
            v.y = e->position.y - e->origin25C.y;
            v.z = e->position.z - e->origin25C.z;
            fn_800E9730(e->link304, &v, 1, 0);
        }
        break;
    }
}
