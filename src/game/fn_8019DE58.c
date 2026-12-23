/* Title menu: attract loop, main menu, rating / load-slot / option sub-menus and the
   character-select names. One source file by its shared string pool. */
#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))

/* A text label: the pieces fn_8011B688 creates, NULL-terminated. */
typedef struct {
    void *parts[15];
} Label;

/* The menu's background and pieces (GameWorldObject-like). */
typedef struct {
    u8 pad0[0x40];
    f32 value40;
    f32 value44;
    u8 pad48[0x80 - 0x48];
    GameVec3 vec80;
    u8 pad8C[0x90 - 0x8C];
    f32 value90;
    u8 pad94[0x98 - 0x94];
    f32 value98;
    u8 pad9C[0xB4 - 0x9C];
    f32 valueB4;
    u8 padB8[0xD0 - 0xB8];
    u32 flagsD0;
    u8 padD4[0x10B - 0xD4];
    u8 order10B;
    u32 value10C;
    u8 pad110[0x222 - 0x110];
    u16 type222;
    u8 pad224[0x24D - 0x224];
    u8 value24D;
} MenuPiece;

/* The title-menu work, pointed to by lbl_80338244. */
typedef struct {
    u8 state;
    s8 sub;
    u8 value2;
    u8 pad3;
    s8 cursor;
    s8 slot;
    s8 rating;
    u8 pad7[0xC - 0x7];
    s32 valueC;
    u8 pad10[0x14 - 0x10];
    f32 alpha14;
    f32 value18;
    f32 value1C;
    u8 pad20[0x28 - 0x20];
    s32 counter28;
    s32 timer2C;     /* counts frames to 600, then starts again */
    s32 value30;
    u32 flags34;
    s32 file38;      /* what fn_8000ACA4 returns for data/card.dat */
    union {
        Label label;
        struct {
            MenuPiece *back;
            MenuPiece *piece40;
            MenuPiece *piece44;
            MenuPiece *piece48;
            MenuPiece *piece4C;
            MenuPiece *piece50;
            void *pad54;
            u8 *obj58;
        } parts;
    } background; /* 0x3C */
    Label labels[8]; /* 0x78 */
} Menu;
extern Menu *lbl_80338244;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xD4];
    u32 flagsD4;
    u8 padD8[0xF1 - 0xD8];
    s8 difficultyF1;
    u8 padF2[0x15D - 0xF2];
    s8 value15D;
    u8 pad15E[0x160 - 0x15E];
    s8 value160;
    u8 pad161[0xC8C - 0x161];
    u8 modeC8C;
    u8 modeC8D;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
    u8 pad1C[4];
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;

extern u8 *lbl_80338100;
extern f32 lbl_8024AA2C[]; /* label positions as x, y pairs */
extern f32 lbl_8024AA84[];

