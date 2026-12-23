#include "game.h"
#include "game_entity.h"

typedef struct JointAnim {
    s32 *track;                 /* 0x00 */
    s32 *track4;                /* 0x04 */
    u16 frame;                  /* 0x08 */
    u16 limitA;                 /* 0x0A */
    u16 flags;                  /* 0x0C */
    u8 weightE;                 /* 0x0E */
    u8 weightF;                 /* 0x0F */
    f32 value10;                /* 0x10 */
    f32 value14;                /* 0x14: value10 before the last step */
    s32 *mirrorParts;           /* 0x18 */
    u16 *frameEntry;            /* 0x1C: entry of frameTable the frame was read from */
    u16 *frameTable;            /* 0x20 */
    s16 value24;                /* 0x24: 1, or -1 with flag 0x40 */
    u8 pad26[2];
    f32 time28;                 /* 0x28 */
    f32 time2C;                 /* 0x2C: time28 before the last step */
    f32 length30;               /* 0x30 */
    f32 value34;                /* 0x34 */
    f32 value38;                /* 0x38 */
    u16 index3C;                /* 0x3C */
    u16 count3E;                /* 0x3E */
} JointAnim;

typedef struct TrackHeader {
    u8 pad0[0xC];
    u16 limitC;                 /* 0x0C */
} TrackHeader;

/* The table is one word, then these. The offsets count words from the start of the table. */
typedef struct AnimEntry {
    u16 length;                 /* 0x00 */
    u16 frameOffset;            /* 0x02 */
    s32 trackOffset;            /* 0x04 */
} AnimEntry;

void fn_800E4358(GameEntity *);
s32 fn_800E36CC(GameEntity *);

/* Starts animation `index` of the entity's table at frame `start`, counted from the end with flag
   0x40. With flag 0x80000000 it also takes the first step and returns its result. */
s32 fn_800E348C(GameEntity *e, s32 index, u32 start, s32 flags, u32 blend)
{
    JointAnim *anim = (JointAnim *)((u8 *)e + 0xCC);
    s32 *table;
    AnimEntry *entry;
    TrackHeader *track;

    if ((anim->flags & 8) && !(flags & 0x18)) {
        fn_800E4358(e);
    }
    table = (s32 *)e->value168;
    entry = (AnimEntry *)(table + 1);
    entry += index;
    track = (TrackHeader *)(table + entry->trackOffset);
    anim->frameTable = (u16 *)(table + entry->frameOffset);
    anim->index3C = index;
    anim->length30 = (u32)entry->length;
    if (flags & 0x40) {
        anim->time28 = anim->length30 - 1.0f - start;
    } else {
        anim->time28 = start;
    }
    if (flags & 0x40) {
        anim->time2C = anim->length30 - 1.0f - start;
    } else {
        anim->time2C = start;
    }
    anim->frameEntry = &anim->frameTable[(u32)anim->time28];
    anim->track = (s32 *)track;
    anim->frame = *anim->frameEntry;
    anim->limitA = track->limitC;
    anim->value24 = (flags & 0x40) ? -1 : 1;
    anim->weightF = anim->weightE;
    anim->flags = flags;
    anim->value14 = anim->value10 = blend;
    anim->track4 = 0;
    anim->weightE = 0;
    anim->count3E = 0;
    e->flags174 |= 0x20000;
    if (flags < 0) {
        return fn_800E36CC(e);
    }
    return 0;
}
