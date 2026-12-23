#include "game.h"
#include "game_entity.h"

typedef struct HitTable {
    s32 id;
    GameVec3 offset;
    u32 pad10[3];
    GameVec3 scale;
    u32 value28;
    u8 bytes2C[4];
    u8 bytes30[4];
    u32 value34;
} HitTable;

/* Partial layout of what fn_8019D610 returns. */
typedef struct Joint {
    u8 pad0[0x64];
    f32 value64;
    u8 pad68[0xA0 - 0x68];
    GameVec3 vectorA0;
} Joint;

int fn_80129E1C(GameEntity *entity, int sound, int b);
void *fn_80129D10(s32, s32);
u32 fn_8019D630(void);
f32 fn_8019D704(void);
f32 fn_8019D6A4(void);
Joint *fn_8019D610(u32, s32);
f32 sinf(f32);
void fn_800FE8C0(GameEntity *, s32, s32);
extern void (*lbl_8021A234[])(GameEntity *);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
GameWorldObject *fn_800A1FE0(GameEntity *, GameVec3 *);
GameWorldObject *fn_800A2080(GameEntity *, GameVec3 *);
s32 fn_800A1DF8(GameEntity *, GameWorldObject *, s32);
void fn_800DD9A0(GameEntity *, const void *);
struct HitRecord *fn_800FE970(GameEntity *, GameEntity *, s32, GameVec3 *, f32, u32, s8);

/* Advances the angle value7AC by 0.04, keeps it within -pi..pi and adds a tenth of its sine to value64 of
   joint 0. */
void fn_800774F8(GameEntity *e)
{
    Joint *joint;

    e->value796 = 0;
    e->state830 = 0;
    e->flags7A8 &= ~0x10;
    joint = fn_8019D610(e->value84, 0);
    e->value7AC += 0.04f;
    while (e->value7AC >= GAME_PI) {
        e->value7AC -= GAME_TAU;
    }
    while (e->value7AC <= -GAME_PI) {
        e->value7AC += GAME_TAU;
    }
    joint->value64 += sinf(e->value7AC) * 0.1f;
}

void fn_800775E4(GameEntity *e)
{
    e->flags8C |= 0x1000;
    lbl_8021A234[e->state91](e);
}

void fn_8007762C(GameEntity *e)
{
    fn_800FE8C0(e, 1, 0);
}

/* State 0 of state92 creates objects 0x22F-0x233 at joint 0 of the entity, gives each its own vector58 and
   position, and calls fn_800A1FE0 (state91 set) or fn_800A2080. State 1 sets bit 31 of flags7A8 when
   fn_800A1DF8 returns nonzero (state91 set) or valueA4 has counted up to 9; while it counts, the hit table
   is applied as long as value796 is 0. */
void fn_80077654(GameEntity *e)
{
    GameVec3 vector;
    HitTable table = {
        -1, { 0.0f, 0.0f, 0.0f }, { 0, 0, 0 }, { 30.0f, 0.0f, 0.0f }, 1, { 0, 0, 0, 2 }, { 0xA, 0, 0, 0 }, 0
    };
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;
    GameWorldObject *o;
    u32 i;

    switch (e->state92) {
    case 0:
        e->flags7A8 |= 0x10;
        e->flags8C &= ~0x9004;
        fn_80129E1C(e, 0, 0);
        for (i = 0; i < 5; i++) {
            o = NULL;
            vector.x = 0.0f;
            switch (i) {
            case 0: /* i is 0, so the original keeps only the call; the mask is assumed */
                vector.y = (f32)(i * (fn_8019D630() & 3)) + 10.0f;
                vector.z = fn_8019D704() * 10.0f;
                o = fn_800C513C(0x22F, 2, &fn_8019D610(e->value84, 0)->vectorA0);
                if (o) {
                    o->position90.z = 2.0f;
                }
                break;
            case 1:
                vector.y = (f32)(i * (fn_8019D630() & 3)) + 17.0f;
                vector.z = fn_8019D704() * 7.0f;
                o = fn_800C513C(0x230, 2, &fn_8019D610(e->value84, 0)->vectorA0);
                if (o) {
                    o->position90.z = 2.0f;
                    o->position.y -= 20.0f;
                    o->position.z -= 40.0f;
                }
                break;
            case 2:
                vector.y = (f32)(i * (fn_8019D630() & 7)) + 8.0f;
                vector.z = -4.0f - (f32)(i * (fn_8019D630() & 3));
                o = fn_800C513C(0x231, 2, &fn_8019D610(e->value84, 0)->vectorA0);
                if (o) {
                    o->position90.z = 2.0f;
                    o->position.y -= 40.0f;
                    o->position.z += 40.0f;
                }
                break;
            case 3:
                vector.y = (f32)(i * (fn_8019D630() & 7)) + -8.0f;
                vector.z = (f32)(i * (fn_8019D630() & 3)) + 4.0f;
                o = fn_800C513C(0x232, 2, &fn_8019D610(e->value84, 0)->vectorA0);
                if (o) {
                    o->position90.z = 2.0f;
                    o->position.y -= 40.0f;
                    o->position.z -= 40.0f;
                }
                break;
            case 4:
                vector.y = (f32)(i * (fn_8019D630() & 3)) + 15.0f;
                vector.z = fn_8019D704() * (f32)i;
                o = fn_800C513C(0x233, 2, &fn_8019D610(e->value84, 0)->vectorA0);
                if (o) {
                    o->position90.z = 2.0f;
                    o->position.y -= 60.0f;
                    o->position.z += 40.0f;
                }
                break;
            }
            if (o) {
                o->valueC4 = 0.97f;
                o->value70 = -1.3f;
                o->position90.z = 0.7f;
                o->vector58.y = fn_8019D6A4() * 2.0f;
                o->vector58.y = vector.y;
                o->vector58.z = vector.z * 1.2f;
                o->value88 = (f32)(i + 2) * 360.0f / 4096.0f;
            }
        }
        if (e->state91 != 0) {
            o = fn_800A1FE0(e, NULL);
        } else {
            o = fn_800A2080(e, NULL);
            fn_80129D10(0, 0x70);
        }
        if (o == NULL) {
            e->flags7A8 |= 0x80000000;
        }
        e->objectFE0 = o;
        e->value78 = 1.0f;
        e->value7C = 1.0f;
        e->scale80 = 1.0f;
        e->valueA4 = 0.0f;
        e->value796 = 0;
        e->state92++;
        break;
    case 1:
        if (e->state91 != 0) {
            if (fn_800A1DF8(e, e->objectFE0, 1) != 0) {
                e->objectFE0 = NULL;
                e->flags7A8 |= 0x80000000;
            }
        } else {
            e->valueA4 += step;
            if (e->valueA4 < 9.0f) {
                if (e->value796 == 0) {
                    table.scale.x = 50.0f;
                    fn_800DD9A0(e, &table);
                    fn_800FE970(player, e, 0, NULL, table.scale.x, 0x22800, 10);
                }
            } else {
                e->flags7A8 |= 0x80000000;
            }
        }
        break;
    }
}
