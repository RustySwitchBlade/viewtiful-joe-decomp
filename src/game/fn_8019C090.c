#include "game.h"

typedef struct Part {
    u8 pad0[0x78];
    GameVec3 vector78;
    u8 pad84[0x88 - 0x84];
    u8 value88;
    u8 pad89[0x8C - 0x89];
    u32 flags8C;
    GameVec3 vector90;
    f32 value9C;
    u8 padA0[0x14C - 0xA0];
} Part;

/* The words of Game this function uses. */
typedef struct {
    u8 pad0[0x24];
    Part *parts24;
    u8 pad28[0x5A - 0x28];
    s16 partCount5A;
} GameWords;
#define GAME ((GameWords *)lbl_803381B0)

void OSReport(const char *format, ...);
void *memset();

/* Takes the first free part of Game's pool and sets its defaults; NULL if none is free. */
Part *fn_8019C090(void) {
    s16 count = GAME->partCount5A;
    Part *part;
    s16 i;

    for (i = 0; i < count; i++) {
        part = &GAME->parts24[i];
        if (!(part->flags8C & 1)) {
            break;
        }
    }
    if (i >= count) {
        OSReport("NO PULL PARTS\n");
        return NULL;
    }
    memset(part, 0, sizeof(Part));
    part->flags8C = 1;
    part->value88 = 1;
    part->vector78.x = 1.0f;
    part->vector78.y = 1.0f;
    part->vector78.z = 1.0f;
    part->vector90.x = 0.0f;
    part->vector90.y = 0.0f;
    part->vector90.z = 0.0f;
    part->value9C = 1.0f;
    return part;
}
