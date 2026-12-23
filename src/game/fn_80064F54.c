#include "game.h"

/* An entry of the actor array: a GameEntity cut off at 0x1270, the array's stride. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0x9F4 - 0x95];
    f32 value9F4;
    u8 pad9F8[0x1270 - 0x9F8];
} Actor;

typedef struct {
    u8 pad0[4];
    Actor *actors;
    u8 pad8[0x38 - 8];
    u32 actorCount;
} ActorGame;

#define ACTORS ((ActorGame *)lbl_803381B0)

typedef void (*EntityHandler)(GameEntity *entity);
typedef void (*LinkHandler)(GameEntity *entity, GameEntity *link);

extern EntityHandler lbl_80218520[];
extern LinkHandler lbl_80218540[];
extern LinkHandler lbl_80218550[];
extern LinkHandler lbl_80218560[];
extern LinkHandler lbl_80218570[];
extern EntityHandler lbl_80218580[];
extern f32 lbl_8033810C;

void fn_8019D93C(GameEntity *);
void fn_800A3F44(GameEntity *, s32);
void fn_800FA450(GameEntity *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_8019D960(GameEntity *);
void fn_800FE8D8(GameEntity *, int, int, int, int);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
s32 fn_80129D10(s32, s32);
void fn_80005490(s32);
void fn_800658AC(GameEntity *);
void fn_800A3FB8(GameEntity *, s32);
int fn_8019D630(void);
int fn_80129E1C(GameEntity *, int, int);
void fn_800EA58C(GameEntity *, s32, f32 *, s32, f32);
f32 fn_800E90EC(const GameVec3 *, const GameVec3 *);
f32 sqrtf(f32);

/* Runs the entity's state handler and those of its four linked entities, then counts three timers down to 0. */
void fn_80064F54(GameEntity *entity)
{
    lbl_80218520[entity->state91](entity);
    lbl_80218540[entity->owner1068->state91](entity, entity->owner1068);
    lbl_80218550[entity->link106C->state91](entity, entity->link106C);
    lbl_80218560[entity->link1078->state91](entity, entity->link1078);
    lbl_80218570[entity->link1074->state91](entity, entity->link1074);
    entity->timer9D8 -= lbl_8033810C;
    if (entity->timer9D8 <= 0.0f) {
        entity->timer9D8 = 0.0f;
    }
    entity->value9DC -= lbl_8033810C;
    if (entity->value9DC <= 0.0f) {
        entity->value9DC = 0.0f;
    }
    entity->value9E0 -= lbl_8033810C;
    if (entity->value9E0 <= 0.0f) {
        entity->value9E0 = 0.0f;
    }
    fn_8019D93C(entity);
}

void fn_80065098(GameEntity *entity)
{
    GameEntity *player = &lbl_802C6280;

    entity->state830 = 0;
    fn_800A3F44(entity, 1);
    fn_800FA450(player, 1);
    fn_800FE8C0(entity, 1, 0);
    if (entity->flagsA14 & 0x08000000) {
        entity->flagsA14 &= ~0x08000000;
        fn_800FE8C0(entity, 1, 6);
        return;
    }
    fn_8019D960(entity);
}

/* State 0 sets up the four linked entities and creates five objects around the entity; state 1 runs the
 * linked entities' state handlers and creates an object every 10/value52478 steps of valueA4. */
