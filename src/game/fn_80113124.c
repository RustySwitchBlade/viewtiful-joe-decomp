/* The results board (fn_80113124): the frame sprites, the RESULT title, the stage sprite, the
   KIDS/ADULTS and rating lines and the medal grid, then the wait for the button. Its pool
   is 0x80204218..0x8020427C; the word after it is the padding before the next pool's double. */
#include "game.h"

/* A text label: the pieces fn_8011B688 creates, NULL-terminated. */
typedef struct {
    void *parts[15];
} Label;

/* The results controller's own fields. */
typedef struct {
    u8 pad0[0x158];
    Label label158;
} Ctl;

/* A sprite (fn_800C5228 / fn_800D6CE4). */
typedef struct {
    u8 pad0[0x80];
    GameVec3 position80;
    u8 pad8C[4];
    f32 value90;
    u8 pad94[0xB4 - 0x94];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x10C - 0xD4];
    u32 value10C;
    u8 pad110[0x22C - 0x110];
    u32 flags22C;
} Sprite;

/* The player's fields this file touches: five result-screen sprites. */
typedef struct {
    u8 pad0[0x101C];
    Sprite *sprites101C[5];
} Player;
#define PLAYER ((Player *)&lbl_802C6280)

/* The medal grid at Game+0x730: a cell byte per stage and row, and a "done" byte for each. */
typedef struct {
    u8 cells[0x28];
    u8 done[0x28];
} Grid;

/* The results sequence at Game+0x780. */
typedef struct {
    u8 pad0[4];
    u8 state4;
    u8 pad5[0x14 - 0x5];
    s16 value14;
    s16 value16;
} Results;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xD4];
    u32 flagsD4;
    u8 padD8[0xF1 - 0xD8];
    s8 difficultyF1;
    u8 padF2[0x15D - 0xF2];
    s8 value15D;
    u8 pad15E[2];
    s8 value160;
    u8 pad161[0x730 - 0x161];
    Grid grid730;
    Results results780;
    u8 pad798[0xA8C - 0x798];
    u32 flagsA8C;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define GAME lbl_803381B0
#define GW GAME_WORDS

/* The screen layout of one rating line: text and sprite x positions. */
typedef struct {
    s32 textX;
    s32 vratedX;
    s32 xratedX;
    s32 stageX;
    s32 spriteX;
} RatingLayout;

/* One layout per language, three rating lines each. */
typedef struct {
    RatingLayout rating[3];
} Layout;

extern Layout lbl_80228000[];
extern s32 lbl_80227FDC[];
extern s32 lbl_80227FF4[];
extern s32 lbl_8022812C[];
extern f32 lbl_80228150[][3];
extern s8 lbl_803381B8;
extern u32 lbl_8026E958[];

void fn_8011B688(const char *text, s32 x, s32 y, s32 kind, f32 scale, Label *label);
void fn_8011B394(Label *label, s32 a, f32 value);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
Sprite *fn_800D6CE4(s32 x, s32 y, s32 a, f32 scale, s32 b);
void fn_8012A0E4(s32 index, s32 id);
void fn_80113FE0(void);
void fn_80113D50(Ctl *);
s32 fn_8012A2E8(s32 index, s32 a, s32 b);


/* One cell of the medal grid: a sprite for the medal (or the "missing" sprite 0x16E when the
   cell is done), with a different frame when the cell's high bit is set. */
/* The layout table: fifteen words per language, five per rating line. */
#define LAYOUT(f) lbl_80228000[lbl_803381B8].rating[rating].f

#define CELL(ROW)                                                                             \
    if (g->cells[i - 1 + (ROW) * 10] != 5) {                                                                             \
        if (g->cells[i - 1 + (ROW) * 10] & 0x80) {                                                                       \
            if (g->done[i - 1 + (ROW) * 10] != 0) {                                           \
                c = fn_800D6CE4((s16)(LAYOUT(spriteX) + (j << 7)), (s16)(i * 40 + 89), 4, 0.9f, 0x16E); \
            } else {                                                                          \
                c = fn_800D6CE4((s16)(LAYOUT(spriteX) + (j << 7)), (s16)(i * 40 + 89), 4, 0.9f, lbl_80227FDC[g->cells[i - 1 + (ROW) * 10] & 0x7F]); \
            }                                                                                 \
            g->cells[i - 1 + (ROW) * 10] &= 0x7F;                                             \
        } else {                                                                              \
            if (g->done[i - 1 + (ROW) * 10] != 0) {                                           \
                c = fn_800D6CE4((s16)(LAYOUT(spriteX) + (j << 7)), (s16)(i * 40 + 89), 0, 0.9f, 0x16E); \
            } else {                                                                          \
                c = fn_800D6CE4((s16)(LAYOUT(spriteX) + (j << 7)), (s16)(i * 40 + 89), 0, 0.9f, lbl_80227FDC[g->cells[i - 1 + (ROW) * 10]]); \
            }                                                                                 \
        }                                                                                     \
        c->flags22C &= ~0x00040000;                                                           \
    }

/* The results board: builds the frame sprites, the "RESULT" title, the stage sprite, the
   KIDS/ADULTS line and the rating lines, then the medal grid, and waits for the button. */
