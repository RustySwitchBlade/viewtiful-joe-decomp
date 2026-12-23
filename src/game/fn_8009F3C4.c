#include "game.h"
#include "game_entity.h"

/* The spawn record fn_8009F0F8 reads. */
typedef struct Spawn {
    s32 kind;
    s32 type;
    s32 id;
    s32 param;
    f32 rotationY;
    s32 area;
    GameVec3 position;
    s32 value24;
    u8 group;
    u8 value29;
} Spawn;

void *memset(); /* no prototype: the original call sets cr1 */
GameEntity *fn_8009F0F8(Spawn *spawn, s32 extraSize, void *list);
void fn_8009F5E4(GameEntity *entity);
void fn_800A016C(GameEntity *entity);
s32 fn_80117DDC(s16 id);

/* Creates an entity from a spawn record and starts it. The entity's bit105B gets the low
   byte of param's upper half, or 0xFF when that half is 0. */
GameEntity *fn_8009F3C4(s32 kind, s32 type, s32 id, u32 param, f32 rotationY, s32 area, f32 x, f32 y, s32 value24,
                        f32 z, u8 group, u8 value29) {
    Spawn spawn;
    GameEntity *entity;
    s16 shortId = id;

    memset(&spawn, 0, sizeof(spawn));
    spawn.kind = kind;
    spawn.type = type;
    spawn.param = param & 0xFFFF;
    spawn.rotationY = rotationY;
    spawn.area = area;
    spawn.id = id;
    spawn.position.x = x;
    spawn.position.y = y;
    spawn.position.z = z;
    spawn.value24 = value24;
    spawn.group = group;
    spawn.value29 = value29;
    /* Matching aid: an empty barrier on the record. It emits nothing; without it the sign extension
       of id comes out before the store of kind. */
    __asm__("" : "=m"(spawn) : "m"(spawn));
    entity = fn_8009F0F8(&spawn, fn_80117DDC(shortId), (u8 *)lbl_803381B0 + 0xCB0);
    if (entity != NULL) {
        entity->bit105B = (param & 0xFFFF0000) ? param >> 16 : 0xFF;
        fn_8009F5E4(entity);
        if (entity->flags790 & 0x02012000) {
            fn_800A016C(entity);
        }
    }
    return entity;
}

/* The same as fn_8009F3C4, without starting the entity. */
GameEntity *fn_8009F4E8(s32 kind, s32 type, s32 id, u32 param, f32 rotationY, s32 area, f32 x, f32 y, s32 value24,
                        f32 z, u8 group, u8 value29) {
    Spawn spawn;
    GameEntity *entity;
    s16 shortId = id;

    memset(&spawn, 0, sizeof(spawn));
    spawn.kind = kind;
    spawn.type = type;
    spawn.param = param & 0xFFFF;
    spawn.rotationY = rotationY;
    spawn.area = area;
    spawn.id = id;
    spawn.position.x = x;
    spawn.position.y = y;
    spawn.position.z = z;
    spawn.value24 = value24;
    spawn.group = group;
    spawn.value29 = value29;
    entity = fn_8009F0F8(&spawn, fn_80117DDC(shortId), (u8 *)lbl_803381B0 + 0xCB0);
    if (entity != NULL) {
        entity->bit105B = (param & 0xFFFF0000) ? param >> 16 : 0xFF;
    }
    return entity;
}
