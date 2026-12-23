#include "game.h"
#include "game_entity.h"

typedef f32 Mtx[3][4];

typedef struct Joint {
    u8 pad0[0x90];
    f32 rotation[4];
} Joint;

double fabs(double x);
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void C_QUATMtx(f32 *quat, Mtx m);
void fn_800A3F44(GameEntity *entity, s32 a);
void fn_800A3FB8(GameEntity *entity, s32 a);
GameWorldObject *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_800DDA94(GameEntity *entity, void *table, s32 count);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
void fn_800FA450(GameEntity *entity, s32 a);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
int fn_80129E1C(GameEntity *entity, int sound, int b);
void fn_80192408(GameEntity *entity, s32 a, GameVec3 *position, s32 *types, s32 count, f32 scale);
Joint *fn_8019D610(u32 id, s32 index);
void fn_8019D93C(GameEntity *entity);
void fn_8019D960(GameEntity *entity);
extern f32 lbl_80338138;
extern u8 lbl_8021B970[];
extern void (*lbl_8021B9C4[])(GameEntity *);

/* Counts timer9D8 down for a while, then up to 10, while offset268.z rises to 0. */
void fn_80087F1C(GameEntity *entity) {
    switch (entity->state92) {
    case 0:
        entity->state92++;
        entity->timerB0 = 0.0f;
        break;
    case 1:
        entity->timer9D8 -= lbl_80338138;
        if (entity->timer9D8 < 0.0f) {
            entity->timer9D8 = 0.0f;
        }
        entity->timerB0 += lbl_80338138;
        if (entity->timerB0 >= 60.0f) {
            entity->timerB0 = 0.0f;
            entity->state92++;
        }
        break;
    case 2:
        entity->timer9D8 += lbl_80338138;
        if (entity->timer9D8 > 10.0f) {
            entity->timer9D8 = 10.0f;
        }
        entity->timerB0 += lbl_80338138;
        if (entity->timerB0 >= 60.0f) {
            fn_8019D960(entity);
        }
        break;
    }
    entity->offset268.z += lbl_80338138;
    if (entity->offset268.z >= 0.0f) {
        entity->offset268.z = 0.0f;
    }
}

/* Moves the entity along -x, and in z by the player's distance from value264 beyond 6.5.
   From x = -50 on it lowers objectFE0's valueB4; at x = -500 it sets the top bit of flags7A8. */
void fn_8008805C(GameEntity *entity) {
    GameEntity *player = &lbl_802C6280;
    GameWorldObject *object = entity->objectFE0;
    f32 step;

    switch (entity->state92) {
    case 0:
        entity->state92++;
        break;
    case 1:
        entity->transform.position.x -= lbl_80338138 * 6.0f;
        step = fabs(player->transform.position.z - player->value264) - 6.5;
        if (step <= 0.0f) {
            step = 0.0f;
        }
        if (player->transform.position.z > player->value264) {
            entity->transform.position.z -= step;
        } else {
            entity->transform.position.z += step;
        }
        if (object != NULL && entity->transform.position.x <= -50.0f) {
            object->flagsD0 &= ~0x1000;
            if (object->valueB4 > 16.0f) {
                object->valueB4 -= 15.0f;
                if (object->valueB4 <= 16.0f) {
                    object->flagsD0 |= 0x1000;
                    object->valueB4 = 1.0f;
                }
            }
        }
        if (entity->transform.position.x <= -500.0f) {
            entity->flags7A8 |= 0x80000000;
            return;
        }
        break;
    }
    entity->timer9D8 = 10.0f;
    fn_800DDA94(entity, lbl_8021B970, 1);
    fn_8019D93C(entity);
}

/* Runs the lbl_8021B9C4 handler for state91. */
void fn_800881EC(GameEntity *entity) {
    lbl_8021B9C4[entity->state91](entity);
}

/* Clears state830 and calls fn_800FE8C0 with 2 if state95 is 2, else with 1. */
void fn_80088224(GameEntity *entity) {
    GameEntity *player = &lbl_802C6280;

    entity->state830 = 0;
    fn_800A3F44(entity, 4);
    fn_800FA450(player, 1);
    fn_80129E1C(entity, 1, 0);
    if (entity->state95 == 2) {
        fn_800FE8C0(entity, 1, 2);
        return;
    }
    fn_800FE8C0(entity, 1, 1);
}

/* Clears state830; in state 0 raises the entity by 100, spawns the eight listed objects there
   and one of type 0x126 at vector19C raised by 100. */
void fn_800882B0(GameEntity *entity) {
    GameVec3 position;
    s32 types[8] = {0x3E4, 0x3E5, 0x3E6, 0x3E7, 0x3E4, 0x3E5, 0x3E6, 0x3E7};
    GameWorldObject *object;

    entity->state830 = 0;
    if (entity->state91 == 0) {
        entity->transform.position.y += 100.0f;
        position.x = entity->transform.position.x;
        position.y = entity->transform.position.y;
        position.z = entity->transform.position.z;
        fn_80192408(entity, 0, &position, types, 8, entity->value78);

        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, entity->value78 * 5.0f, 0.0f, 0.0f);
        }
        fn_80129E1C(entity, 2, 0);
        fn_800A3FB8(entity, 5);
    }
}

void fn_80088454(void) {
}

void fn_80088458(void) {
}

/* Applies the entity's offset from value25C to the entities whose id30C matches the word
   at 0x304, then spins links 1 to 3 of the value84 chain. */
void fn_8008845C(GameEntity *entity) {
    Mtx joined;
    Mtx spin;
    Mtx turn;
    GameVec3 delta;
    Joint *joint;

    delta.x = entity->transform.position.x - entity->value25C;
    delta.y = entity->transform.position.y - entity->value260;
    delta.z = entity->transform.position.z - entity->value264;
    fn_800E9730(*(s32 *)((u8 *)entity + 0x304), &delta, 1, 0);

    entity->timer9D4 += entity->timer9D8 * lbl_80338138;
    if (entity->timer9D4 >= 360.0f) {
        entity->timer9D4 -= 360.0f;
    }

    PSMTXRotRad(spin, 'y', entity->timer9D4 * 3.1415927f / 180.0f);
    joint = fn_8019D610(entity->value84, 1);
    if (joint != NULL) {
        C_QUATMtx(joint->rotation, spin);
    }

    PSMTXRotRad(turn, 'z', -4.1887903f);
    PSMTXConcat(spin, turn, joined);
    PSMTXRotRad(turn, 'z', 4.1887903f);
    PSMTXConcat(turn, joined, joined);
    joint = fn_8019D610(entity->value84, 2);
    if (joint != NULL) {
        C_QUATMtx(joint->rotation, joined);
    }

    PSMTXRotRad(turn, 'z', 4.1887903f);
    PSMTXConcat(spin, turn, joined);
    PSMTXRotRad(turn, 'z', -4.1887903f);
    PSMTXConcat(turn, joined, joined);
    joint = fn_8019D610(entity->value84, 3);
    if (joint != NULL) {
        C_QUATMtx(joint->rotation, joined);
    }
}