s32 fn_80113124(Ctl *e) {
    Results *res = &GW->results780;
    Grid *g = &GW->grid730;
    char st[4] = "ST?";
    char result[10] = "RESULT";
    char kids[10] = "KIDS";
    char adults[10] = "ADULTS";
    char vrated[10] = "@-RATED";
    char xrated[10] = "#@-RATED";
    GameVec3 pos;
    f32 scale = 0.3f;
    s32 flag = 0;
    s32 rating;
    s32 n;
    Sprite *s;
    Sprite *t;
    Sprite *c;
    u8 i;
    u8 j;

    switch (res->state4) {
    case 0:
        GAME->flagsA8C &= ~0x04000000;
        res->value14 = 0;
        res->value16 = 0;
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        PLAYER->sprites101C[0] = fn_800C5228(0x340, 0, &pos, 0x14);
        PLAYER->sprites101C[0]->value90 = 64.0f;
        PLAYER->sprites101C[0]->flagsD0 |= 0x00100000;
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        PLAYER->sprites101C[1] = fn_800C5228(0x341, 0, &pos, 0x13);
        PLAYER->sprites101C[1]->value10C = 0x01040100;
        PLAYER->sprites101C[1]->valueB4 = 64.0f;
        PLAYER->sprites101C[1]->position80 = pos;
        PLAYER->sprites101C[1]->flagsD0 |= 0x00100000;
        pos.y -= 448.0f;
        PLAYER->sprites101C[2] = fn_800C5228(0x341, 0, &pos, 0x13);
        PLAYER->sprites101C[2]->value10C = 0x01040100;
        PLAYER->sprites101C[2]->valueB4 = 64.0f;
        PLAYER->sprites101C[2]->position80 = pos;
        PLAYER->sprites101C[2]->flagsD0 |= 0x00100000;
        pos.x += 512.0f;
        PLAYER->sprites101C[3] = fn_800C5228(0x341, 0, &pos, 0x13);
        PLAYER->sprites101C[3]->value10C = 0x01040100;
        PLAYER->sprites101C[3]->valueB4 = 64.0f;
        PLAYER->sprites101C[3]->position80 = pos;
        PLAYER->sprites101C[3]->flagsD0 |= 0x00100000;
        pos.y += 448.0f;
        PLAYER->sprites101C[4] = fn_800C5228(0x341, 0, &pos, 0x13);
        PLAYER->sprites101C[4]->value10C = 0x01040100;
        PLAYER->sprites101C[4]->valueB4 = 64.0f;
        PLAYER->sprites101C[4]->position80 = pos;
        PLAYER->sprites101C[4]->flagsD0 |= 0x00100000;
        fn_8012A0E4(0, 13);
        res->state4++;
    case 1:
        fn_8011B688(result, 0x38, 0x40, 2, 0.5f, &e->label158);
        t = fn_800D6CE4((s16)(s32)(lbl_80228150[GW->value15D][0] + 276.0f), (s16)(s32)(lbl_80228150[GW->value15D][1] + 40.0f), 0, 1.0f, lbl_8022812C[GW->value15D]);
        t->flags22C &= ~0x00040000;
        fn_80113FE0();
        if (GW->difficultyF1 == 0) {
            rating = 0;
            fn_8011B688(kids, LAYOUT(textX), 0x72, 2, 0.3f, NULL);
        } else {
            if (GW->flagsD4 & 2) {
                rating = 2;
            } else if (GW->flagsD4 & 1) {
                rating = 1;
            } else {
                rating = 0;
            }
            s = NULL;
            switch (rating) {
            case 0:
                if (flag != 0) {
                    fn_8011B688(adults, LAYOUT(textX), 0x72, 2, 0.3f, NULL);
                } else {
                    s = fn_800D6CE4((s16)LAYOUT(textX), 0x60, 0, 1.4f, lbl_80227FF4[0]);
                }
                break;
            case 1:
                if (flag != 0) {
                    fn_8011B688(adults, LAYOUT(textX), 0x72, 2, 0.3f, NULL);
                } else {
                    s = fn_800D6CE4((s16)LAYOUT(textX), 0x60, 0, 1.4f, lbl_80227FF4[0]);
                }
                fn_8011B688(vrated, LAYOUT(vratedX), 0x72, 2, 0.3f, NULL);
                break;
            case 2:
                if (flag != 0) {
                    fn_8011B688(adults, LAYOUT(textX), 0x72, 2, scale, NULL);
                } else {
                    s = fn_800D6CE4((s16)LAYOUT(textX), 0x60, 0, 1.4f, lbl_80227FF4[0]);
                }
                fn_8011B688(vrated, LAYOUT(vratedX), 0x72, 2, scale, NULL);
                fn_8011B688(xrated, LAYOUT(xratedX) + 16, 0x72, 2, scale, NULL);
                break;
            }
            if (s != NULL) {
                s->flags22C &= ~0x00040000;
            }
        }
        for (i = 1; i <= 7; i++) {
            st[2] = '0' + i;
            fn_8011B688(st, LAYOUT(stageX), i * 40 + 122, 2, 0.3f, NULL);
            if (GW->difficultyF1 == 0) {
                for (j = 0; j < 1; j++) {
                    CELL(j)
                }
            } else {
                for (j = 0; j < rating + 1; j++) {
                    CELL(j + 1)
                }
            }
        }
        if (GW->difficultyF1 > 0) {
            for (i = 1; i <= 3; i++) {
                n = 0;
                for (j = 0; j <= 6; j++) {
                    if (g->done[j + i * 10] != 0) {
                        n++;
                    }
                }
                if (n == 7) {
                    if (GW->value160 == 0) {
                        GW->flagsD4 |= 0x1000;
                    } else if (GW->value160 == 6) {
                        GW->flagsD4 |= 0x2000;
                    } else if (GW->value160 == 7) {
                        GW->flagsD4 |= 0x8000;
                    } else if (GW->value160 == 8) {
                        GW->flagsD4 |= 0x4000;
                    }
                }
            }
        }
        res->state4++;
    case 2:
        fn_8011B394(&e->label158, 0, 64.0f);
        fn_80113D50(e);
        if (lbl_8026E958[0] & 0x100) {
            fn_8012A2E8(0, 0xC8, 0);
            res->state4 = 0;
            return 1;
        }
        break;
    }
    return 0;
}
