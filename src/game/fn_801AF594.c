/* Results screen layout: places the rank icons, frames and labels from per-rank tables. */
#include "game.h"

/* The sprite object fields this screen sets. */
typedef struct {
    u8 pad0[0xCA];
    u8 valueCA;
    u8 padCB[0xD0 - 0xCB];
    u32 flagsD0;
} Sprite;

Sprite *fn_800C5228(s32 id, s32 a, GameVec3 *pos, s32 b);
void fn_801B02C4(Sprite *);
void fn_801B02AC(Sprite *, f32, f32, f32);
s32 fn_80129D10(s32, s32);

/* Place the next sprite at an offset from the screen origin. */
#define AT(dx, dy)      \
    pos = base;         \
    pos.x += dx;        \
    pos.y += dy

void fn_801AF594(s32 rank) {
    GameVec3 base;
    GameVec3 pos;
    Sprite *o = NULL;

    memset(&base, 0, sizeof(GameVec3));
    memset(&pos, 0, sizeof(GameVec3));
    {
        s32 iconA[7] = {0x92, 0x93, 0x94, 0x95, 0x96, 0xEA, (s32)0x80000000};
        s32 iconB[7] = {0x9F, 0xA0, 0xA2, 0xA3, 0xEC, 0xED, (s32)0x80000000};
        s32 iconC[7] = {0xA4, 0xA5, 0xA7, 0xA8, 0xEE, 0xEF, 0xAD};
        f32 redA[8] = {64.0f, 64.0f, 255.0f, 255.0f, 64.0f, 255.0f, 64.0f, 255.0f};
        f32 greenA[8] = {255.0f, 128.0f, 64.0f, 255.0f, 255.0f, 255.0f, 255.0f, 255.0f};
        f32 blueA[8] = {64.0f, 255.0f, 64.0f, 64.0f, 255.0f, 255.0f, 255.0f, 255.0f};
        f32 redB[8] = {96.0f, 96.0f, 96.0f, 96.0f, 255.0f, 255.0f, 192.0f, 255.0f};
        f32 greenB[8] = {96.0f, 255.0f, 255.0f, 96.0f, 96.0f, 255.0f, 255.0f, 255.0f};
        f32 blueB[8] = {255.0f, 96.0f, 255.0f, 255.0f, 255.0f, 255.0f, 192.0f, 255.0f};

        if (rank != 1) {
            fn_80129D10(0, 0x8E);
        }
        if (iconA[rank] >= 0) {
            AT(64.0f, 15.0f);
            fn_801B02C4(fn_800C5228(iconA[rank], 0x21, &pos, 3));
            AT(64.0f, 15.0f);
            o = fn_800C5228(0xAF, 0x21, &pos, 3);
            fn_801B02C4(o);
            fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);
        }
        if (iconB[rank] >= 0) {
            AT(396.0f, 46.0f);
            o = fn_800C5228(iconB[rank], 0x21, &pos, 3);
            fn_801B02C4(o);
        }
        if (iconC[rank] >= 0) {
            AT(256.0f, 386.0f);
            o = fn_800C5228(iconC[rank], 0x21, &pos, 3);
            fn_801B02C4(o);
        }
        if (iconA[rank] >= 0) {
            AT(316.0f, 36.0f);
            o = fn_800C5228(0xB0, 0x21, &pos, 3);
            fn_801B02C4(o);
            fn_801B02AC(o, redB[rank], greenB[rank], blueB[rank]);
            AT(316.0f, 36.0f);
            o = fn_800C5228(0x98, 0x21, &pos, 3);
        }
        fn_801B02C4(o);
        AT(128.0f, 434.0f);
        o = fn_800C5228(0x9E, 0x21, &pos, 3);
        fn_801B02C4(o);
        if (o != NULL) {
            o->valueCA = rank + 1;
        }

        AT(48.0f, 356.0f);
        o = fn_800C5228(0xB1, 0x21, &pos, 3);
        fn_801B02C4(o);
        fn_801B02AC(o, redB[rank], greenB[rank], blueB[rank]);
        AT(280.0f, 356.0f);
        o = fn_800C5228(0xB1, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 4;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redB[rank], greenB[rank], blueB[rank]);
        AT(48.0f, 396.0f);
        o = fn_800C5228(0xB1, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 2;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redB[rank], greenB[rank], blueB[rank]);
        AT(280.0f, 396.0f);
        o = fn_800C5228(0xB1, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 6;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redB[rank], greenB[rank], blueB[rank]);

        AT(48.0f, 356.0f);
        fn_801B02C4(fn_800C5228(0x97, 0x21, &pos, 3));
        AT(280.0f, 356.0f);
        o = fn_800C5228(0x97, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 4;
        }
        fn_801B02C4(o);
        AT(48.0f, 396.0f);
        o = fn_800C5228(0x97, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 2;
        }
        fn_801B02C4(o);
        AT(280.0f, 396.0f);
        o = fn_800C5228(0x97, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 6;
        }
        fn_801B02C4(o);

        AT(128.0f, 15.0f);
        o = fn_800C5228(0x8F, 0x21, &pos, 3);
        fn_801B02C4(o);
        fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);
        AT(384.0f, 15.0f);
        o = fn_800C5228(0x8F, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 4;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);
        AT(128.0f, 335.0f);
        o = fn_800C5228(0x8F, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 2;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);
        AT(384.0f, 335.0f);
        o = fn_800C5228(0x8F, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 6;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);

        AT(11.0f, 175.0f);
        o = fn_800C5228(0x90, 0x21, &pos, 3);
        fn_801B02C4(o);
        fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);
        AT(501.0f, 175.0f);
        o = fn_800C5228(0x90, 0x21, &pos, 3);
        if (o != NULL) {
            o->flagsD0 |= 4;
        }
        fn_801B02C4(o);
        fn_801B02AC(o, redA[rank], greenA[rank], blueA[rank]);

        AT(128.0f, 399.0f);
        fn_801B02C4(fn_800C5228(0x91, 0x21, &pos, 3));
        pos.x += 256.0f;
        fn_801B02C4(fn_800C5228(0x91, 0x21, &pos, 3));
    }
}