void fn_8011B688(const char *text, s32 x, s32 y, s32 kind, f32 scale, Label *label);
void fn_8011B53C(Label *label, f32 r, f32 g, f32 b, f32 a);
void fn_8011B5E0(Label *label, f32 r, f32 g, f32 b, f32 alpha, s32 kind);
void fn_8011B394(Label *label, s32 a, f32 value);
void fn_8011B354(Label *label, s32 a, f32 value);
void fn_8011B2FC(Label *label);
u8 *fn_800C5228(s32 a, int b, GameVec3 *p, int c);
u8 *fn_8019FC6C(int mode, f32 x, f32 y, f32 value);
s32 fn_80129D10(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E0E7C(s32);
void fn_80119B30(void);
s32 fn_80118BC0(s32);
void fn_8011B8BC(s32);
void fn_8019DFFC(void);
void fn_8019E2AC(void);
void fn_8019E5D8(void);
void fn_8019FD74(void);
s32 fn_800081F4(void);
void fn_80009A7C(void);
void fn_800E0C40(void);
void fn_800E3380(void *fn);
void fn_800D868C(void);
void fn_8019E94C(void);
extern volatile s32 lbl_80338240;
void fn_800C4AE4(u8 *o, u16 a, int b);
s32 fn_800E0C94(void);
void fn_800E4CEC(s32);

s32 fn_801A3D84(void);
s32 fn_8000ACA4(const char *, u32, s32, s32);
s32 fn_8000B844(s32, s32, s32, s32);
void fn_800C468C(s32);
s32 fn_800E1464(u32, s32, s32);
void fn_800C4898(s32, s32);
void *memset(void *, int, u32);

extern u8 lbl_8024AA14[][3]; /* background colours, cycled by fn_8019DA58 */
#define M lbl_80338244

/* Animates the menu background: scrolls its four pieces over 600 frames, then puts them
   back, and blends the backdrop's colour from one lbl_8024AA14 entry to the next.
   The first loop tests the pieces through the local pointer and reads the timer through
   the global; using one of them for both changes the register allocation. */
void fn_8019DA58(void) {
    s32 i;
    s32 k;
    f32 t;
    MenuPiece *piece;
    MenuPiece *p, *q;
    {
        Menu *menu = M;
        for (i = 0; i < 4 && (p = (&menu->background.parts.piece44)[i]) != 0; i++) {
            p->value40 = p->vec80.x - (f32)M->timer2C * 512.0f / 600.0f;
            p->value44 = p->vec80.y + (f32)M->timer2C * 448.0f / 600.0f;
        }
    }
    M->timer2C++;
    if (M->timer2C > 600) {
        for (i = 0; i < 4 && (q = (&M->background.parts.piece44)[i]) != 0; i++) {
            q->value40 = q->vec80.x;
            q->value44 = q->vec80.y;
        }
        M->timer2C = 0;
    }
    piece = M->background.parts.piece40;
    M->value30 += 3;
    k = (M->value30 >> 8) & 0xf;
    if (k > 5) {
        M->value30 &= 0xff;
        k = 0;
    }
    t = (f32)(M->value30 & 0xff) / 256.0f;
    if (piece != 0) {
        F32AT(piece, 0xa8) = (f32)lbl_8024AA14[k][0] * (1.0f - t) + (f32)lbl_8024AA14[k + 1][0] * t;
        F32AT(piece, 0xac) = (f32)lbl_8024AA14[k][1] * (1.0f - t) + (f32)lbl_8024AA14[k + 1][1] * t;
        F32AT(piece, 0xb0) = (f32)lbl_8024AA14[k][2] * (1.0f - t) + (f32)lbl_8024AA14[k + 1][2] * t;
    }
}
#undef M

/* Starts the title menu, by the work's sub-state: wait a frame; wait for fn_801A3D84, and
   if bit 0x2000 of lbl_803381B4 is set go straight to state 2; otherwise open
   data/card.dat, and once fn_8000B844 reports it loaded, set the screen up and go to
   state 1 with the fade at 0. */
void fn_8019DCEC(void)
{
    s32 status;
    switch (lbl_80338244->sub) {
    case 0:
        lbl_80338244->sub++;
        break;
    case 1:
        if (fn_801A3D84() != 0) {
            lbl_80338244->sub++;
            if (lbl_803381B4 & 0x2000) {
                fn_800E0C40();
                lbl_80338244->state = 2;
                lbl_80338244->sub = 0;
                lbl_80338244->value2 = 0;
            }
        }
        break;
    case 2:
        lbl_80338244->file38 = fn_8000ACA4("data/card.dat", 0x811f8000, 0x600000, 1);
        lbl_80338244->sub++;
    case 3:
        status = fn_8000B844(lbl_80338244->file38, 0, 0, 0);
        if (status == 1) {
            fn_800C468C(0);
            fn_800C4898(fn_800E1464(0x811f8000, 2, 0), 1);
            memset(lbl_80338100, 0, 0x6c);
            lbl_80338244->alpha14 = 0.0f;
            lbl_80338244->state = 1;
            lbl_80338244->sub = 0;
            lbl_80338244->value2 = 0;
        }
        break;
    }
}

void fn_8019DE58(void) {
    fn_8011B8BC(0);
    switch (lbl_80338244->sub) {
    case 0:
        if (fn_800081F4() != 0) {
            *(volatile u32 *)&lbl_803381B4 |= 0x2000;
            lbl_80338244->sub++;
        }
        break;
    case 1:
        lbl_80338244->alpha14 = 90.0f;
        lbl_80338244->sub++;
    case 2:
        lbl_80338244->alpha14 -= 1.0f;
        if (lbl_80338244->alpha14 > 0.0f) {
            fn_80009A7C();
        } else {
            lbl_80338244->sub++;
        }
        break;
    case 3:
        fn_800E0C40();
        lbl_80338244->alpha14 = 0.0f;
        lbl_80338244->state++;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        break;
    }
}

void fn_8019DF60(void) {
    if (lbl_80338244->sub == 0) {
        lbl_80338244->sub++;
    } else if (lbl_80338244->sub == 1) {
        if (fn_800E0C94() != 0) {
            lbl_80338244->sub++;
        }
    } else {
        fn_800E4CEC(1);
        lbl_80338244->valueC = 0;
        lbl_80338244->state++;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        lbl_80338244->cursor = 0;
    }
}

void fn_8019DFFC(void) {
    GameVec3 pos;

    switch (lbl_80338244->sub) {
    case 0:
        lbl_80338244->value30 = 0;
        lbl_80338244->sub++;
    case 1:
        pos.x = 244.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        lbl_80338244->background.parts.back = (MenuPiece *)fn_800C5228(0x75, 0, &pos, 0x12);
        lbl_80338244->background.parts.back->value10C = 0x1040500;
        lbl_80338244->background.parts.back->flagsD0 |= 0x2000;
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        lbl_80338244->background.parts.piece40 = (MenuPiece *)fn_800C5228(0x340, 0, &pos, 0x14);
        lbl_80338244->background.parts.piece40->value90 = 64.0f;
        lbl_80338244->background.parts.piece40->valueB4 = 1.0f;
        lbl_80338244->background.parts.piece40->value10C = 0x1040100;
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        lbl_80338244->background.parts.piece44 = (MenuPiece *)fn_800C5228(0x341, 0, &pos, 0x13);
        lbl_80338244->background.parts.piece44->value10C = 0x1040100;
        lbl_80338244->background.parts.piece44->valueB4 = 1.0f;
        lbl_80338244->background.parts.piece44->vec80 = pos;
        pos.y -= 448.0f;
        lbl_80338244->background.parts.piece48 = (MenuPiece *)fn_800C5228(0x341, 0, &pos, 0x13);
        lbl_80338244->background.parts.piece48->value10C = 0x1040100;
        lbl_80338244->background.parts.piece48->valueB4 = 1.0f;
        lbl_80338244->background.parts.piece48->vec80 = pos;
        pos.x += 512.0f;
        lbl_80338244->background.parts.piece4C = (MenuPiece *)fn_800C5228(0x341, 0, &pos, 0x13);
        lbl_80338244->background.parts.piece4C->value10C = 0x1040100;
        lbl_80338244->background.parts.piece4C->valueB4 = 1.0f;
        lbl_80338244->background.parts.piece4C->vec80 = pos;
        pos.y += 448.0f;
        lbl_80338244->background.parts.piece50 = (MenuPiece *)fn_800C5228(0x341, 0, &pos, 0x13);
        lbl_80338244->background.parts.piece50->value10C = 0x1040100;
        lbl_80338244->background.parts.piece50->valueB4 = 1.0f;
        lbl_80338244->background.parts.piece50->vec80 = pos;
        lbl_80338244->state++;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        break;
    }
}

void fn_8019E2AC(void) {
    GameVec3 pos;
    MenuPiece *back = lbl_80338244->background.parts.back;
    s32 pressed = 0;

    if (lbl_8026E940.pressed & 0x1000) {
        pressed = 1;
    }
    back->value44 -= 2.0f;
    lbl_80338244->background.parts.piece40->valueB4 += 10.0f;
    if (lbl_80338244->background.parts.piece40->valueB4 > 255.0f) {
        lbl_80338244->background.parts.piece40->valueB4 = 255.0f;
        lbl_80338244->background.parts.piece40->value10C = 0;
    }
    lbl_80338244->background.parts.piece44->valueB4 += 4.0f;
    lbl_80338244->background.parts.piece48->valueB4 += 4.0f;
    lbl_80338244->background.parts.piece4C->valueB4 += 4.0f;
    lbl_80338244->background.parts.piece50->valueB4 += 4.0f;
    if (lbl_80338244->background.parts.piece44->valueB4 > 64.0f) {
        lbl_80338244->background.parts.piece44->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece48->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece4C->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece50->valueB4 = 64.0f;
    }
    if (back->value44 <= 168.0f || pressed) {
        back->value44 = 168.0f;
        lbl_80338244->background.parts.piece40->valueB4 = 255.0f;
        lbl_80338244->background.parts.piece40->value10C = 0;
        lbl_80338244->background.parts.piece44->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece48->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece4C->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece50->valueB4 = 64.0f;
        pos.x = 256.0f;
        pos.y = 425.0f;
        pos.z = 0.0f;
        lbl_80338244->background.parts.obj58 = fn_800C5228(0x79, 0, &pos, 0x10);
        fn_8011B688("NEW GAME", 0xB2, 0x136, 0x10, 0.35f, &lbl_80338244->labels[0]);
        fn_8011B688("LOAD GAME", 0xB2, 0x15E, 0x10, 0.35f, &lbl_80338244->labels[1]);
        fn_8011B688("OPTIONS", 0xB2, 0x186, 0x10, 0.35f, &lbl_80338244->labels[2]);
        if (S16AT(lbl_80338100, 0xC) != 0) {
            lbl_80338244->cursor = 1;
            fn_8011B53C(&lbl_80338244->labels[0], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[1], 30.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
        } else {
            lbl_80338244->cursor = 0;
            fn_8011B53C(&lbl_80338244->labels[0], 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[1], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
        }
        lbl_80338244->state++;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
    }
}

void fn_8019E5D8(void) {
    switch (lbl_80338244->cursor) {
    case 0:
        fn_8011B5E0(&lbl_80338244->labels[0], 30.0f, 255.0f, 255.0f, 255.0f, 0xF);
        fn_8011B5E0(&lbl_80338244->labels[1], 128.0f, 128.0f, 128.0f, 255.0f, 0x10);
        fn_8011B5E0(&lbl_80338244->labels[2], 128.0f, 128.0f, 128.0f, 255.0f, 0x10);
        fn_8011B394(&lbl_80338244->labels[0], 0, 310.0f);
        fn_8011B394(&lbl_80338244->labels[1], 1, 350.0f);
        fn_8011B394(&lbl_80338244->labels[2], 1, 390.0f);
        break;
    case 1:
        fn_8011B5E0(&lbl_80338244->labels[0], 128.0f, 128.0f, 128.0f, 255.0f, 0x10);
        fn_8011B5E0(&lbl_80338244->labels[1], 30.0f, 255.0f, 30.0f, 255.0f, 0xF);
        fn_8011B5E0(&lbl_80338244->labels[2], 128.0f, 128.0f, 128.0f, 255.0f, 0x10);
        fn_8011B394(&lbl_80338244->labels[0], 1, 310.0f);
        fn_8011B394(&lbl_80338244->labels[1], 0, 350.0f);
        fn_8011B394(&lbl_80338244->labels[2], 1, 390.0f);
        break;
    case 2:
        fn_8011B5E0(&lbl_80338244->labels[0], 128.0f, 128.0f, 128.0f, 255.0f, 0x10);
        fn_8011B5E0(&lbl_80338244->labels[1], 128.0f, 128.0f, 128.0f, 255.0f, 0x10);
        fn_8011B5E0(&lbl_80338244->labels[2], 255.0f, 128.0f, 255.0f, 255.0f, 0xF);
        fn_8011B394(&lbl_80338244->labels[0], 1, 310.0f);
        fn_8011B394(&lbl_80338244->labels[1], 1, 350.0f);
        fn_8011B394(&lbl_80338244->labels[2], 0, 390.0f);
        break;
    }
    if (lbl_8026E940.repeat & 0x80008) {
        lbl_80338244->cursor--;
        if (lbl_80338244->cursor & 0x80) {
            lbl_80338244->cursor = 0;
        } else {
            fn_80129D10(1, 0);
        }
    } else if (lbl_8026E940.repeat & 0x40004) {
        lbl_80338244->cursor++;
        if (lbl_80338244->cursor > 2) {
            lbl_80338244->cursor = 2;
        } else {
            fn_80129D10(1, 0);
        }
    }
    if (lbl_8026E940.pressed & 0x1100) {
        GAME_WORDS->value15D = 0;
        GAME_WORDS->value160 = 0;
        fn_80129D10(1, 0xB);
        if (lbl_80338244->cursor == 0) {
            if (!(GAME_WORDS->flagsD4 & 0xF00)) {
                lbl_80338244->state = 6;
            } else {
                lbl_80338244->state = 0xA;
                lbl_80338244->slot = 0;
            }
        } else {
            lbl_80338244->state = lbl_80338244->cursor + 6;
        }
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
    }
    fn_8019E94C();
}

void fn_8019E94C(void) {
    if (lbl_8026E940.pressed != 0) {
        lbl_80338244->counter28 = 0;
    }
    if (++lbl_80338244->counter28 > 0x1E0) {
        lbl_80338244->counter28 = 0;
        lbl_80338244->state = 0xB;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
    }
}

extern u32 lbl_8024AA74[];

#define POS_X(i) ((s32)lbl_8024AA2C[(i) * 2])
#define POS_Y(i) ((s32)lbl_8024AA2C[(i) * 2 + 1])
#define RATING_PIECE(mode) \
    fn_8019FC6C(mode, lbl_8024AA2C[(base + 1) * 2], lbl_8024AA2C[(base + 1) * 2 + 1], base != 0 ? 0.25f : 0.4f)

void fn_8019E9A4(void) {
    s32 base;
    s32 rating;

    if (GAME_WORDS->flagsD4 & 2) {
        base = 5;
    } else if (GAME_WORDS->flagsD4 & 1) {
        base = 2;
    } else {
        base = 0;
    }
    switch (lbl_80338244->sub) {
    case 0:
        lbl_80338244->rating = 1;
        lbl_80338244->labels[4].parts[0] = RATING_PIECE(1);
        if (GAME_WORDS->flagsD4 & 2) {
            fn_8011B688("@-RATED", POS_X(base + 2), POS_Y(base + 2), 0xE, 0.25f, &lbl_80338244->labels[5]);
            fn_8011B688("# @-RATED", POS_X(base + 3), POS_Y(base + 3), 0xE, 0.25f, &lbl_80338244->labels[6]);
            fn_8011B688("KIDS", POS_X(base), POS_Y(base), 0xE, 0.25f, &lbl_80338244->labels[3]);
        } else if (GAME_WORDS->flagsD4 & 1) {
            fn_8011B688("@-RATED", POS_X(base + 2), POS_Y(base + 2), 0xE, 0.25f, &lbl_80338244->labels[5]);
            fn_8011B688("KIDS", POS_X(base), POS_Y(base), 0xE, 0.25f, &lbl_80338244->labels[3]);
        } else {
            fn_8011B688("KIDS", POS_X(base), POS_Y(base), 0xE, 0.4f, &lbl_80338244->labels[3]);
        }
        fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[5], 255.0f, 255.0f, 30.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[6], 255.0f, 255.0f, 30.0f, 1.0f);
        fn_8011B394(&lbl_80338244->labels[0], 1, 300.0f);
        lbl_80338244->value18 = 178.0f;
        lbl_80338244->sub++;
        break;
    case 1:
        lbl_80338244->value18 += 25.0f;
        fn_8011B394(&lbl_80338244->labels[1], 2, lbl_80338244->value18);
        fn_8011B394(&lbl_80338244->labels[2], 2, lbl_80338244->value18);
        if (lbl_80338244->value18 > 512.0f) {
            fn_8011B2FC(&lbl_80338244->labels[1]);
            fn_8011B2FC(&lbl_80338244->labels[2]);
            lbl_80338244->alpha14 = 1.0f;
            lbl_80338244->value18 = 5.0f;
            lbl_80338244->sub++;
        }
        break;
    case 2:
        if (((MenuPiece *)lbl_80338244->labels[4].parts[0])->flagsD0 & 1) {
            lbl_80338244->labels[4].parts[0] = RATING_PIECE(2);
        }
        fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[5], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[6], 0, lbl_80338244->value18);
        if (GAME_WORDS->flagsD4 & 3) {
            lbl_80338244->value18 -= 0.15f;
            if (lbl_80338244->value18 < 0.25f) {
                lbl_80338244->value18 = 0.25f;
            }
        } else {
            lbl_80338244->value18 -= 0.15f;
            if (lbl_80338244->value18 < 0.4f) {
                lbl_80338244->value18 = 0.4f;
            }
        }
        lbl_80338244->alpha14 += 4.0f;
        if (lbl_80338244->alpha14 > 200.0f || (lbl_8026E940.pressed & 0x100)) {
            if (GAME_WORDS->flagsD4 & 3) {
                lbl_80338244->value18 = 0.25f;
            } else {
                lbl_80338244->value18 = 0.4f;
            }
            fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
            fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
            fn_8011B354(&lbl_80338244->labels[5], 0, lbl_80338244->value18);
            fn_8011B354(&lbl_80338244->labels[6], 0, lbl_80338244->value18);
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f);
            lbl_80338244->sub++;
        }
        break;
    case 3: {
        PadState *pad = &lbl_8026E940;

        rating = lbl_80338244->rating;
        if (pad->pressed & 0x1100) {
            fn_80129D10(1, 0x17);
            fn_8011B2FC(&lbl_80338244->labels[4]);
            if (lbl_80338244->rating == 1) {
                lbl_80338244->labels[4].parts[0] = RATING_PIECE(1);
            } else {
                lbl_80338244->labels[4].parts[0] = RATING_PIECE(0);
            }
            lbl_80338244->alpha14 = 255.0f;
            lbl_80338244->value18 = 1.0f;
            lbl_80338244->sub++;
            break;
        }
        if (base == 5) {
            if (pad->repeat & 0x20002) {
                lbl_80338244->rating++;
                if (lbl_80338244->rating & 1) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->rating--;
                }
            } else if (pad->repeat & 0x10001) {
                lbl_80338244->rating--;
                if (!(lbl_80338244->rating & 1)) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->rating++;
                }
            } else if (pad->repeat & 0x80008) {
                lbl_80338244->rating -= 2;
                if (!(lbl_80338244->rating & 0x80)) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->rating += 2;
                }
            } else if (pad->repeat & 0x40004) {
                lbl_80338244->rating += 2;
                if (lbl_80338244->rating <= 3) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->rating -= 2;
                }
            }
        } else if (base == 2) {
            if (pad->repeat & 0x20002) {
                if (rating != 2) {
                    lbl_80338244->rating++;
                    if (lbl_80338244->rating > 1) {
                        lbl_80338244->rating = 1;
                    } else {
                        fn_80129D10(1, 3);
                    }
                }
            } else if (pad->repeat & 0x10001) {
                if (rating != 2) {
                    lbl_80338244->rating--;
                    if (lbl_80338244->rating & 0x80) {
                        lbl_80338244->rating = 0;
                    } else {
                        fn_80129D10(1, 3);
                    }
                }
            } else if (pad->repeat & 0x80008) {
                if (rating == 2) {
                    lbl_80338244->rating = 1;
                    fn_80129D10(1, 3);
                }
            } else if (pad->repeat & 0x40004) {
                if (rating != 2) {
                    lbl_80338244->rating = 2;
                    fn_80129D10(1, 3);
                }
            }
        } else {
            if (pad->repeat & 0x20002) {
                lbl_80338244->rating++;
                if (lbl_80338244->rating > 1) {
                    lbl_80338244->rating = 1;
                } else {
                    fn_80129D10(1, 3);
                }
            } else if (pad->repeat & 0x10001) {
                lbl_80338244->rating--;
                if (lbl_80338244->rating & 0x80) {
                    lbl_80338244->rating = 0;
                } else {
                    fn_80129D10(1, 3);
                }
            }
        }
        if (lbl_80338244->rating == 0) {
            fn_8011B5E0(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, 255.0f, 0xE);
            fn_8011B5E0(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B394(&lbl_80338244->labels[3], 0, lbl_8024AA2C[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 1, lbl_8024AA2C[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 1, lbl_8024AA2C[(base + 3) * 2 + 1]);
        } else if (lbl_80338244->rating == 1) {
            fn_8011B5E0(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, 255.0f, 0xE);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B394(&lbl_80338244->labels[3], 1, lbl_8024AA2C[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 1, lbl_8024AA2C[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 1, lbl_8024AA2C[(base + 3) * 2 + 1]);
        } else if (lbl_80338244->rating == 2) {
            fn_8011B5E0(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[5], 255.0f, 255.0f, 30.0f, 255.0f, 0xE);
            fn_8011B5E0(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B394(&lbl_80338244->labels[3], 1, lbl_8024AA2C[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 0, lbl_8024AA2C[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 1, lbl_8024AA2C[(base + 3) * 2 + 1]);
        } else if (lbl_80338244->rating == 3) {
            fn_8011B5E0(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[6], 255.0f, 255.0f, 30.0f, 255.0f, 0xE);
            fn_8011B394(&lbl_80338244->labels[3], 1, lbl_8024AA2C[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 1, lbl_8024AA2C[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 0, lbl_8024AA2C[(base + 3) * 2 + 1]);
        }
        if (rating != lbl_80338244->rating && (lbl_80338244->rating == 1 || rating == 1)) {
            fn_8011B2FC(&lbl_80338244->labels[4]);
            if (lbl_80338244->rating == 1) {
                lbl_80338244->labels[4].parts[0] = RATING_PIECE(1);
            } else {
                lbl_80338244->labels[4].parts[0] = RATING_PIECE(0);
            }
        } else if (((MenuPiece *)lbl_80338244->labels[4].parts[0])->flagsD0 & 1) {
            lbl_80338244->labels[4].parts[0] = RATING_PIECE(2);
        }
        break;
    }
    case 4:
        lbl_80338244->alpha14 -= 8.0f;
        lbl_80338244->value18 += 1.0f;
        if (lbl_80338244->rating == 0) {
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        } else if (lbl_80338244->rating == 1) {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        } else if (lbl_80338244->rating == 2) {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 255.0f, 255.0f, 30.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[5], 0, lbl_80338244->value18);
        } else if (lbl_80338244->rating == 3) {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 255.0f, 255.0f, 30.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[6], 0, lbl_80338244->value18);
        }
        fn_8011B53C(&lbl_80338244->labels[4], 255.0f, 255.0f, 255.0f, lbl_80338244->alpha14);
        GAME_WORDS->difficultyF1 = lbl_80338244->rating;
        if (lbl_80338244->alpha14 <= 0.0f) {
            fn_8011B2FC(&lbl_80338244->labels[3]);
            fn_8011B2FC(&lbl_80338244->labels[4]);
            fn_8011B2FC(&lbl_80338244->labels[5]);
            fn_8011B2FC(&lbl_80338244->labels[6]);
            lbl_80338244->sub++;
        }
        break;
    case 5:
        fn_80129D10(1, (u16)lbl_8024AA74[GAME_WORDS->difficultyF1]);
        lbl_80338244->value1C = 282.0f;
        fn_800E28FC(0, 0, 0xFF, 0x11A, 0);
        GAME_WORDS->modeC8C = 0;
        GAME_WORDS->modeC8D = 4;
        fn_800E0E7C(1);
        lbl_80338244->sub++;
        break;
    case 6:
        lbl_80338244->value1C -= 1.0f;
        if (lbl_80338244->value1C < 0.0f) {
            if (fn_800E2A20(0) != 0) {
                fn_800E3380(fn_800D868C);
            }
        }
        break;
    }
    if ((lbl_8026E940.pressed & 0x200) && lbl_80338244->sub <= 3) {
        fn_80129D10(1, 1);
        fn_8011B2FC(&lbl_80338244->labels[3]);
        fn_8011B2FC(&lbl_80338244->labels[4]);
        fn_8011B2FC(&lbl_80338244->labels[5]);
        fn_8011B2FC(&lbl_80338244->labels[6]);
        fn_8011B2FC(&lbl_80338244->labels[1]);
        fn_8011B2FC(&lbl_80338244->labels[2]);
        if (!(GAME_WORDS->flagsD4 & 0xF00)) {
            lbl_80338244->state = 5;
            lbl_80338244->sub = 0;
            lbl_80338244->value2 = 0;
            fn_8011B688("LOAD GAME", 0xB2, 0x15E, 0x10, 0.35f, &lbl_80338244->labels[1]);
            fn_8011B688("OPTIONS", 0xB2, 0x186, 0x10, 0.35f, &lbl_80338244->labels[2]);
        } else {
            lbl_80338244->state = 0xA;
            lbl_80338244->sub = 0;
            lbl_80338244->value2 = 0;
        }
        lbl_80338244->alpha14 = 0.0f;
        lbl_80338244->value18 = 0.0f;
        fn_8019E94C();
    }
}

u8 *fn_8019FC6C(int mode, f32 x, f32 y, f32 value) {
    GameVec3 pos;
    MenuPiece *piece;
    s32 order;

    pos.x = x;
    pos.y = y;
    pos.z = 0.0f;
    if (mode == 0) {
        lbl_80338240 = 0x330;
        piece = (MenuPiece *)fn_800C5228(0x330, 0, &pos, 0xF);
        order = 0;
    } else if (mode == 1) {
        lbl_80338240 = 0x32F;
        piece = (MenuPiece *)fn_800C5228(0x32F, 0, &pos, 0xE);
        order = 4;
    } else {
        s32 last = lbl_80338240;

        order = 4;
        if (last != 0x331) {
            lbl_80338240 = last + 1;
        } else {
            lbl_80338240 = 0x32F;
        }
        piece = (MenuPiece *)fn_800C5228(lbl_80338240, 0, &pos, 0xE);
    }
    piece->value98 = value;
    piece->order10B = order;
    piece->flagsD0 |= 0x8000;
    if (mode == 0) {
        piece->value24D = 3;
    }
    fn_800C4AE4((u8 *)piece, piece->type222, 0);
    return (u8 *)piece;
}

void fn_8019FD74(void) {
    switch (lbl_80338244->sub) {
    case 0:
        fn_8011B688("SLOT A", -200, 360, 0x10, 0.4f, &lbl_80338244->labels[3]);
        fn_8011B688("SLOT B", -200, 360, 0x10, 0.4f, &lbl_80338244->labels[4]);
        fn_8011B394(&lbl_80338244->labels[1], 1, 350.0f);
        lbl_80338244->value18 = 178.0f;
        lbl_80338244->sub++;
        break;
    case 1:
        lbl_80338244->value18 += 25.0f;
        fn_8011B394(&lbl_80338244->labels[0], 2, lbl_80338244->value18);
        fn_8011B394(&lbl_80338244->labels[2], 2, lbl_80338244->value18);
        if (lbl_80338244->value18 > 512.0f) {
            lbl_80338244->sub++;
            fn_8011B2FC(&lbl_80338244->labels[0]);
            fn_8011B2FC(&lbl_80338244->labels[2]);
            lbl_80338244->alpha14 = 1.0f;
            lbl_80338244->value18 = 5.0f;
            lbl_80338244->value1C = 350.0f;
        }
        break;
    case 2:
        fn_8011B394(&lbl_80338244->labels[3], 2, 100.0f);
        fn_8011B394(&lbl_80338244->labels[4], 2, 290.0f);
        fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        lbl_80338244->value1C -= 2.0f;
        if (lbl_80338244->value1C < 300.0f) {
            lbl_80338244->value1C = 300.0f;
        }
        fn_8011B394(&lbl_80338244->labels[1], 1, lbl_80338244->value1C);
        lbl_80338244->value18 -= 0.15f;
        if (lbl_80338244->value18 < 0.4f) {
            lbl_80338244->value18 = 0.4f;
        }
        lbl_80338244->alpha14 += 4.0f;
        if (lbl_80338244->alpha14 > 220.0f || (lbl_8026E940.pressed & 0x100)) {
            fn_8011B394(&lbl_80338244->labels[1], 1, 300.0f);
            fn_8011B354(&lbl_80338244->labels[3], 0, 0.4f);
            fn_8011B354(&lbl_80338244->labels[4], 0, 0.4f);
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            lbl_80338244->slot = 0;
            lbl_80338244->sub++;
        }
        break;
    case 3:
        if (lbl_8026E940.repeat & 0x20002) {
            lbl_80338244->slot++;
            if (lbl_80338244->slot > 1) {
                lbl_80338244->slot = 1;
            } else {
                fn_80129D10(1, 3);
            }
        } else if (lbl_8026E940.repeat & 0x10001) {
            lbl_80338244->slot--;
            if (lbl_80338244->slot & 0x80) {
                lbl_80338244->slot = 0;
            } else {
                fn_80129D10(1, 3);
            }
        }
        if (lbl_80338244->slot == 0) {
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&lbl_80338244->labels[3], 0, 360.0f);
            fn_8011B394(&lbl_80338244->labels[4], 1, 360.0f);
        } else {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B394(&lbl_80338244->labels[3], 1, 360.0f);
            fn_8011B394(&lbl_80338244->labels[4], 0, 360.0f);
        }
        if (lbl_8026E940.pressed & 0x1100) {
            fn_80129D10(1, 0x17);
            lbl_80338244->alpha14 = 255.0f;
            lbl_80338244->value18 = 0.0f;
            lbl_80338244->sub++;
        }
        break;
    case 4:
        lbl_80338244->alpha14 -= 8.0f;
        lbl_80338244->value18 += 1.0f;
        if (lbl_80338244->slot == 0) {
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 30.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        } else {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 255.0f, 255.0f, 30.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        }
        if (lbl_80338244->alpha14 <= 0.0f) {
            fn_800E28FC(0, 0, 0xFF, 0x1E, 0);
            lbl_80338244->sub++;
        }
        break;
    case 5:
        if (fn_800E2A20(0) != 0) {
            fn_80119B30();
            lbl_80338244->state = 9;
            lbl_80338244->sub = 0;
            lbl_80338244->value2 = 0;
            fn_800E28FC(0, 0xFF, 0, 0xA, 0);
        }
        break;
    }
    if ((lbl_8026E940.pressed & 0x200) && lbl_80338244->state == 7 && lbl_80338244->sub <= 3) {
        fn_80129D10(1, 1);
        lbl_80338244->state -= 2;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        lbl_80338244->alpha14 = 0.0f;
        lbl_80338244->value18 = 0.0f;
        fn_8011B2FC(&lbl_80338244->labels[3]);
        fn_8011B2FC(&lbl_80338244->labels[4]);
        fn_8011B2FC(&lbl_80338244->labels[0]);
        fn_8011B2FC(&lbl_80338244->labels[1]);
        fn_8011B2FC(&lbl_80338244->labels[2]);
        fn_8011B688("NEW GAME", 0xB2, 0x136, 0x10, 0.35f, &lbl_80338244->labels[0]);
        fn_8011B688("LOAD GAME", 0xB2, 0x15E, 0x10, 0.35f, &lbl_80338244->labels[1]);
        fn_8011B688("OPTIONS", 0xB2, 0x186, 0x10, 0.35f, &lbl_80338244->labels[2]);
        fn_8019E94C();
    }
}

void fn_801A0520(void) {
    switch (lbl_80338244->sub) {
    case 0:
        fn_8011B688("CONFIG.", -400, 360, 0x10, 0.4f, &lbl_80338244->labels[3]);
        fn_8011B688("@-GALLERY", -400, 360, 0x10, 0.4f, &lbl_80338244->labels[4]);
        fn_8011B394(&lbl_80338244->labels[2], 1, 390.0f);
        lbl_80338244->value18 = 178.0f;
        lbl_80338244->sub++;
        break;
    case 1:
        lbl_80338244->value18 += 25.0f;
        fn_8011B394(&lbl_80338244->labels[0], 2, lbl_80338244->value18);
        fn_8011B394(&lbl_80338244->labels[1], 2, lbl_80338244->value18);
        if (lbl_80338244->value18 > 512.0f) {
            lbl_80338244->sub++;
            fn_8011B2FC(&lbl_80338244->labels[0]);
            fn_8011B2FC(&lbl_80338244->labels[1]);
            lbl_80338244->alpha14 = 1.0f;
            lbl_80338244->value18 = 5.0f;
            lbl_80338244->value1C = 350.0f;
        }
        break;
    case 2:
        fn_8011B394(&lbl_80338244->labels[3], 2, 60.0f);
        fn_8011B394(&lbl_80338244->labels[4], 2, 240.0f);
        fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 255.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        lbl_80338244->value1C -= 3.0f;
        if (lbl_80338244->value1C < 300.0f) {
            lbl_80338244->value1C = 300.0f;
        }
        fn_8011B394(&lbl_80338244->labels[2], 1, lbl_80338244->value1C);
        lbl_80338244->value18 -= 0.15f;
        if (lbl_80338244->value18 < 0.4f) {
            lbl_80338244->value18 = 0.4f;
        }
        lbl_80338244->alpha14 += 4.0f;
        if (lbl_80338244->alpha14 > 220.0f || (lbl_8026E940.pressed & 0x100)) {
            fn_8011B394(&lbl_80338244->labels[2], 1, 300.0f);
            fn_8011B354(&lbl_80338244->labels[3], 0, 0.4f);
            fn_8011B354(&lbl_80338244->labels[4], 0, 0.4f);
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            lbl_80338244->slot = 0;
            lbl_80338244->sub++;
        }
        break;
    case 3:
        if (lbl_8026E940.repeat & 0x20002) {
            lbl_80338244->slot++;
            if (lbl_80338244->slot > 1) {
                lbl_80338244->slot = 1;
            } else {
                fn_80129D10(1, 3);
            }
        } else if (lbl_8026E940.repeat & 0x10001) {
            lbl_80338244->slot--;
            if (lbl_80338244->slot & 0x80) {
                lbl_80338244->slot = 0;
            } else {
                fn_80129D10(1, 3);
            }
        }
        if (lbl_80338244->slot == 0) {
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&lbl_80338244->labels[3], 0, 360.0f);
            fn_8011B394(&lbl_80338244->labels[4], 1, 360.0f);
        } else {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 58.0f, 253.0f, 150.0f, 255.0f);
            fn_8011B394(&lbl_80338244->labels[3], 1, 360.0f);
            fn_8011B394(&lbl_80338244->labels[4], 0, 360.0f);
        }
        if (lbl_8026E940.pressed & 0x1100) {
            fn_80129D10(1, 0x17);
            lbl_80338244->alpha14 = 255.0f;
            lbl_80338244->value18 = 0.0f;
            lbl_80338244->sub++;
        }
        break;
    case 4:
        lbl_80338244->alpha14 -= 8.0f;
        lbl_80338244->value18 += 1.0f;
        if (lbl_80338244->slot == 0) {
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 255.0f, 255.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        } else {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 58.0f, 253.0f, 150.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        }
        if (lbl_80338244->alpha14 <= 0.0f) {
            fn_800E28FC(0, 0, 0xFF, 0x1E, 0);
            lbl_80338244->sub++;
        }
        break;
    case 5:
        if (fn_800E2A20(0) != 0) {
            if (lbl_80338244->slot == 0) {
                lbl_80338244->state = 0xC;
            } else {
                lbl_80338244->state = 0xD;
            }
            lbl_80338244->sub = 0;
            lbl_80338244->value2 = 0;
        }
        break;
    }
    if ((lbl_8026E940.pressed & 0x200) && lbl_80338244->state == 8 && lbl_80338244->sub <= 3) {
        fn_80129D10(1, 1);
        lbl_80338244->state = 5;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        lbl_80338244->alpha14 = 0.0f;
        lbl_80338244->value18 = 0.0f;
        fn_8011B2FC(&lbl_80338244->labels[3]);
        fn_8011B2FC(&lbl_80338244->labels[4]);
        fn_8011B2FC(&lbl_80338244->labels[0]);
        fn_8011B2FC(&lbl_80338244->labels[1]);
        fn_8011B2FC(&lbl_80338244->labels[2]);
        fn_8011B688("NEW GAME", 0xB2, 0x136, 0x10, 0.35f, &lbl_80338244->labels[0]);
        fn_8011B688("LOAD GAME", 0xB2, 0x15E, 0x10, 0.35f, &lbl_80338244->labels[1]);
        fn_8011B688("OPTIONS", 0xB2, 0x186, 0x10, 0.35f, &lbl_80338244->labels[2]);
    }
}

void fn_801A0CB8(void) {
    s32 result;
    s32 slot;
    u32 pressed;
    PadState *pad;

    lbl_80338244->flags34 |= 1;
    result = fn_80118BC0(lbl_80338244->slot);
    if (result == 1) {
        fn_8011B2FC(&lbl_80338244->background.label);
        fn_8011B2FC(&lbl_80338244->labels[0]);
        fn_8011B2FC(&lbl_80338244->labels[1]);
        fn_8011B2FC(&lbl_80338244->labels[2]);
        fn_8011B2FC(&lbl_80338244->labels[3]);
        fn_8011B2FC(&lbl_80338244->labels[4]);
        slot = lbl_80338244->slot;
        fn_8011B8BC(0);
        pad = &lbl_8026E940;
        pressed = pad->pressed;
        pad->pressed = 0;
        lbl_80338244->state = 3;
        lbl_80338244->sub = result;
        lbl_80338244->value2 = 0;
        fn_8019DFFC();
        lbl_80338244->background.parts.back->value44 = 168.0f;
        lbl_80338244->background.parts.piece44->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece48->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece4C->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece50->valueB4 = 64.0f;
        lbl_80338244->background.parts.piece40->valueB4 += 10.0f;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        fn_8019E2AC();
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        lbl_80338244->cursor = result;
        fn_8019E5D8();
        lbl_80338244->cursor = result;
        lbl_80338244->state = 7;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        fn_8019FD74();
        lbl_80338244->value18 = 512.0f;
        fn_8019FD74();
        lbl_80338244->value1C = 300.0f;
        lbl_80338244->value18 = 0.4f;
        lbl_80338244->alpha14 = 220.0f;
        fn_8019FD74();
        lbl_80338244->slot = slot;
        pad->pressed = pressed;
        lbl_80338244->flags34 &= ~1;
    }
}

#define NAME_X(i) ((s32)lbl_8024AA84[(i) * 2])
#define NAME_Y(i) ((s32)lbl_8024AA84[(i) * 2 + 1])

void fn_801A0E98(void) {
    s32 base;

    if (GAME_WORDS->flagsD4 & 0x400) {
        base = 5;
    } else if (GAME_WORDS->flagsD4 & 0x200) {
        base = 2;
    } else {
        base = 0;
    }
    switch (lbl_80338244->sub) {
    case 0:
        if (GAME_WORDS->flagsD4 & 0x400) {
            fn_8011B688("JOE", NAME_X(base), NAME_Y(base), 0xE, 0.3f, &lbl_80338244->labels[3]);
            fn_8011B688("SILVIA", NAME_X(base + 1), NAME_Y(base + 1), 0xE, 0.3f, &lbl_80338244->labels[4]);
            fn_8011B688("ALASTOR", NAME_X(base + 2), NAME_Y(base + 2), 0xE, 0.3f, &lbl_80338244->labels[5]);
            fn_8011B688("BLUE", NAME_X(base + 3), NAME_Y(base + 3), 0xE, 0.3f, &lbl_80338244->labels[6]);
        } else if (GAME_WORDS->flagsD4 & 0x200) {
            fn_8011B688("JOE", NAME_X(base), NAME_Y(base), 0xE, 0.3f, &lbl_80338244->labels[3]);
            fn_8011B688("SILVIA", NAME_X(base + 1), NAME_Y(base + 1), 0xE, 0.3f, &lbl_80338244->labels[4]);
            fn_8011B688("ALASTOR", NAME_X(base + 2), NAME_Y(base + 2), 0xE, 0.3f, &lbl_80338244->labels[5]);
        } else {
            fn_8011B688("JOE", NAME_X(base), NAME_Y(base), 0xE, 0.4f, &lbl_80338244->labels[3]);
            fn_8011B688("SILVIA", NAME_X(base + 1), NAME_Y(base + 1), 0xE, 0.4f, &lbl_80338244->labels[4]);
        }
        fn_8011B688("SUPER", NAME_X(base + 1), NAME_Y(base + 1), 0xE, 0.2f, &lbl_80338244->labels[7]);
        fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 128.0f, 255.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 1.0f);
        fn_8011B53C(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 1.0f);
        lbl_80338244->alpha14 = 1.0f;
        lbl_80338244->value18 = 5.0f;
        fn_8011B394(&lbl_80338244->labels[0], 1, 300.0f);
        lbl_80338244->value18 = 178.0f;
        lbl_80338244->sub++;
        break;
    case 1:
        lbl_80338244->value18 += 25.0f;
        fn_8011B394(&lbl_80338244->labels[1], 2, lbl_80338244->value18);
        fn_8011B394(&lbl_80338244->labels[2], 2, lbl_80338244->value18);
        if (lbl_80338244->value18 > 512.0f) {
            fn_8011B2FC(&lbl_80338244->labels[1]);
            fn_8011B2FC(&lbl_80338244->labels[2]);
            lbl_80338244->alpha14 = 1.0f;
            lbl_80338244->value18 = 5.0f;
            lbl_80338244->sub++;
        }
        break;
    case 2:
        fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[5], 0, lbl_80338244->value18);
        fn_8011B354(&lbl_80338244->labels[6], 0, lbl_80338244->value18);
        fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 128.0f, 255.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
        if (base != 0) {
            lbl_80338244->value18 -= 0.15f;
            if (lbl_80338244->value18 < 0.3f) {
                lbl_80338244->value18 = 0.3f;
            }
        } else {
            lbl_80338244->value18 -= 0.15f;
            if (lbl_80338244->value18 < 0.4f) {
                lbl_80338244->value18 = 0.4f;
            }
        }
        lbl_80338244->alpha14 += 4.0f;
        if (lbl_80338244->alpha14 > 200.0f || (lbl_8026E940.pressed & 0x100)) {
            if (base != 0) {
                lbl_80338244->value18 = 0.3f;
            } else {
                lbl_80338244->value18 = 0.4f;
            }
            fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
            fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
            fn_8011B354(&lbl_80338244->labels[5], 0, lbl_80338244->value18);
            fn_8011B354(&lbl_80338244->labels[6], 0, lbl_80338244->value18);
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 128.0f, 255.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f);
            lbl_80338244->sub++;
        }
        break;
    case 3: {
        PadState *pad = &lbl_8026E940;

        if (pad->pressed & 0x1100) {
            fn_80129D10(1, 0x17);
            GAME_WORDS->flagsD4 &= ~0x10000000;
            if (pad->held & 0x10) {
                if (lbl_80338244->slot == 0 && (GAME_WORDS->flagsD4 & 0x1000)) {
                    GAME_WORDS->flagsD4 |= 0x10000000;
                } else if (lbl_80338244->slot == 1 && (GAME_WORDS->flagsD4 & 0x2000)) {
                    GAME_WORDS->flagsD4 |= 0x10000000;
                } else if (lbl_80338244->slot == 2 && (GAME_WORDS->flagsD4 & 0x4000)) {
                    GAME_WORDS->flagsD4 |= 0x10000000;
                } else if (lbl_80338244->slot == 3 && (GAME_WORDS->flagsD4 & 0x8000)) {
                    GAME_WORDS->flagsD4 |= 0x10000000;
                }
            }
            lbl_80338244->alpha14 = 255.0f;
            lbl_80338244->value18 = 1.0f;
            lbl_80338244->sub++;
            break;
        }
        if (base == 5) {
            if (pad->repeat & 0x20002) {
                lbl_80338244->slot++;
                if (lbl_80338244->slot & 1) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->slot--;
                }
            } else if (pad->repeat & 0x10001) {
                lbl_80338244->slot--;
                if (!(lbl_80338244->slot & 1)) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->slot++;
                }
            } else if (pad->repeat & 0x80008) {
                lbl_80338244->slot -= 2;
                if (!(lbl_80338244->slot & 0x80)) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->slot += 2;
                }
            } else if (pad->repeat & 0x40004) {
                lbl_80338244->slot += 2;
                if (lbl_80338244->slot <= 3) {
                    fn_80129D10(1, 3);
                } else {
                    lbl_80338244->slot -= 2;
                }
            }
        } else if (base == 2) {
            if (pad->repeat & 0x20002) {
                if (lbl_80338244->slot != 2) {
                    lbl_80338244->slot++;
                    if (lbl_80338244->slot > 1) {
                        lbl_80338244->slot = 1;
                    } else {
                        fn_80129D10(1, 3);
                    }
                }
            } else if (pad->repeat & 0x10001) {
                if (lbl_80338244->slot != 2) {
                    lbl_80338244->slot--;
                    if (lbl_80338244->slot & 0x80) {
                        lbl_80338244->slot = 0;
                    } else {
                        fn_80129D10(1, 3);
                    }
                }
            } else if (pad->repeat & 0x80008) {
                if (lbl_80338244->slot == 2) {
                    lbl_80338244->slot = 1;
                    fn_80129D10(1, 3);
                }
            } else if (pad->repeat & 0x40004) {
                if (lbl_80338244->slot != 2) {
                    lbl_80338244->slot = 2;
                    fn_80129D10(1, 3);
                }
            }
        } else {
            if (pad->repeat & 0x20002) {
                lbl_80338244->slot++;
                if (lbl_80338244->slot > 1) {
                    lbl_80338244->slot = 1;
                } else {
                    fn_80129D10(1, 3);
                }
            } else if (pad->repeat & 0x10001) {
                lbl_80338244->slot--;
                if (lbl_80338244->slot & 0x80) {
                    lbl_80338244->slot = 0;
                } else {
                    fn_80129D10(1, 3);
                }
            }
        }
        fn_8011B5E0(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 1.0f, 0xD);
        if (lbl_80338244->slot == 0) {
            if ((GAME_WORDS->flagsD4 & 0x1000) && (lbl_8026E940.held & 0x10)) {
                fn_8011B5E0(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 255.0f, 0xD);
                fn_8011B394(&lbl_80338244->labels[7], 2, lbl_8024AA84[base * 2] - 45.0f);
                fn_8011B394(&lbl_80338244->labels[7], 0, lbl_8024AA84[base * 2 + 1] - 16.0f);
            }
            fn_8011B5E0(&lbl_80338244->labels[3], 255.0f, 128.0f, 255.0f, 255.0f, 0xE);
            fn_8011B5E0(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B394(&lbl_80338244->labels[3], 0, lbl_8024AA84[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[4], 1, lbl_8024AA84[(base + 1) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 1, lbl_8024AA84[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 1, lbl_8024AA84[(base + 3) * 2 + 1]);
        } else if (lbl_80338244->slot == 1) {
            if ((GAME_WORDS->flagsD4 & 0x2000) && (lbl_8026E940.held & 0x10)) {
                fn_8011B5E0(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 255.0f, 0xD);
                fn_8011B394(&lbl_80338244->labels[7], 2, lbl_8024AA84[(base + 1) * 2] - 45.0f);
                fn_8011B394(&lbl_80338244->labels[7], 0, lbl_8024AA84[(base + 1) * 2 + 1] - 16.0f);
            }
            fn_8011B5E0(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[4], 70.0f, 255.0f, 70.0f, 255.0f, 0xE);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B394(&lbl_80338244->labels[3], 1, lbl_8024AA84[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[4], 0, lbl_8024AA84[(base + 1) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 1, lbl_8024AA84[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 1, lbl_8024AA84[(base + 3) * 2 + 1]);
        } else if (lbl_80338244->slot == 2) {
            if ((GAME_WORDS->flagsD4 & 0x4000) && (lbl_8026E940.held & 0x10)) {
                fn_8011B5E0(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 255.0f, 0xD);
                fn_8011B394(&lbl_80338244->labels[7], 2, lbl_8024AA84[(base + 2) * 2] - 45.0f);
                fn_8011B394(&lbl_80338244->labels[7], 0, lbl_8024AA84[(base + 2) * 2 + 1] - 16.0f);
            }
            fn_8011B5E0(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 30.0f, 255.0f, 255.0f, 0xE);
            fn_8011B5E0(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B394(&lbl_80338244->labels[3], 1, lbl_8024AA84[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[4], 1, lbl_8024AA84[(base + 1) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 0, lbl_8024AA84[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 1, lbl_8024AA84[(base + 3) * 2 + 1]);
        } else if (lbl_80338244->slot == 3) {
            if ((GAME_WORDS->flagsD4 & 0x8000) && (lbl_8026E940.held & 0x10)) {
                fn_8011B5E0(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 255.0f, 0xD);
                fn_8011B394(&lbl_80338244->labels[7], 2, lbl_8024AA84[(base + 3) * 2] - 45.0f);
                fn_8011B394(&lbl_80338244->labels[7], 0, lbl_8024AA84[(base + 3) * 2 + 1] - 16.0f);
            }
            fn_8011B5E0(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, 255.0f, 0xF);
            fn_8011B5E0(&lbl_80338244->labels[6], 70.0f, 70.0f, 255.0f, 255.0f, 0xE);
            fn_8011B394(&lbl_80338244->labels[3], 1, lbl_8024AA84[base * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[4], 1, lbl_8024AA84[(base + 1) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[5], 1, lbl_8024AA84[(base + 2) * 2 + 1]);
            fn_8011B394(&lbl_80338244->labels[6], 0, lbl_8024AA84[(base + 3) * 2 + 1]);
        }
        break;
    }
    case 4: {
        s32 slot;

        fn_8011B5E0(&lbl_80338244->labels[7], 255.0f, 255.0f, 30.0f, 1.0f, 0xD);
        lbl_80338244->alpha14 -= 8.0f;
        lbl_80338244->value18 += 1.0f;
        slot = lbl_80338244->slot;
        if (slot == 0) {
            fn_8011B53C(&lbl_80338244->labels[3], 255.0f, 128.0f, 255.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[3], 0, lbl_80338244->value18);
            GAME_WORDS->value15D = 0;
            GAME_WORDS->value160 = 0;
        } else if (slot == 1) {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 70.0f, 255.0f, 70.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[4], 0, lbl_80338244->value18);
            GAME_WORDS->value15D = 6;
            GAME_WORDS->value160 = 6;
        } else if (slot == 2) {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 30.0f, 255.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[5], 0, lbl_80338244->value18);
            GAME_WORDS->value15D = 8;
            GAME_WORDS->value160 = 8;
        } else if (slot == 3) {
            fn_8011B53C(&lbl_80338244->labels[3], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[4], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[5], 128.0f, 128.0f, 128.0f, lbl_80338244->alpha14);
            fn_8011B53C(&lbl_80338244->labels[6], 70.0f, 70.0f, 255.0f, lbl_80338244->alpha14);
            fn_8011B354(&lbl_80338244->labels[6], 0, lbl_80338244->value18);
            GAME_WORDS->value15D = 7;
            GAME_WORDS->value160 = 7;
        }
        if (lbl_80338244->alpha14 <= 0.0f) {
            fn_8011B2FC(&lbl_80338244->labels[3]);
            fn_8011B2FC(&lbl_80338244->labels[4]);
            fn_8011B2FC(&lbl_80338244->labels[5]);
            fn_8011B2FC(&lbl_80338244->labels[6]);
            fn_8011B2FC(&lbl_80338244->labels[7]);
            lbl_80338244->sub++;
        }
        break;
    }
    case 5:
        lbl_80338244->state = 6;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        break;
    }
    if ((lbl_8026E940.pressed & 0x200) && lbl_80338244->state == 0xA && lbl_80338244->sub <= 3) {
        fn_80129D10(1, 1);
        lbl_80338244->state = 5;
        lbl_80338244->sub = 0;
        lbl_80338244->value2 = 0;
        lbl_80338244->alpha14 = 0.0f;
        lbl_80338244->value18 = 0.0f;
        fn_8011B2FC(&lbl_80338244->labels[3]);
        fn_8011B2FC(&lbl_80338244->labels[4]);
        fn_8011B2FC(&lbl_80338244->labels[5]);
        fn_8011B2FC(&lbl_80338244->labels[6]);
        fn_8011B2FC(&lbl_80338244->labels[7]);
        fn_8011B2FC(&lbl_80338244->labels[1]);
        fn_8011B2FC(&lbl_80338244->labels[2]);
        fn_8011B688("LOAD GAME", 0xB2, 0x15E, 0x10, 0.35f, &lbl_80338244->labels[1]);
        fn_8011B688("OPTIONS", 0xB2, 0x186, 0x10, 0.35f, &lbl_80338244->labels[2]);
        fn_8019E94C();
    }
}
