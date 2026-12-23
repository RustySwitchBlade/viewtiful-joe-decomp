#include "game.h"
#include "game_entity.h"

#define GAME lbl_803381B0
#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

/* The 0x2C-byte record fn_800F4758 and fn_8009F350 spawn from. */
typedef struct SpawnDef {
    s32 value0;
    s32 type4;
    s32 value8;
    s32 valueC;
    f32 angle10;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

/* The object fn_8007036C sets up and the ones it spawns; only the fields used here. */
typedef struct LinkedObject {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 state90;
    u8 pad91[0x250 - 0x91];
    u8 link250[0x2E8 - 0x250];
    f32 value2E8;
    u8 pad2EC[0x790 - 0x2EC];
    u32 flags790;
    u8 pad794[0x7AC - 0x794];
    GameVec3 vector7AC;
    u8 pad7B8[0x808 - 0x7B8];
    struct LinkedObject *owner808;
    u8 pad80C[0x831 - 0x80C];
    u8 value831;
    u8 pad832[0x1060 - 0x832];
    struct LinkedObject *links1060[7];
} LinkedObject;

/* The object of fn_80070698 and the functions after it: the one fn_8007036C sets up (LinkedObject), since
   fn_800701FC passes the same entity to every entry of lbl_802195B4. */
typedef struct TiltPart {
    GameTransform transform;
    u8 pad78[0x91 - 0x78];
    u8 state91;
    u8 state92;
    u8 pad93[2];
    u8 side;
    u8 pad96[0x9C - 0x96];
    s16 frames;
    s16 timer;
    u8 padA0[4];
    f32 valueA4;
    u8 padA8[0x250 - 0xA8];
    GameEntity *owner;
    u8 pad254[0x268 - 0x254];
    GameVec3 offset268; /* z is the speed of the owner */
    u8 pad274[0x304 - 0x274];
    s32 id304;
    u8 pad308[0x7AC - 0x308];
    f32 value7AC; /* 0x7AC-0x7B4: the offset fn_80070BA8 added last time */
    f32 value7B0;
    f32 value7B4;
} TiltPart;

extern void (*lbl_802195B4[])(GameEntity *);
void fn_800A28EC(GameEntity *entity, s32);
void fn_8019C7CC(GameEntity *entity);
void fn_8019C5C0(GameEntity *entity);
void fn_800DD4C4(GameEntity *entity);
LinkedObject *fn_8009F350(SpawnDef *def);
LinkedObject *fn_800F4758(SpawnDef *def);
void fn_800EA618(void *link, LinkedObject *entity, s32 mode);
void fn_800FE808(GameEntity *, f32, f32);
void fn_800FE8C0(TiltPart *, s32, s32);
void fn_800E9730(s32, GameVec3 *, s32, s32);
s32 fn_8019D630(void);
f32 fn_8019D704(void);
void fn_80070BA8(TiltPart *part);
void fn_80070C50(TiltPart *part);

void fn_800701FC(GameEntity *entity)
{
    f32 dt = GAME->value52484;
    GameEntity **parts;
    GameEntity *lift;
    s16 i;

    if (GAME->value52430 == 0) {
        AT(u8, entity, 0x15B) = 0;
    }
    if (AT(u8, entity, 0x15B) == 0) {
        if (entity->kind90 != 0) {
            AT(f32, entity, 0x7EC) -= dt * 1.8f;
            if (AT(f32, entity, 0x7EC) < -20.0f) {
                AT(f32, entity, 0x7EC) = -20.0f;
            }
            AT(GameEntity *, entity, 0x250)->transform.position.y += AT(f32, entity, 0x7EC) * dt;
            lift = AT(GameEntity *, entity, 0x250);
            if (lift->transform.position.y <= 0.0f) {
                AT(f32, lift, 0x260) = 0.0f;
                AT(f32, lift, 0x64) = 0.0f;
                AT(s32, entity, 0x7E8) = 0;
                AT(f32, entity, 0x7EC) = 0.0f;
                AT(f32, entity, 0x7F0) = 0.0f;
                AT(u8, entity, 0x7E7) = 0;
            }
        }
        lbl_802195B4[entity->kind90](entity);
        if (entity->flags7A8 & 1) {
            entity->transform.position.x = 0.0f;
        }
    } else if (AT(u8, entity, 0x15B) == 2) {
        fn_800A28EC(entity, 0);
    }
    if ((s32)entity->flags7A8 < 0) {
        fn_8019C7CC(AT(GameEntity *, entity, 0x1060));
        for (i = 0; i < 6; i++) {
            parts = (GameEntity **)((u8 *)entity + 0x1060);
            fn_8019C5C0(*(GameEntity **)((u8 *)parts + ((i + 1) << 2)));
        }
        fn_8019C5C0(entity);
    } else {
        fn_800DD4C4(entity);
    }
}

void fn_80070368(void)
{
}

/* Moves the object to the origin and spawns an owner at its old position and angle. If that succeeds, links the two,
   spawns four objects linked to the owner (links1060[1] to [4]) and two linked to the object (links1060[5] and [6]).
   Advances state90 either way. */
void fn_8007036C(LinkedObject *e)
{
    SpawnDef ownDefs[2] = {
        { -1, 7, 0x29, 1, 0.0f, 0xFF, { 91.0f, 235.0f, 20.0f }, 0x202, 0xFF },
        { -1, 7, 0x29, 0, GAME_PI, 0xFF, { -91.0f, 235.0f, 20.0f }, 0x202, 0xFF },
    };
    SpawnDef defs[4] = {
        { -1, 7, 0x28, 0, GAME_PI, 0xFF, { 100.0f, 32.0f, 135.0f }, 0x202, 0xFF },
        { -1, 7, 0x28, 0, GAME_PI, 0xFF, { 100.0f, 32.0f, -145.0f }, 0x202, 0xFF },
        { -1, 7, 0x28, 0, GAME_PI, 0xFF, { -100.0f, 32.0f, 135.0f }, 0x202, 0xFF },
        { -1, 7, 0x28, 0, GAME_PI, 0xFF, { -100.0f, 32.0f, -145.0f }, 0x202, 0xFF },
    };
    SpawnDef ownerDef = { -1, 0x40007, 0x2F, 0, e->transform.rotation.y, 0xFF, { 0.0f, 0.0f, 0.0f }, 0x202, 0xFF };
    LinkedObject *owner;
    LinkedObject *child;
    s16 i;

    e->flags8C &= ~0x700;
    e->value2E8 = 10000.0f;
    ownerDef.position = e->transform.position;
    e->transform.position.x = 0.0f;
    e->transform.position.y = 0.0f;
    e->transform.position.z = 0.0f;
    e->transform.rotation.y = 0.0f;
    e->flags8C &= ~0x40000;
    owner = fn_800F4758(&ownerDef);
    if (owner != NULL) {
        fn_800EA618(e->link250, owner, 0);
        e->links1060[0] = owner;
        owner->owner808 = e;
        for (i = 0; i < 4; i++) {
            defs[i].value28 = e->value831;
            child = fn_8009F350(&defs[i]);
            if (child != NULL) {
                fn_800EA618(child->link250, owner, 0);
                e->links1060[i + 1] = child;
            }
        }
        for (i = 0; i < 2; i++) {
            ownDefs[i].value28 = e->value831;
            child = fn_8009F350(&ownDefs[i]);
            if (child != NULL) {
                fn_800EA618(child->link250, e, 0);
                e->links1060[i + 5] = child;
            }
        }
        owner->flags8C |= 0x3000;
        e->vector7AC = e->transform.position;
        owner->flags790 |= 0x202;
    }
    e->state90++;
}

/* Runs the motion state91 selects: 1 moves the owner at a growing speed, 2 tilts the part while the owner
   slows down and then tilts it back, 3 tilts it the other way and back. */
void fn_80070698(TiltPart *part)
{
    f32 dt = GAME->value52484;
    GameVec3 delta = { 0.0f, 0.0f, 0.0f };

    switch (part->state91) {
    case 0:
        break;
    case 1:
        part->offset268.z += 0.3f;
        if (part->offset268.z > 60.0f) {
            part->offset268.z = 60.0f;
        }
        fn_800FE808(part->owner, part->offset268.z * dt, part->owner->transform.rotation.y);
        delta = part->offset268;
        delta.z = part->offset268.z;
        fn_800E9730(part->id304, &delta, 0, 0);
        if (part->side == 1) {
            part->owner->transform.rotation.y = GAME_PI;
        }
        break;
    case 2:
        switch (part->state92) {
        case 0:
            part->valueA4 = part->offset268.z;
            part->frames = part->valueA4 / 1.2f;
            part->valueA4 /= part->frames;
            part->state92++;
            break;
        case 1:
            part->transform.rotation.x += part->valueA4 * 0.125f * GAME_PI / 180.0f;
            part->offset268.z -= 1.2f;
            if (part->offset268.z < 0.0f) {
                part->offset268.z = 0.0f;
            }
            if (++part->timer > part->frames) {
                part->timer = 0;
                part->state92++;
            }
            fn_800FE808(part->owner, part->offset268.z * dt, part->owner->transform.rotation.y);
            delta = part->offset268;
            delta.z = part->offset268.z;
            fn_800E9730(part->id304, &delta, 1, 0);
            break;
        case 2:
            part->transform.rotation.x -= part->valueA4 * 0.25f * GAME_PI / 180.0f;
            if (part->transform.rotation.x < 0.0f) {
                part->transform.rotation.x = 0.0f;
            }
            if (++part->timer > part->frames) {
                part->timer = 0;
                part->state91 = 0;
                part->state92 = 0;
            }
            break;
        }
        break;
    case 3:
        switch (part->state92) {
        case 0:
            part->valueA4 = part->offset268.z; /* overwritten below, but the original's registers show it */
            part->frames = 60;
            part->valueA4 = part->frames;
            part->state92++;
            break;
        case 1:
            part->transform.rotation.x -= part->valueA4 * 0.25f * GAME_PI / 180.0f;
            if (++part->timer > part->frames) {
                part->timer = 0;
                part->state92++;
            }
            fn_800FE808(part->owner, 0.1f, part->owner->transform.rotation.y);
            break;
        case 2:
            part->transform.rotation.x += part->valueA4 * 0.25f * GAME_PI / 180.0f;
            if (part->transform.rotation.x > 0.0f) {
                part->transform.rotation.x = 0.0f;
            }
            if (++part->timer > part->frames) {
                part->timer = 0;
                part->state92++;
            }
            delta = part->offset268;
            delta.z = part->offset268.z;
            fn_800E9730(part->id304, &delta, 1, 0);
            break;
        case 3:
            delta = part->offset268;
            delta.z = part->offset268.z;
            fn_800E9730(part->id304, &delta, 1, 0);
            break;
        }
        break;
    }
    if (!(GAME->flagsA70 & 0x08000000)) {
        fn_80070C50(part);
    }
    if (!(GAME->flagsA70 & 0x08000000)) {
        fn_80070BA8(part);
    }
}

void fn_80070B54(TiltPart *part)
{
    fn_800FE8C0(part, 0, 0);
}

void fn_80070B7C(TiltPart *part)
{
    fn_800FE8C0(part, 0, 0);
}

void fn_80070BA4(void)
{
}

/* When fn_8019D630 returns an even number, replaces the offset on the position with a new one. */
void fn_80070BA8(TiltPart *part)
{
    if (!(fn_8019D630() & 1)) {
        part->transform.position.x -= part->value7AC;
        part->transform.position.y -= part->value7B0;
        part->transform.position.z -= part->value7B4;
        part->value7AC = fn_8019D704();
        part->value7B0 = fn_8019D704();
        part->value7B4 = fn_8019D704();
        part->transform.position.x += part->value7AC;
        part->transform.position.y += part->value7B0;
        part->transform.position.z += part->value7B4;
    }
}

/* Counts the entities with this part's id that are at their reference height. While there are any, lowers
   the part to 6 below value7B0; otherwise raises it back. */
void fn_80070C50(TiltPart *part)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *entity = GAME->entityListC78;
    f32 dt = GAME->value52484;
    s8 count = 0;

    while (entity != NULL) {
        if (entity->id30C == part->id304 && entity->transform.position.y == entity->referenceY) {
            count++;
        }
        entity = entity->next784;
    }
    if (player->id30C == part->id304 && player->transform.position.y == player->referenceY) {
        count++;
    }
    if (count > 0) {
        if (part->transform.position.y > part->value7B0 - 6.0f) {
            part->transform.position.y -= dt * 0.3f;
        }
    } else {
        if (part->transform.position.y < part->value7B0) {
            part->transform.position.y += dt * 0.3f;
        }
    }
}
