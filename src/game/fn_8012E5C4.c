#include "game.h"

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 index9C;
    s16 timer9E;
    u8 padA0[0x158 - 0xA0];
    void *value158;
} Ctl;

/* The object an actor's object774 points at. */
typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
} Object774;

/* The entity fields this file touches, by offset: the player, the kind-6 object and the
   0xA88-byte actors of the stage's cast. */
typedef struct {
    u8 pad0[0x94];
    u8 kind94;
    u8 pad95[0x104 - 0x95];
    f32 value104;
    u8 pad108[0x178 - 0x108];
    u32 flags178;
    u32 flags17C;
    u8 pad180[4];
    GameVec3 position184;
    u8 pad190[4];
    f32 angle194;
    u8 pad198[0x2C4 - 0x198];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    Object774 *object774;
    u8 pad778[0x794 - 0x778];
    u8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0x7EC - 0x7AC];
    f32 value7EC;
    u8 pad7F0[0x831 - 0x7F0];
    u8 value831;
    u8 pad832[0xA88 - 0x832];
} Actor;

/* What fn_8009F844 (an entry of the 0x1270-byte list whose kind is 6) and fn_8009F3C4 return:
   the same fields, but longer than an actor. */
typedef struct {
    Actor base;
    u8 padA88[0x105E - 0xA88];
    u8 value105E;
} LongActor;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[4];
    Actor *actors8;   /* 0xA88-byte entries, count at 0x3C */
    u8 padC[0x3C - 0xC];
    u32 count3C;
    u8 pad40[0xE0 - 0x40];
    u16 valueE0;
    u8 padE2[0x100 - 0xE2];
    u32 flags100;
    u32 flags104;
    u8 pad108[0xA70 - 0x108];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xA8C - 0xA84];
    u32 flagsA8C;
    u8 padA90[0xA98 - 0xA90];
    u32 flagsA98;
    u8 padA9C[0x52488 - 0xA9C];
    void *value52488;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

extern u8 lbl_8023C144[];

