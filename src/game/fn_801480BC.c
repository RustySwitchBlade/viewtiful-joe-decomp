#include "game.h"

/* What fn_8000583C returns; only its first word is used here. */
typedef struct {
    u32 flags0;
} Entry;

/* The parts used here of the entities fn_80147EF4 creates. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0xA4 - 0x90];
    f32 baseA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x364 - 0x190];
    f32 value364;
    u8 pad368[0x780 - 0x368];
    Entry *entry780;
} StageActor;

/* The parts used here of what fn_800C513C returns. */
typedef struct {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x90 - 0x80];
    f32 value90;
    f32 value94;
    u8 pad98[0xD0 - 0x98];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 flags10C;
} Object513C;

typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 count9C;
    u8 pad9E[0xA4 - 0x9E];
    f32 timer;
    f32 limitA8;
    u8 padAC[0xD8 - 0xAC];
    StageActor *actorD8;
    GameEntity *actor;
    StageActor *actorE0;
    GameEntity *actorE4;
} StageCtl;

double fabs(double);
f32 sqrtf(f32);
u16 fn_8019D66C(void);
f32 fn_800E90EC(const GameVec3 *, const GameVec3 *);
void fn_80148914(s32, const GameVec3 *, s32, f32, f32, s32);
u8 *fn_800C54D4(s32, u32);
s32 fn_80129D10(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
int fn_80129E1C(void *, int, int);
void fn_8018A744(void *, s32);
s32 fn_8019CF9C(void *);
Object513C *fn_800C513C(int type, int a, const GameVec3 *position);
void fn_800C52FC(Object513C *object, u32 flags, int a, int b, int c, f32 x, f32 y, f32 z, f32 w);
u32 fn_8019D630(void);
void fn_8018F640(void *, s32, s32, s32, s32, f32, f32, f32);

/* Four-state stage script. Every call lowers the actor's z towards 14380; states 2 and 3 raise it again, up to
 * 14540. State 1 waits out a random limit; states 2 and 3 call fn_80148914 at two fixed points and at the middle
 * between them, state 2 only while the player is near the first point. State 3 ends when z reaches 14540: it
 * resets state91 and advances state90. */
void fn_801480BC(StageCtl *e)
{
    GameVec3 top;
    GameVec3 bottom;
    GameVec3 middle;
    GameVec3 size;
    GameEntity *actor = e->actor;
    f32 step = lbl_803381B0->value52484;

    top.x = 2200.0f;
    top.y = -3840.0f;
    top.z = 14749.0f;
    bottom.x = 2200.0f;
    bottom.y = -4080.0f;
    bottom.z = 14749.0f;
    size.y = size.x = fabs(bottom.y - top.y) / 64.0;
    middle.x = 2200.0f;
    middle.y = (top.y + bottom.y) * 0.5f;
    middle.z = 14749.0f;

    actor->transform.position.z -= step * 1.0666667f;
    if (actor->transform.position.z <= 14380.0f) actor->transform.position.z = 14380.0f;

    switch (e->state91) {
    case 0:
        e->timer = 0.0f;
        e->limitA8 = (u16)(fn_8019D66C() % 60) + 30;
        e->state91++;
        break;
    case 1:
        if (lbl_803381B0->flagsAA4 & 0x40000000) break;
        e->timer += step;
        if (e->timer > e->limitA8) {
            e->count9C = 0;
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        if (sqrtf(fn_800E90EC(&lbl_802C6280.vector19C, &top)) > 350.0f) break;
        if (fabs(lbl_802C6280.vector19C.y - top.y) > 500.0) break;
        actor->transform.position.z += step * 2.0666666f;
        if (actor->transform.position.z >= 14540.0f) actor->transform.position.z = 14540.0f;
        e->timer -= step;
        if (e->timer < 0.0f) {
            e->timer = 6.0f;
            if (e->count9C <= 2) {
                e->count9C++;
                fn_80148914(0x248, &middle, 0xFE, size.x, 2.0f, 0x10);
                fn_80148914(0x248, &middle, 0xFE, size.x, 4.0f, 0x10);
                fn_80148914(0x248, &top, 0xFE, 2.0f, 2.0f, 0x10);
                fn_80148914(0x248, &bottom, 0xFE, 2.0f, 2.0f, 0x10);
                fn_80129D10(1, 0x12);
            }
        }
        if (fn_800C54D4(0x248, 0x800000) != NULL) {
            if (lbl_803381B0->flagsAA4 & 0x40000000) {
                e->timer = 0.0f;
                e->state91++;
            }
        } else if (e->count9C > 2) {
            e->state91 = 0;
        }
        break;
    case 3:
        if (!(lbl_803381B0->flagsAA4 & 0x40000000)) {
            e->state91 = 0;
            break;
        }
        e->timer -= step;
        if (e->timer < 0.0f) {
            e->timer = 6.0f;
            fn_80148914(0x248, &middle, 0xFE, size.x, 4.0f, 0x10);
            fn_80148914(0x248, &middle, 0xFE, size.x, 8.0f, 0x10);
            fn_80148914(0x248, &top, 0xFE, 2.0f, 4.0f, 0x10);
            fn_80148914(0x248, &bottom, 0xFE, 2.0f, 4.0f, 0x10);
            fn_800E28FC(0x14000000, -1, 0, 10, 0);
            fn_80129D10(1, 0x13);
        }
        actor->transform.position.z += step * 5.3333335f;
        if (actor->transform.position.z >= 14540.0f) {
            actor->transform.position.z = 14540.0f;
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0xCC, 4, 6);
            fn_8009FEC0(0xE5, 4, 6);
            fn_80129D10(0, 0x5E);
            actor = e->actorE4;
            actor->flags17C &= ~0x40000000;
            e->state90++;
            e->state91 = 0;
        }
        break;
    }
}

/* Three-state stage script: raises actorD8's y to 450 above its baseA4, counts to 30, then resets state91 and
 * advances state90. */
void fn_8014858C(StageCtl *e)
{
    StageActor *actor = e->actorD8;

    switch (e->state91) {
    case 0:
        lbl_803381B0->flagsA80 |= 0xC0000;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2216.0f, -3900.0f, 14580.0f, 0.15f, 5.59f, 560.0f);
        fn_80129E1C(actor, 0, 5);
        e->timer = 0.0f;
        e->state91++;
        break;
    case 1:
        actor->position184.y += 10.0f;
        if (actor->position184.y >= actor->baseA4 + 450.0f) {
            actor->position184.y = actor->baseA4 + 450.0f;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129E1C(actor, 2, 5);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        e->timer += 1.0f;
        if (e->timer >= 30.0f) {
            actor->entry780->flags0 &= ~2;
            lbl_803381B0->flagsA90 |= 0x4000000;
            e->actorE0->flags8C |= 2;
            fn_8018A744(e, 0);
            e->state90++;
            e->state91 = 0;
        }
        break;
    }
}

/* Three-state stage script: waits for a flag of Game, lowers actorD8's y to its baseA4, counts to 30, then
 * calls fn_8018A744 and fn_8019CF9C on itself. */
void fn_8014872C(StageCtl *e)
{
    StageActor *actor = e->actorD8;
    StageActor *other = e->actorE0;

    switch (e->state91) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x400) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0xC6, 4, 6);
            fn_8009FEC0(0xCC, 4, 6);
            fn_8009FEC0(0xE5, 4, 6);
            lbl_803381B0->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2325.0f, -3840.0f, 14336.0f, 0.39f, 3.94f, 760.0f);
            fn_80129E1C(actor, 0, 5);
            e->state91++;
        }
        break;
    case 1:
        actor->position184.y -= 10.0f;
        if (actor->position184.y <= actor->baseA4) {
            actor->position184.y = actor->baseA4;
            fn_80005378(2, 0x14, 20.0f);
            fn_80129E1C(actor, 2, 5);
            e->timer = 0.0f;
            e->state91++;
        }
        break;
    case 2:
        e->timer += 1.0f;
        if (e->timer >= 30.0f) {
            actor->entry780->flags0 |= 2;
            lbl_803381B0->flagsA90 |= 0x2000000;
            other->value364 = 1000.0f;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

/* Creates an object with fn_800C513C, sets it up from the arguments and sets bits 4 and 2 of its flagsD0 at random. */
void fn_80148914(s32 type, const GameVec3 *position, s32 a, f32 x, f32 y, s32 b)
{
    Object513C *obj = fn_800C513C(type, 1, position);

    if (obj != NULL) {
        fn_800C52FC(obj, 0x8000, a, b, 0, 0.96f, 1.0f, 0.0f, 0.0f);
        obj->value90 = x;
        obj->value94 = y;
        obj->flags10C = 0x1040100;
        obj->flagsD0 |= 0x800000;
        obj->value7C = -1.5707964f;
        if (fn_8019D630() & 1) obj->flagsD0 |= 4;
        if (fn_8019D630() & 1) obj->flagsD0 |= 2;
    }
}

/* Calls fn_8018F640 on the script with fixed arguments. */
void fn_80148A00(StageCtl *e)
{
    fn_8018F640(e, -1, 0xFF, 1, 1, -4049.0f, 16560.0f, 0.0f);
}