void fn_80065124(GameEntity *entity)
{
    GameVec3 position;
    GameWorldObject *object;

    switch (entity->state91) {
    case 0:
        fn_800FE8D8(entity->owner1068, 1, 3, 0, 0);
        fn_800FE8D8(entity->link106C, 1, 3, 0, 0);
        fn_800FE8D8(entity->link1078, 1, 3, 0, 0);
        fn_800FE8D8(entity->link1074, 1, 3, 0, 0);

        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 100.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 15.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += 200.0f;
        position.y += 60.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += -200.0f;
        position.y += 60.0f;
        position.z += 0.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 60.0f;
        position.z += 200.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        position = entity->vector19C;
        position.x += 0.0f;
        position.y += 60.0f;
        position.z += -200.0f;
        object = fn_800C513C(0x126, 0, &position);
        if (object != NULL) {
            fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 10.0f, 0.0f, 0.0f);
        }

        fn_80129D10(0, 0x71);
        fn_800658AC(entity);
        fn_800A3FB8(entity, 5);
        entity->valueA4 = 0.0f;
        entity->state91++;
        break;
    case 1:
        lbl_80218540[entity->owner1068->state91](entity, entity->owner1068);
        lbl_80218550[entity->link106C->state91](entity, entity->link106C);
        lbl_80218560[entity->link1078->state91](entity, entity->link1078);
        lbl_80218570[entity->link1074->state91](entity, entity->link1074);
        entity->valueA4 += 1.0f;
        if ((u32)entity->valueA4 % (u32)(10.0f / lbl_803381B0->value52478) == 0) {
            position = entity->vector19C;
            position.x += 0.0f;
            position.y += 100.0f;
            position.z += 0.0f;
            object = fn_800C513C(0x128, 0, &position);
            if (object != NULL) {
                fn_800C52FC(object, 0, 0xF0, 4, 2, 0.93f, 2.0f, 0.1f, 0.0f);
                object->position.x += (f32)((s8)fn_8019D630() % 20);
                object->position.z += (f32)((s8)fn_8019D630() % 20);
                object->vector58.y += 6.0f;
                if (fn_8019D630() & 1) {
                    object->flagsD0 |= 4;
                }
            }
        }
        break;
    }
}

void fn_800657A0(void)
{
}

void fn_800657A4(GameEntity *entity)
{
    lbl_80218580[entity->state91](entity);
}

void fn_800657DC(void)
{
}

/* Moves the entity along z, the sign depending on its y rotation, and updates two linked entities. */
void fn_800657E0(GameEntity *entity)
{
    switch (entity->state92) {
    case 0:
        fn_80129E1C(entity, 0, 5);
        entity->state92++;
        /* fall through */
    case 1:
        if (entity->transform.rotation.y > 1.5707964f) {
            entity->transform.position.z -= 2.0f * lbl_8033810C;
        } else {
            entity->transform.position.z += 2.0f * lbl_8033810C;
        }
        fn_800EA58C(entity->owner1060, 0, &entity->owner1060->timerAC, 6, 2.0f);
        fn_800EA58C(entity->child1064, 0, &entity->child1064->timerAC, 6, 2.0f);
        break;
    }
}

/* Passes mode9B4 to fn_80005490 and sets it to -1, unless it is -1 already. */
void fn_800658AC(GameEntity *entity)
{
    if (entity->mode9B4 != -1) {
        fn_80005490(entity->mode9B4);
        entity->mode9B4 = -1;
    }
}

/* Counts value9F4 up while the actor is between 200 and 1000 from lbl_802C6280 in the x-z plane and down otherwise,
 * keeps it in 0..60 and sets three Game values in proportion to it. Does nothing when kind90 is above 5 or when the
 * first other actor with the same state94 and both low bits of flags8C set is nearer to lbl_802C6280. */
void fn_800658EC(Actor *actor)
{
    GameEntity *player = &lbl_802C6280;
    s32 inRange = 0; /* start value never read; the original clears it here too */
    f32 distance;
    s16 i;

    if (actor->kind90 > 5) {
        return;
    }
    distance = sqrtf(fn_800E90EC(&player->transform.position, &actor->transform.position));
    for (i = 0; i < ACTORS->actorCount; i++) {
        Actor *other = &ACTORS->actors[i];

        if ((other->flags8C & 3) == 3 && other != actor && other->state94 == actor->state94) {
            if (distance > sqrtf(fn_800E90EC(&player->transform.position, &other->transform.position))) {
                return;
            }
            break;
        }
    }
    inRange = distance > 200.0f && distance < 1000.0f;
    if (inRange) {
        actor->value9F4 += lbl_8033810C;
    } else {
        actor->value9F4 -= lbl_8033810C;
    }
    if (actor->value9F4 > 60.0f) {
        actor->value9F4 = 60.0f;
    }
    if (actor->value9F4 < 0.0f) {
        actor->value9F4 = 0.0f;
    }
    lbl_803381B0->flagsA78 |= 0x800000;
    lbl_803381B0->value1BC8 = actor->value9F4 * 300.0f / 60.0f;
    lbl_803381B0->value1BB4 = actor->value9F4 * 100.0f / 60.0f;
    lbl_803381B0->value1BA8 = actor->value9F4 * 100.0f / 60.0f;
}
