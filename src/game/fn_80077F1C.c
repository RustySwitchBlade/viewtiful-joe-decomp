#include "game.h"
#include "game_entity.h"

f32 sinf(f32);
void fn_800F947C(s32, GameVec3 *, u8);
s32 fn_80129E1C(GameEntity *, s32, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8007807C(GameEntity *entity);

void fn_80077F1C(GameEntity *entity)
{
    f32 dt = lbl_803381B0->value52484;

    entity->value796 = 0;
    entity->state2C0 = 0;
    entity->state830 = 0;
    entity->flags7A8 &= ~0x10;
    entity->value7EC = dt * 1.8f;
    if (entity->countA2 == 0) {
        if (entity->countA0 > 1) {
            entity->countA2 = 1;
            entity->flags8C &= ~0x2000;
        }
        entity->countA0++;
    }
    entity->referenceY = -32000.0f;
    entity->value7AC += 0.04f;
    while (entity->value7AC >= 3.1415927f) {
        entity->value7AC -= 6.2831855f;
    }
    while (entity->value7AC <= -3.1415927f) {
        entity->value7AC += 6.2831855f;
    }
    entity->transform.rotation.y = sinf(entity->value7AC) * 0.01f + entity->transform.rotation.y;
}

void fn_8007805C(GameEntity *entity)
{
    fn_8007807C(entity);
}

/* Sets bits in flags7A8 and flags8C and flag7D0. Calls fn_800FE970 for the player and the entity with three offsets, or
   fn_800FE8C0(entity, 3, 0) if state2C0 is set. Turns the entity about y by 0.02 times the result of fn_8019D6A4, up or
   down by bit 0x1 of flags98, and calls fn_800FE8C0(entity, 3, 0) if it is not above referenceY and state7E7 is 0. */
void fn_8007807C(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 offset;

    entity->flags7A8 |= 0x10;
    entity->flags8C |= 0x3000;
    entity->flag7D0 = 1;
    if (entity->state2C0 != 0) {
        fn_800FE8C0(entity, 3, 0);
    } else {
        offset.x = 0.0f;
        offset.y = -40.0f;
        offset.z = 70.0f;
        fn_800FE970(player, entity, 0, &offset, 30.0f, 0x82800, 100);
        offset.x = 0.0f;
        offset.y = -40.0f;
        offset.z = 0.0f;
        fn_800FE970(player, entity, 0, &offset, 30.0f, 0x82800, 100);
        offset.x = 0.0f;
        offset.y = -40.0f;
        offset.z = -70.0f;
        fn_800FE970(player, entity, 0, &offset, 30.0f, 0x82800, 100);
    }
    if (entity->flags98 & 1) {
        entity->transform.rotation.y += fn_8019D6A4() * 0.02f;
    } else {
        entity->transform.rotation.y -= fn_8019D6A4() * 0.02f;
    }
    if (entity->transform.position.y <= entity->referenceY && entity->state7E7 == 0) {
        fn_800FE8C0(entity, 3, 0);
    }
}

/* y and z offsets of the pieces; only the first four rows are read here. */
static const f32 lbl_801FCB64[8][2] = {
    { 50.0f, 0.0f }, { 55.0f, -30.0f }, { 75.0f, 30.0f }, { 45.0f, 0.0f },
    { 70.0f, -30.0f }, { 70.0f, 30.0f }, { 40.0f, 0.0f }, { 10.0f, 0.0f },
};

void fn_80078220(GameEntity *e)
{
    GameVec3 v;
    GameEntity *hit = &lbl_802C6280;
    GameVec3 *pos;
    GameWorldObject *o;
    u32 i;

    fn_800F947C(0, &e->transform.position, e->value831);
    fn_80129E1C(e, 0, 0);

    for (i = 0; i < 4; i++) {
        o = fn_800C513C(i + 0x25D, 2, &e->transform.position);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->value70 = -1.3f;
            switch (i) {
            case 0:
                o->vector58.y = 10.0f - (f32)(i * (fn_8019D630() & 3));
                o->vector58.z = fn_8019D704() * 2.0f;
                break;
            case 1:
                o->vector58.y = (f32)(i * (fn_8019D630() & 3)) + 15.0f;
                o->vector58.z = -(fn_8019D704() * 3.0f);
                break;
            case 2:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                o->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                break;
            case 3:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                o->vector58.z = fn_8019D704() * 2.0f + -2.0f;
                break;
            }
            o->vector58.z *= 1.5f;
            o->position.y += lbl_801FCB64[i][0];
            o->position.z += lbl_801FCB64[i][1];
            o->position90.z = 1.9f;
            o->value88 = (f32)i * 360.0f / 4096.0f;
        }
    }

    pos = &e->transform.position;
    for (i = 1; i < 3; i++) {
        o = fn_800C513C(0x25F, 2, pos);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->value70 = -1.3f;
            o->vector58.y = fn_8019D704() * (f32)i * 2.0f + 15.0f;
            if (i & 1) {
                o->vector58.z = fn_8019D704() * 2.0f + -2.0f;
            } else {
                o->vector58.z = fn_8019D704() * 2.0f + 2.0f;
            }
            o->vector58.z *= 1.5f;
            o->position.y += 85.0f;
            o->position.z += (f32)(i * 50);
            o->position90.z = 1.9f;
            o->vector74.z = -1.5707964f;
            o->vector74.z += fn_8019D704() * 2.0f;
            if (i & 1) {
                o->value88 = (f32)(-i) * 360.0f / 4096.0f;
            } else {
                o->value88 = (f32)(i) * 360.0f / 4096.0f;
            }
        }
    }

    for (i = 1; i < 3; i++) {
        o = fn_800C513C(0x25F, 2, pos);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->value70 = -1.3f;
            o->vector58.y = fn_8019D704() * (f32)i + 15.0f;
            if (i & 1) {
                o->vector58.z = fn_8019D704() * 2.0f + -2.0f;
            } else {
                o->vector58.z = fn_8019D704() * 2.0f + 2.0f;
            }
            o->vector58.z *= 1.5f;
            o->position.y += 70.0f;
            o->position.z -= (f32)(i * 50);
            o->position90.z = 1.9f;
            o->vector74.z = -1.5707964f;
            o->vector74.z += fn_8019D704() * 2.0f;
            if (i & 1) {
                o->value88 = (f32)(i) * 360.0f / 4096.0f;
            } else {
                o->value88 = (f32)(-i) * 360.0f / 4096.0f;
            }
        }
    }

    for (i = 0; i < 3; i++) {
        o = fn_800C513C(i + 0x261, 2, pos);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->position.y += 90.0f;
            o->position.z += (f32)(i * 50);
            o->value88 = (f32)(i + 3) * 360.0f / 4096.0f;
            o->flags10C = 0x01040100;
            o->value70 = -1.3f;
            if (i & 1) {
                o->value88 = (f32)(-(i * 3)) * 360.0f / 4096.0f;
            } else {
                o->value88 = (f32)(i * 3) * 360.0f / 4096.0f;
            }
            o->vector74.z = -1.5707964f;
            o->vector74.z += fn_8019D704() * 2.0f;
            o->position90.z = 2.0f;
            switch (i) {
            case 0:
                o->vector58.y = 13.0f - (f32)(i * (fn_8019D630() & 7));
                o->vector58.z = (f32)(i * (fn_8019D630() & 1) * 2) + -0.5f;
                break;
            case 1:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7) * 2) + 14.0f;
                o->vector58.z = (f32)(i * (fn_8019D630() & 3)) + 0.5f;
                break;
            case 2:
                o->vector58.y = (f32)(i * (fn_8019D630() & 7)) + 9.0f;
                o->vector58.z = -3.0f - (f32)(i * (fn_8019D630() & 3));
                break;
            }
        }
    }

    for (i = 1; i < 3; i++) {
        o = fn_800C513C(i + 0x261, 2, pos);
        if (o) {
            o->flags248 |= 0x40000;
            o->group24C = e->group794;
            o->valueC4 = 0.97f;
            o->position.y += 80.0f;
            o->position.z -= (f32)(i * 50);
            o->value88 = (f32)(i + 3) * 360.0f / 4096.0f;
            o->flags10C = 0x01040100;
            o->value70 = -1.3f;
            if (i & 1) {
                o->value88 = (f32)(i * 3) * 360.0f / 4096.0f;
            } else {
                o->value88 = (f32)(-(i * 3)) * 360.0f / 4096.0f;
            }
            o->vector74.z = -1.5707964f;
            o->vector74.z += fn_8019D704() * 2.0f;
            o->position90.z = 2.0f;
            switch (i) {
            case 0:
                o->vector58.y = 14.0f - (f32)i * fn_8019D704() * 2.0f;
                o->vector58.z = (f32)i * fn_8019D704() + -0.5f;
                break;
            case 1:
                o->vector58.y = fn_8019D704() + 5.0f;
                o->vector58.z = fn_8019D704() + 0.5f;
                break;
            case 2:
                o->vector58.y = fn_8019D704() * 2.0f * 2.0f + 9.0f;
                o->vector58.z = -3.0f - fn_8019D704() * 2.0f;
                break;
            }
        }
    }

    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 60.0f;
    fn_800FE970(hit, e, 0, &v, 50.0f, 0x2800, 100);
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = -60.0f;
    fn_800FE970(hit, e, 0, &v, 50.0f, 0x2800, 100);
    e->flags7A8 |= 0x80000000;
}
