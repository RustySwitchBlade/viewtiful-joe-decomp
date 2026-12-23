#include "game.h"
#include "game_entity.h"

/* The 0x2C-byte record fn_800F4758 spawns from. */
typedef struct SpawnDef {
    s32 value0;
    s32 type4;
    s32 value8;
    s32 valueC;
    f32 value10;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

/* Two bytes of Game; game.h names only the first. */
typedef struct {
    u32 pad0[0xC8C / 4];
    u8 modeC8C;
    u8 modeC8D;
} GameModes;
#define GAME_MODES ((GameModes *)lbl_803381B0)

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
GameEntity *fn_800F4758(SpawnDef *);
GameEntity *fn_8011C894(s32);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Creates object 0x126 at the point fn_800067D0 computes from the entity, then, for state94 0x33, 0x34 and 0x56,
   spawns an entity from one of three records and puts it at vector19C. */
void fn_80074E68(GameEntity *entity) {
    GameVec3 position;
    SpawnDef defs[3] = {
        {-1, 0x40000007, 0xE7, 0, 0.0f, 0xFF, {0.0f, 0.0f, 0.0f}, 2, 0xFF},
        {-1, 0x40000007, 0x2A, 0, 0.0f, 0xFF, {0.0f, 0.0f, 0.0f}, 2, 0xFF},
        {-1, 0x40000007, 0x77, 0, 0.0f, 0xFF, {0.0f, 0.0f, 0.0f}, 2, 0xFF},
    };
    GameWorldObject *object;
    GameEntity *spawned;
    GameEntity *other;

    fn_800067D0(entity->group794, entity->flags8C & 0x80000, &entity->transform.position,
                &entity->transform.rotation, NULL, &position, NULL, 0);
    object = fn_800C513C(0x126, 1, &position);
    if (object != NULL) {
        object->value9C = 0.4f;
        object->position90.z = 2.0f;
    }
    switch (entity->state94) {
    case 0x33:
        spawned = fn_800F4758(&defs[0]);
        if (spawned != NULL) {
            if (GAME_MODES->modeC8C == 1 && GAME_MODES->modeC8D == 1) {
                other = fn_8011C894(0x2DE);
                if (other != NULL) {
                    other->flags8C &= ~4;
                }
                other = fn_8011C894(0x2C4);
                if (other != NULL) {
                    other->flags8C |= 4;
                }
            }
            spawned->transform.position.x = entity->vector19C.x;
            spawned->transform.position.y = entity->vector19C.y;
            spawned->transform.position.z = entity->vector19C.z;
        }
        break;
    case 0x34:
        spawned = fn_800F4758(&defs[1]);
        if (spawned != NULL) {
            spawned->transform.position.x = entity->vector19C.x;
            spawned->transform.position.y = entity->vector19C.y;
            spawned->transform.position.z = entity->vector19C.z;
        }
        break;
    case 0x56:
        spawned = fn_800F4758(&defs[2]);
        if (spawned != NULL) {
            spawned->transform.position.x = entity->vector19C.x;
            spawned->transform.position.y = entity->vector19C.y;
            spawned->transform.position.z = entity->vector19C.z;
        }
        break;
    }
    entity->flags7A8 |= 0x80000000;
    fn_800FE8C0(entity, 0, 0);
}

/* No function loads this constant; it lies between the pools of fn_80074E68 and fn_80075034. */
const f32 lbl_801FC860 __attribute__((section(".rodata"))) = 0.0f;