s32 fn_800FE1AC(Actor *, s32);
LongActor *fn_8009F844(s32);
s32 fn_8018A344(s32, s32);
void fn_8012A368(s32);
void fn_801920D0(s32, void *, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_80130C64(GameVec3, s16, s32, s16, f32);
void fn_800FE8C0(Actor *, s32, s32);
void fn_800050EC(s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_8012A2E8(s32, s32, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
s32 fn_8018B57C(Actor *, s32);
void fn_8012F444(Ctl *);
void fn_8012ED4C(Ctl *);
void fn_80130604(Ctl *);
void fn_80130368(Ctl *);
void fn_800E1B18(void);
void fn_8009FC80(void);
void fn_8018A744(void *, s32);
void fn_8018996C(Actor *, s32);
void fn_8019C7CC(Actor *);
void fn_800A26D0(LongActor *);
void fn_8019CAC0(void *);
void fn_8018B500(s32, s32, s32);
LongActor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, s32);
void fn_8012A1C0(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_800E0744(s32);
void fn_8019CF9C(Ctl *);

/* A stage-script state machine keyed on the controller's state91: it waits for the kind-6 object
   to appear and then to go, sets the player's position, calls four further steps in state 5 until
   fn_8018AC50 returns nonzero, then passes eight kinds of actor to fn_8019C7CC, which unlinks them. */
void fn_8012E5C4(Ctl *e) {
    Actor *p = PLAYER;
    Actor *a;
    LongActor *o = NULL;
    GameVec3 pos;

    switch (e->state91) {
    case 0:
        p->flags17C |= 0x400;
        GW->valueE0 = 0;
        fn_800FE1AC(p, 0);
        if (fn_8009F844(6) != NULL) {
            e->state91++;
        }
        break;
    case 1:
        GW->valueE0 = 0;
        o = fn_8009F844(6);
        if (o == NULL) {
            fn_8018A344(1, 0);
            fn_8012A368(0xE);
            fn_801920D0(5, lbl_8023C144, 0);
            GW->flagsA8C |= 0x02000000;
            GW->valueE0 = 0;
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x88, 4, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(0xEA, 4, 6);
            fn_8009FEC0(0xEB, 4, 6);
            if (p->referenceY != p->position184.y) {
                fn_800F93A4(p, 5, 0, 0, 10);
            } else {
                fn_800F93A4(p, 0x37, 0, 0, 5);
            }
            e->index9C = fn_800E28FC(0x04000000, 0, 0xFF, 10, 0);
            e->timer9E = 0x14;
            e->state91++;
        }
        break;
    case 2:
        GW->valueE0 = 0;
        if (--e->timer9E < 0) {
            p->value7EC = 0.0f;
            p->position184.y = p->referenceY = 55.0f;
            p->position184.z = 6300.0f;
            pos = p->position184;
            pos.y += 60.0f;
            pos.x -= 30.0f;
            fn_80130C64(pos, 1000, p->group794, 3, 0.08f);
            fn_800FE8C0(p, 6, 0);
            fn_800F93A4(p, 0x37, 0, 0, 0);
            fn_8009FEC0(0x88, 4, 6);
            fn_8009FEC0(0x87, 4, 6);
            fn_8009FEC0(0x8D, 4, 6);
            fn_8009FEC0(0x8E, 4, 6);
            fn_8009FEC0(0x8F, 4, 6);
            fn_8009FEC0(1, 4, 6);
            fn_8009FEC0(2, 4, 6);
            p->angle194 = 0.0f;
            p->angle2EC = 0.0f;
            fn_800050EC(0, 1, 0);
            if (fn_800E2A20(e->index9C)) {
                p->position184.y = 55.0f;
                p->position184.z = 6300.0f;
                GW->flagsA80 |= 0x8000;
                fn_800E2A5C(e->index9C);
                e->index9C = 0;
                e->timer9E = 0;
                e->state91++;
            }
        }
        break;
    case 3:
        GW->valueE0 = 0;
        fn_8012A2E8(0, 0xC8, 0);
        GW->flagsA8C |= 0x02000000;
        GW->flagsA80 |= 0x00800000;
        fn_800FE8C0(p, 6, 0);
        p->flags17C |= 0x10000;
        p->flags17C &= ~0x4000;
        e->state91++;
        break;
    case 4:
        e->state91++;
        fn_800FE8C0(p, 6, 0);
        GW->valueE0 = 0;
        break;
    case 5:
        if (fn_8018AC50(e, NULL, NULL)) {
            if (!(GW->flags104 & 0x10000000)) {
                GW->flagsA70 |= 0x08000000;
            }
            e->state91 = 6;
            GW->valueE0 = 500;
            fn_8018B57C(p, 1);
            fn_800FE8C0(p, 6, 0);
        } else {
            fn_8012F444(e);
            fn_8012ED4C(e);
            fn_80130604(e);
            fn_80130368(e);
            fn_800E1B18();
        }
        break;
    case 6:
        e->state91++;
        /* fall through */
    case 7:
        GW->flagsA8C |= 0x8000;
        GW->flagsA98 &= ~0x400;
        GW->flagsA98 &= ~0x100;
        fn_8009FC80();
        p->value104 = 1.0f;
        p->flags2C4 &= ~0x40000;
        GW->entity0->flags2C4 &= ~0x40000;
        GW->entity0->flags178 |= 0x20000;
        GW->flagsA70 &= ~0x20;
        fn_8018A744(e, 0);
        p->angle2EC = 0.0f;
        fn_8018996C(p, 0xB);
        for (a = GW->actors8; a < &GW->actors8[GW->count3C]; a++) {
            if (a->kind94 == 0x87 || a->kind94 == 0x88 || a->kind94 == 0x8D || a->kind94 == 0x8E ||
                a->kind94 == 0x8F || a->kind94 == 0x8A || a->kind94 == 0x7F || a->kind94 == 2) {
                fn_8019C7CC(a);
            }
        }
        o = fn_8009F844(6);
        if (o != NULL) {
            fn_800A26D0(o);
            o->base.flags7A8 |= 0x80000000;
        }
        fn_8019CAC0(GW->value52488);
        if (!(GW->flags104 & 0x10000000)) {
            fn_8018B500(0x119, 3, 1);
            fn_800FE8C0(p, 6, 0);
            o = fn_8009F3C4(-1, 0x6B707, 0, 2, 0xFF, 3.1415927f, -300.0f, p->position184.y - 150.0f,
                            p->position184.z + 150.0f, 0x100511, p->value831, 0);
            if (o != NULL) {
                o->base.object774->flagsD0 |= 0x1000;
                o->value105E = 0;
                o->base.flags178 |= 0x10000;
            }
        } else {
            GW->flagsA70 &= ~0x08000000;
            fn_800FE8C0(p, 1, 0);
        }
        fn_8019CAC0(e->value158);
        fn_8012A1C0(0);
        fn_8012A478();
        GW->flagsA70 &= ~0x100;
        e->state91++;
        break;
    case 8:
        if (fn_8012A4B0() && fn_8012A200(0)) {
            fn_8012A0E4(0, 0);
            e->state91++;
        }
        break;
    case 9:
        GW->flags100 |= 0x80000000;
        fn_800E0744(0);
        fn_8019CF9C(e);
        break;
    }
}
