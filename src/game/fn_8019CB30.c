#include "game.h"

typedef struct TrailObject {
    u8 pad0[0x10];
    u32 flags10;
    u8 pad14[0x64 - 0x14];
    s32 value64;
    s32 value68;
    s32 value6C;
    s32 value70;
} TrailObject;

typedef struct TrailGame {
    u8 pad0[0x14];
    TrailObject *trailObjects;
    u8 pad18[0x4A - 0x18];
    s16 trailObjectCount;
} TrailGame;

#define GAME ((TrailGame *)lbl_803381B0)

void *memset();

/* Clears the first unused entry of trailObjects, sets its default values and returns it. NULL if all are used. */
TrailObject *fn_8019CB30(void)
{
    s16 count = GAME->trailObjectCount;
    s16 i = 0;
    TrailObject *object;

    if (count <= 0) return NULL;
    object = GAME->trailObjects;
    while (object->flags10 & 1) {
        i++;
        if (i >= count) return NULL;
        object = &GAME->trailObjects[i];
    }
    if (i >= count) return NULL;
    memset(object, 0, sizeof(TrailObject));
    object->flags10 = 7;
    object->value64 = 1;
    object->value68 = 4;
    object->value6C = 5;
    object->value70 = 0;
    return object;
}
