#include "game.h"
#include "game_video.h"
#include "dolphin_vi.h"

#define GAME lbl_803381B0

/* A menu piece (fn_800C5228's object): the fields the CONFIG. screen touches. */
typedef struct {
    u8 pad0[0x44];
    f32 value44;
    u8 pad48[0xA8 - 0x48];
    f32 colorA8; /* colour channels: 255 bright, 80 dim */
    f32 colorAC;
    f32 colorB0;
    f32 valueB4;
    u8 padB8[0x10C - 0xB8];
    u32 value10C;
    u8 pad110[0x224 - 0x110];
    u16 type224; /* which help-text or picture the piece shows */
} MenuPiece;

/* A text label: 15 pieces, cleared by fn_8011B2FC. */
typedef struct {
    MenuPiece *parts[15];
} Label;

/* The title-menu work (see src/game/fn_8019DE58.c), here running the CONFIG. screen. Its rows,
   as shown on screen: 0 KEY CONFIG. TYPE A/B/C,
   1 SOUND STEREO/MONAURAL, 2 RUMBLE ON/OFF, then EXIT (3) and DEFAULT (4) on one line. */
typedef struct {
    u8 state;
    s8 sub;
    u8 value2;
    u8 yesNo3;       /* the progressive-scan prompt's answer: 0 yes, 1 no */
    s8 cursor;
    s8 slot;
    s8 row;          /* the highlighted row, 0-4 as above */
    s8 keyConfig;    /* 0, 1, 2: TYPE A, B, C (in the screen's order) */
    u8 monaural;     /* 1: SOUND MONAURAL; set from OSGetSoundMode() != OS_SOUND_MODE_STEREO */
    u8 rumble;       /* 0 when bit 0x04000000 of lbl_803381B4 is set; which is ON is a guess */
    u8 flagA;
    u8 flagB;
    s32 timerC;      /* a countdown in frames (title mode 13) */
    u8 pad10[0x14 - 0x10];
    f32 alpha14;
    f32 value18;
    f32 value1C;
    u8 pad20[0x3C - 0x20];
    Label background; /* 0x3C */
    Label labels[8];  /* 0x78 */
} Menu;
extern Menu *lbl_80338244;

/* Words of Game this file reads. */
typedef struct {
    u8 pad0[0xD4];
    u32 flagsD4;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define M lbl_80338244

/* Controller input words at lbl_8026E940. */
typedef struct {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
    u8 pad1C[4];
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;

void fn_8011B2FC(Label *label);
void fn_8011B8BC(s32);
void fn_800E0D70(void);
s32 fn_800E0DB8(void);
void fn_800E0C40(void);
s32 fn_800E0C94(void);
s32 OSGetSoundMode(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8019DFFC(void);
void fn_8019E2AC(void);
void fn_8019E5D8(void);
void fn_801A0520(void);
MenuPiece *fn_800C5228(s32 kind, s32 b, GameVec3 *pos, s32 layer);
void TitleConfigShowChoices(Menu *);
void fn_801A3C94(Menu *);
void fn_800E4CEC(s32);
extern GameRenderMode lbl_8022339C; /* progressive */
extern GameRenderMode lbl_80223360; /* interlaced */
extern u8 lbl_8030BE04[];
extern u8 lbl_8030BEA0[];
u32 VIGetDTVStatus(void);
u32 OSGetProgressiveMode(void);
void OSSetProgressiveMode(u32);
void VIConfigure(GameRenderMode *mode);
void GXSetCopyFilter(u8 aa, u8 samples[12][2], u8 filter, u8 coefficients[7]);
void VIFlush(void);
void VISetBlack(int black);
void fn_800E3330(s32);
void fn_8000BF5C(void);
void fn_801A411C(s32);
void fn_801A4044(void);
typedef struct Descriptor {
    s16 count;
    s16 more;  /* nonzero: the next line belongs to the same message */
    u8 *source;
} Descriptor;
extern Descriptor lbl_8024AACC[];   /* the prompt's ten message lines */
extern u8 *lbl_8030BD74[];          /* each line's first glyph image */
extern s8 lbl_8030BD9C[][0x34];     /* each glyph's width */
u16 OSGetFontEncode(void);
u8 *fn_8000C14C(u8 *, u8 *, u8 *);
void DCFlushRange(void *, u32);
void OSLoadFont(void *, void *);
void fn_8000C398(u8 *item);
void GXBegin(int a, int b, int c);

/* The SDK's write-gather FIFO (GXWGFifo, at 0xCC008000; defined in ldscript.tpl). Declared
   as an unsized array, a matching aid: a 2-byte scalar would be addressed as small data. */
typedef union { s8 s8v; s16 s16v; } Pipe;
extern volatile Pipe GXWGFifo[];

static inline void GXPosition3s16(s16 x, s16 y, s16 z) {
    GXWGFifo[0].s16v = x;
    GXWGFifo[0].s16v = y;
    GXWGFifo[0].s16v = z;
}
static inline void GXColor4u8(u8 r, u8 g, u8 b, u8 a) {
    GXWGFifo[0].s8v = r;
    GXWGFifo[0].s8v = g;
    GXWGFifo[0].s8v = b;
    GXWGFifo[0].s8v = a;
}
static inline void GXTexCoord2s16(s16 s, s16 t) {
    GXWGFifo[0].s16v = s;
    GXWGFifo[0].s16v = t;
}
void *memset(void *, int, u32);
void fn_80122738(s32);
void fn_80125E6C(void);
s32 fn_80129D10(s32, s32);

#define CLEAR_LABELS()                      \
    fn_8011B2FC(&M->background);            \
    fn_8011B2FC(&M->labels[0]);             \
    fn_8011B2FC(&M->labels[1]);             \
    fn_8011B2FC(&M->labels[2]);             \
    fn_8011B2FC(&M->labels[3]);             \
    fn_8011B2FC(&M->labels[4]);             \
    fn_8011B2FC(&M->labels[5]);             \
    fn_8011B2FC(&M->labels[6]);             \
    fn_8011B8BC(0);

#define PIECE(l, i, kind, xx, yy, layer)                        \
    pos.x = xx;                                                 \
    pos.y = yy;                                                 \
    M->labels[l].parts[i] = fn_800C5228(kind, 0, &pos, layer);
#define LIT_PIECE(l, i, kind, xx, yy, layer)                    \
    PIECE(l, i, kind, xx, yy, layer)                            \
    M->labels[l].parts[i]->value10C = 0x01050400;               \
    M->labels[l].parts[i]->valueB4 = 1.0f;

/* Leaves a screen of the title-menu work in three steps (its sub-state): clear the labels and
   set the 300-frame countdown; call fn_800E4CEC(6); then choose the work's next state, 3 if
   bit 0x00800000 of the game's flags at 0xA70 is set (clearing it), otherwise 2. */
void fn_801A2458(void)
{
    if (M->sub == 0) {
        CLEAR_LABELS()
        M->timerC = 0x12c;
        M->sub++;
    } else if (M->sub == 1) {
        fn_800E4CEC(6);
        M->sub++;
    } else if (GAME->flagsA70 & 0x800000) {
        GAME->flagsA70 &= ~0x800000;
        M->state = 3;
        M->sub = 0;
        M->value2 = 0;
    } else {
        M->state = 2;
        M->sub = 2;
        M->value2 = 0;
    }
}

/* The CONFIG. screen (title mode 12, OPTIONS > CONFIG.): load its data, build its pieces, run
   the cursor over the rows (key configuration, sound, rumble, EXIT / DEFAULT), write the choices
   into lbl_803381B4 on EXIT (key config TYPE A/B/C in bits 0x40000/0x20000/0x10000, rumble in
   0x04000000) and go back to the title menu. Mode 12 runs every frame the screen is up
   (seen in the running game). */
void TitleConfigScreen(void) {
    GameVec3 pos;
    s32 saved;

    switch (M->sub) {
    case 0:
        CLEAR_LABELS()
        GAME->flagsA80 &= ~0x80000000;
        M->sub++;
        break;
    case 1:
        if (M->value2 == 0) {
            fn_800E0D70();
            M->value2++;
        } else if (fn_800E0DB8() != 0) {
            M->sub = 3;
            M->value2 = 0;
            M->row = 0;
            M->keyConfig = (lbl_803381B4 & 0x40000) ? 0 : (lbl_803381B4 & 0x20000) ? 1 : 2;
            M->monaural = (OSGetSoundMode() == 1) ? 0 : 1;
            M->rumble = (lbl_803381B4 & 0x4000000) == 0;
            fn_800E28FC(0, 0xFF, 0, 0xA, 0);
        }
        break;
    case 2:
        if (M->value2 == 0) {
            CLEAR_LABELS()
            fn_800E0C40();
            M->value2++;
        } else if (fn_800E0C94() != 0) {
            saved = lbl_8026E940.pressed;
            lbl_8026E940.pressed = 0;
            M->state = 3;
            M->sub = 1;
            M->value2 = 0;
            fn_8019DFFC();
            M->background.parts[0]->value44 = 168.0f;
            M->background.parts[2]->valueB4 = 64.0f;
            M->background.parts[3]->valueB4 = 64.0f;
            M->background.parts[4]->valueB4 = 64.0f;
            M->background.parts[5]->valueB4 = 64.0f;
            M->background.parts[1]->valueB4 += 10.0f;
            M->sub = 0;
            M->value2 = 0;
            fn_8019E2AC();
            M->sub = 0;
            M->value2 = 0;
            M->cursor = 2;
            fn_8019E5D8();
            M->state = 8;
            M->sub = 0;
            M->value2 = 0;
            fn_801A0520();
            M->value18 = 512.0f;
            fn_801A0520();
            M->value1C = 300.0f;
            M->value18 = 0.4f;
            M->alpha14 = 220.0f;
            fn_801A0520();
            {
                Menu *m = M;
                m->flagB = 0;
                m->flagA = 0;
                m->rumble = 0;
                m->monaural = 0;
                m->keyConfig = 0;
                m->row = 0;
            }
            lbl_8026E940.pressed = saved;
        }
        break;
    case 3:
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        M->labels[3].parts[0] = fn_800C5228(0x37F, 0, &pos, 0x15);
        PIECE(3, 1, 0x383, 202.0f, 65.0f, 0x14)
        PIECE(3, 2, 0x384, 203.0f, 96.0f, 0x14)
        PIECE(3, 3, 0x385, 318.0f, 65.0f, 0x14)
        PIECE(3, 4, 0x386, 318.0f, 95.0f, 0x14)
        PIECE(4, 0, 0x380, 76.0f, 66.0f, 0x14)
        PIECE(4, 1, 0x381, 76.0f, 97.0f, 0x14)
        PIECE(4, 2, 0x382, 76.0f, 128.0f, 0x14)
        PIECE(4, 3, 0x387, 457.0f, 261.0f, 0x14)
        PIECE(3, 9, 0x38A, 211.0f, 409.0f, 0x10)
        LIT_PIECE(4, 4, 0x38F, 259.0f, 224.0f, 0xE)
        LIT_PIECE(4, 5, 0x390, 203.0f, 62.0f, 0xE)
        LIT_PIECE(4, 6, 0x391, 319.0f, 62.0f, 0xE)
        LIT_PIECE(4, 7, 0x392, 448.0f, 31.0f, 0xE)
        LIT_PIECE(4, 8, 0x393, 448.0f, 70.0f, 0xE)
        PIECE(3, 6, 0x394, 77.0f, 66.0f, 0xF)
        PIECE(3, 7, 0x395, 204.0f, 66.0f, 0xF)
        PIECE(3, 8, 0x396, 319.0f, 65.0f, 0xF)
        TitleConfigShowChoices(M);
        M->sub++;
        break;
    case 4:
        if (lbl_8026E940.pressed & 0x100) {
            if (M->row == 3) {
                if (M->keyConfig == 0) {
                    u32 *flags = &lbl_803381B4;
                    *flags |= 0x40000;
                    *flags &= ~0x30000;
                } else if (M->keyConfig == 1) {
                    u32 *flags = &lbl_803381B4;
                    *flags &= ~0x40000;
                    *flags |= 0x20000;
                    *flags &= ~0x10000;
                } else if (M->keyConfig == 2) {
                    u32 *flags = &lbl_803381B4;
                    *flags &= ~0x60000;
                    *flags |= 0x10000;
                }
                if (M->monaural == 0) {
                    fn_80122738(1);
                } else {
                    fn_80122738(0);
                }
                fn_80125E6C();
                if (M->rumble == 0) {
                    u32 *flags = &lbl_803381B4;
                    *flags |= 0x4000000;
                } else {
                    u32 *flags = &lbl_803381B4;
                    *flags &= ~0x4000000;
                }
                fn_80129D10(1, 4);
                M->sub = 2;
                M->value2 = 0;
            } else if (M->row == 4) {
                M->keyConfig = 0;
                M->monaural = (OSGetSoundMode() == 1) ? 0 : 1;
                M->rumble = 0;
                fn_80129D10(1, 7);
            }
        } else if (lbl_8026E940.pressed & 0x200) {
            if (M->row != 3) {
                fn_80129D10(1, 1);
            }
            M->row = 3;
        } else if (lbl_8026E940.repeat & 0x00020002) {
            if (M->row >= 0 && M->row <= 2) {
                fn_80129D10(1, 3);
                M->row++;
            }
        } else if (lbl_8026E940.repeat & 0x00010001) {
            if (M->row >= 1 && M->row <= 3) {
                fn_80129D10(1, 3);
                M->row--;
            } else if (M->row == 4) {
                fn_80129D10(1, 3);
                M->row = 2;
            }
        } else if (lbl_8026E940.repeat & 0x00080008) {
            if (M->row == 0) {
                if (M->keyConfig >= 1 && M->keyConfig <= 2) {
                    fn_80129D10(1, 3);
                    M->keyConfig--;
                }
            } else if (M->row == 1) {
                if (M->monaural == 1) {
                    fn_80129D10(1, 3);
                    M->monaural = 0;
                }
            } else if (M->row == 2) {
                if (M->rumble == 1) {
                    fn_80129D10(1, 3);
                    M->rumble = 0;
                }
            } else if (M->row == 4) {
                fn_80129D10(1, 3);
                M->row = 3;
            }
        } else if (lbl_8026E940.repeat & 0x00040004) {
            if (M->row == 0) {
                if (M->keyConfig >= 0 && M->keyConfig <= 1) {
                    fn_80129D10(1, 3);
                    M->keyConfig++;
                }
            } else if (M->row == 1) {
                if (M->monaural == 0) {
                    fn_80129D10(1, 3);
                    M->monaural = 1;
                }
            } else if (M->row == 2) {
                if (M->rumble == 0) {
                    fn_80129D10(1, 3);
                    M->rumble = 1;
                }
            } else if (M->row == 3) {
                fn_80129D10(1, 3);
                M->row = 4;
            }
        }
        TitleConfigShowChoices(M);
        break;
    }
}

#define LIT 255.0f
#define DIM 1.0f
#define HALF 120.0f

/* The CONFIG. screen's look, set every frame by TitleConfigScreen: light the highlighted row and show its help text,
   light the chosen option of each setting and move that row's cursor onto it. */
void TitleConfigShowChoices(Menu *m) {
    if (m->row == 0) {
        m->labels[3].parts[9]->type224 = 0x38A;
        m->labels[3].parts[6]->valueB4 = LIT;
        m->labels[3].parts[7]->valueB4 = DIM;
        m->labels[3].parts[8]->valueB4 = DIM;
        m->labels[4].parts[4]->valueB4 = DIM;
        m->labels[4].parts[5]->valueB4 = HALF;
        m->labels[4].parts[6]->valueB4 = HALF;
        m->labels[4].parts[7]->valueB4 = HALF;
        m->labels[4].parts[8]->valueB4 = HALF;
    } else if (m->row == 1) {
        m->labels[3].parts[9]->type224 = 0x38B;
        m->labels[3].parts[6]->valueB4 = DIM;
        m->labels[3].parts[7]->valueB4 = LIT;
        m->labels[3].parts[8]->valueB4 = DIM;
        m->labels[4].parts[4]->valueB4 = HALF;
        m->labels[4].parts[5]->valueB4 = DIM;
        m->labels[4].parts[6]->valueB4 = HALF;
        m->labels[4].parts[7]->valueB4 = HALF;
        m->labels[4].parts[8]->valueB4 = HALF;
    } else if (m->row == 2) {
        m->labels[3].parts[9]->type224 = 0x38C;
        m->labels[3].parts[6]->valueB4 = DIM;
        m->labels[3].parts[7]->valueB4 = DIM;
        m->labels[3].parts[8]->valueB4 = LIT;
        m->labels[4].parts[4]->valueB4 = HALF;
        m->labels[4].parts[5]->valueB4 = HALF;
        m->labels[4].parts[6]->valueB4 = DIM;
        m->labels[4].parts[7]->valueB4 = HALF;
        m->labels[4].parts[8]->valueB4 = HALF;
    } else if (m->row == 3) {
        m->labels[3].parts[9]->type224 = 0x38D;
        m->labels[3].parts[6]->valueB4 = DIM;
        m->labels[3].parts[7]->valueB4 = DIM;
        m->labels[3].parts[8]->valueB4 = DIM;
        m->labels[4].parts[4]->valueB4 = HALF;
        m->labels[4].parts[5]->valueB4 = HALF;
        m->labels[4].parts[6]->valueB4 = HALF;
        m->labels[4].parts[7]->valueB4 = DIM;
        m->labels[4].parts[8]->valueB4 = HALF;
    } else if (m->row == 4) {
        m->labels[3].parts[9]->type224 = 0x38E;
        m->labels[3].parts[6]->valueB4 = DIM;
        m->labels[3].parts[7]->valueB4 = DIM;
        m->labels[3].parts[8]->valueB4 = DIM;
        m->labels[4].parts[4]->valueB4 = HALF;
        m->labels[4].parts[5]->valueB4 = HALF;
        m->labels[4].parts[6]->valueB4 = HALF;
        m->labels[4].parts[7]->valueB4 = HALF;
        m->labels[4].parts[8]->valueB4 = DIM;
    }

    if (m->keyConfig == 0) {
        m->labels[4].parts[0]->valueB4 = LIT;
        m->labels[4].parts[1]->valueB4 = DIM;
        m->labels[4].parts[2]->valueB4 = DIM;
        m->labels[4].parts[3]->type224 = 0x387;
        m->labels[3].parts[6]->value44 = m->labels[4].parts[0]->value44;
    } else if (m->keyConfig == 1) {
        m->labels[4].parts[0]->valueB4 = DIM;
        m->labels[4].parts[1]->valueB4 = LIT;
        m->labels[4].parts[2]->valueB4 = DIM;
        m->labels[4].parts[3]->type224 = 0x388;
        m->labels[3].parts[6]->value44 = m->labels[4].parts[1]->value44;
    } else {
        m->labels[4].parts[0]->valueB4 = DIM;
        m->labels[4].parts[1]->valueB4 = DIM;
        m->labels[4].parts[2]->valueB4 = LIT;
        m->labels[4].parts[3]->type224 = 0x389;
        m->labels[3].parts[6]->value44 = m->labels[4].parts[2]->value44;
    }

    if (m->monaural == 0) {
        m->labels[3].parts[1]->valueB4 = LIT;
        m->labels[3].parts[2]->valueB4 = DIM;
        m->labels[3].parts[7]->value44 = m->labels[3].parts[1]->value44;
    } else {
        m->labels[3].parts[1]->valueB4 = DIM;
        m->labels[3].parts[2]->valueB4 = LIT;
        m->labels[3].parts[7]->value44 = m->labels[3].parts[2]->value44;
    }

    if (m->rumble == 0) {
        m->labels[3].parts[3]->valueB4 = LIT;
        m->labels[3].parts[4]->valueB4 = DIM;
        m->labels[3].parts[8]->value44 = m->labels[3].parts[3]->value44;
    } else {
        m->labels[3].parts[3]->valueB4 = DIM;
        m->labels[3].parts[4]->valueB4 = LIT;
        m->labels[3].parts[8]->value44 = m->labels[3].parts[4]->value44;
    }
}

#define CLEAR_PIECES()                      \
    fn_8011B2FC(&M->background);            \
    fn_8011B2FC(&M->labels[0]);             \
    fn_8011B2FC(&M->labels[1]);             \
    fn_8011B2FC(&M->labels[2]);             \
    fn_8011B2FC(&M->labels[3]);             \
    fn_8011B2FC(&M->labels[4]);             \
    fn_8011B2FC(&M->labels[5]);             \
    fn_8011B2FC(&M->labels[6]);

#define BACK_TO_MENU(r)                     \
    M->row = r;                             \
    M->sub = 3;                             \
    M->value2 = 0;                          \
    fn_800E28FC(0, 0xFF, 0, 0xA, 0);

/* Title mode 13, an OPTIONS sub-screen with three rows: the first two fade out and
   start a movie after a wait (the second only once flag 4 of Game+0xD4 is set), the
   third goes back to the title menu. */
void fn_801A3430(void) {
    GameVec3 pos;
    GameVec3 pos2;
    s32 saved;
    f32 x;
    MenuPiece *piece;

    switch (M->sub) {
    case 0:
        CLEAR_PIECES()
        fn_8011B8BC(0);
        M->row = 0;
        M->sub++;
        break;
    case 1:
        if (M->value2 == 0) {
            fn_800E0D70();
            M->value2++;
        } else if (fn_800E0DB8() != 0) {
            M->sub = 3;
            M->value2 = 0;
            fn_800E28FC(0, 0xFF, 0, 0xA, 0);
        }
        break;
    case 2:
        if (M->value2 == 0) {
            CLEAR_PIECES()
            fn_8011B8BC(0);
            fn_800E0C40();
            M->value2++;
        } else if (fn_800E0C94() != 0) {
            saved = lbl_8026E940.pressed;
            lbl_8026E940.pressed = 0;
            M->state = 3;
            M->sub = 1;
            M->value2 = 0;
            fn_8019DFFC();
            M->background.parts[0]->value44 = 168.0f;
            M->background.parts[2]->valueB4 = 64.0f;
            M->background.parts[3]->valueB4 = 64.0f;
            M->background.parts[4]->valueB4 = 64.0f;
            M->background.parts[5]->valueB4 = 64.0f;
            M->background.parts[1]->valueB4 += 10.0f;
            M->sub = 0;
            M->value2 = 0;
            fn_8019E2AC();
            M->sub = 0;
            M->value2 = 0;
            M->cursor = 2;
            fn_8019E5D8();
            M->state = 8;
            M->sub = 0;
            M->value2 = 0;
            fn_801A0520();
            M->value18 = 512.0f;
            fn_801A0520();
            M->value1C = 300.0f;
            M->value18 = 0.4f;
            M->alpha14 = 220.0f;
            fn_801A0520();
            M->slot = 1;
            {
                Menu *m = M;
                m->flagB = 0;
                m->flagA = 0;
                m->rumble = 0;
                m->monaural = 0;
                m->keyConfig = 0;
                m->row = 0;
            }
            lbl_8026E940.pressed = saved;
        }
        break;
    case 3:
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        M->labels[3].parts[0] = fn_800C5228(0x39C, 0, &pos, 0x15);
        x = 258.0f;
        pos.x = x;
        pos.y = 149.0f;
        M->labels[3].parts[1] = fn_800C5228(0x39D, 0, &pos, 0x14);
        pos.x = x;
        pos.y = 303.0f;
        M->labels[3].parts[2] = fn_800C5228(0x39E, 0, &pos, 0x14);
        pos.x = 449.0f;
        pos.y = 408.0f;
        M->labels[3].parts[3] = fn_800C5228(0x3A0, 0, &pos, 0x14);
        M->sub++;
        fn_801A3C94(M);
        break;
    case 4:
        if (lbl_8026E940.pressed & 0x100) {
            if (M->row == 0) {
                fn_80129D10(1, 0x17);
                fn_800E28FC(0, 0, 0xFF, 0xF, 0);
                {
                    Menu *m = M;
                    m->timerC = 60;
                    m->sub = 7;
                }
            } else if (M->row == 1) {
                if (GAME_WORDS->flagsD4 & 4) {
                    fn_80129D10(1, 0x17);
                    fn_800E28FC(0, 0, 0xFF, 0xF, 0);
                    {
                        Menu *m = M;
                        m->timerC = 60;
                        m->sub = 6;
                    }
                } else {
                    fn_80129D10(1, 1);
                }
            } else if (M->row == 2) {
                fn_80129D10(1, 4);
                M->sub = 2;
                M->value2 = 0;
            }
        } else if (lbl_8026E940.pressed & 0x200) {
            if (M->row != 2) {
                fn_80129D10(1, 1);
            }
            M->row = 2;
        } else if (lbl_8026E940.repeat & 0x00080008) {
            if (M->row != 0) {
                fn_80129D10(1, 3);
                M->row--;
            }
        } else if (lbl_8026E940.repeat & 0x00040004) {
            if (M->row != 2) {
                fn_80129D10(1, 3);
                M->row++;
            }
        }
        fn_801A3C94(M);
        break;
    case 5:
        if (--M->timerC < 0) {
            fn_801A3C94(M);
            fn_800E4CEC(0);
            CLEAR_PIECES()
            BACK_TO_MENU(0)
        }
        break;
    case 6:
        if (--M->timerC < 0) {
            fn_801A3C94(M);
            fn_800E4CEC(2);
            CLEAR_PIECES()
            BACK_TO_MENU(1)
        }
        break;
    case 7:
        if (--M->timerC < 0) {
            fn_8011B2FC(&M->labels[3]);
            fn_800E28FC(0, 0xFF, 0, 0xA, 0);
            pos2.x = 256.0f;
            pos2.y = 224.0f;
            piece = fn_800C5228(0x3F5, 0, &pos2, 0x14);
            {
                Menu *m = M;
                m->labels[3].parts[4] = piece;
                m->timerC = 240;
                m->sub = 8;
            }
        }
        break;
    case 8:
        M->timerC--;
        if (M->timerC < 0) {
            fn_800E4CEC(0);
            CLEAR_PIECES()
            BACK_TO_MENU(0)
        }
        break;
    }
}

#define COLOR(p, v)          \
    (p)->colorA8 = v;        \
    (p)->colorAC = v;        \
    (p)->colorB0 = v;

/* Title mode 13's look each frame: the second choice's picture (locked or not), the
   highlighted choice bright and the other dim, and the help text for the row. */
void fn_801A3C94(Menu *m) {
    if (GAME_WORDS->flagsD4 & 4) {
        m->labels[3].parts[2]->type224 = 0x39F;
    } else {
        m->labels[3].parts[2]->type224 = 0x39E;
    }
    if (m->row == 0) {
        COLOR(m->labels[3].parts[1], 255.0f)
        COLOR(m->labels[3].parts[2], 80.0f)
        m->labels[3].parts[3]->type224 = 0x3A0;
    } else if (m->row == 1) {
        COLOR(m->labels[3].parts[1], 80.0f)
        COLOR(m->labels[3].parts[2], 255.0f)
        m->labels[3].parts[3]->type224 = 0x3A0;
    } else if (m->row == 2) {
        COLOR(m->labels[3].parts[1], 80.0f)
        COLOR(m->labels[3].parts[2], 80.0f)
        m->labels[3].parts[3]->type224 = 0x3A1;
    }
}

/* The progressive-scan prompt at boot. Returns 1 when there is nothing (more) to ask: no
   component cable, the question already answered, or the prompt finished. Otherwise asks
   yes/no for up to 900 frames and switches the video mode to the answer. */
s32 fn_801A3D84(void) {
    u32 *flags;
    GameRenderMode *mode;

    switch ((s8)M->value2) {
    case 0:
        flags = &lbl_803381B4;
        if (!(lbl_803381B4 & 0x8000) && VIGetDTVStatus() != 0) {
            if (lbl_8026E940.held & 0x200) {
                *flags |= 0x4000;
            }
            if (OSGetProgressiveMode() != 0 || (*flags & 0x4000)) {
                goto ask;
            }
        }
        return 1;
    ask: {
            u32 *f = &lbl_803381B4;
            *f &= ~0x4000;
            M->timerC = 900;
            M->value2++;
        }
        break;
    case 1:
        fn_801A4044();
        memset(lbl_8030BE04, 0x18, 0x34);
        memset(lbl_8030BEA0, 0x18, 0x34);
        M->value2++;
        /* fall through */
    case 2:
        if (lbl_8026E940.pressed & 0x00020002) {
            if (M->yesNo3 != 1) {
                M->yesNo3++;
            }
        } else if (lbl_8026E940.pressed & 0x00010001) {
            if (M->yesNo3 != 0) {
                M->yesNo3--;
            }
        }
        if ((lbl_8026E940.pressed & 0x100) || --M->timerC < 0) {
            VISetBlack(1);
            M->value2++;
        }
        fn_8000BF5C();
        if (M->yesNo3 == 0) {
            fn_801A411C(0);
        } else {
            fn_801A411C(3);
        }
        break;
    case 3:
        if (M->yesNo3 == 0) {
            mode = &lbl_8022339C;
            OSSetProgressiveMode(1);
        } else {
            mode = &lbl_80223360;
            OSSetProgressiveMode(0);
        }
        VIConfigure(mode);
        GXSetCopyFilter(mode->antialiasing, mode->samplePattern, 1, mode->verticalFilter);
        VIFlush();
        {
            u32 *f = &lbl_803381B4;
            *f |= 0x8000;
        }
        VIWaitForRetrace();
        VIWaitForRetrace();
        fn_800E3330(100);
        VISetBlack(0);
        M->value2++;
        break;
    case 4:
        fn_8000BF5C();
        if (M->yesNo3 == 0) {
            fn_801A411C(6);
        } else {
            fn_801A411C(8);
        }
        if (lbl_8026E940.pressed & 0x100) {
            M->value2++;
        }
        break;
    case 5:
        {
            Menu *m = M;
            m->yesNo3 = 0;
            m->value2 = 0;
        }
        return 1;
    }
    return 0;
}

/* Renders the progressive-scan prompt's ten message lines into glyph images at 0x808D0000,
   keeping each line's first image and each glyph's width. */
void fn_801A4044(void) {
    u8 *dst = (u8 *)0x808D0000;
    Descriptor *d;
    u32 i;
    u8 scratch[4];

    OSGetFontEncode();
    OSLoadFont((void *)0x80AD0000, (void *)0x80B60F00);
    d = lbl_8024AACC;
    for (i = 0; i <= 9; d++, i++) {
        u8 *src = d->source;
        s32 j;
        lbl_8030BD74[i] = dst;
        for (j = 0; j < d->count; j++) {
            src = fn_8000C14C(src, dst, scratch);
            DCFlushRange(dst, 0x120);
            dst += 0x120;
            lbl_8030BD9C[i][j] = scratch[3];
        }
    }
}

/* The progressive-scan prompt's message text, referenced from its line table lbl_8024AACC
   (still assembly data). The original pools them here, between the pools of fn_801A3C94
   and fn_801A411C, so they are defined in this unit under their dtk names. */
const char lbl_8020DB64[] __attribute__((section(".rodata"))) = "Progressive scan mode has been turned off.";
const char lbl_8020DB90[] __attribute__((section(".rodata"))) = "Press A BUTTON.";
const char lbl_8020DBA0[] __attribute__((section(".rodata"))) = "Progressive scan mode has been turned on.";
const char lbl_8020DBCC[] __attribute__((section(".rodata"))) = "  Yes  [No]";
const char lbl_8020DBD8[] __attribute__((section(".rodata"))) = " [Yes]  No ";
const char lbl_8020DBE4[] __attribute__((section(".rodata"))) = "scan mode ?";
const char lbl_8020DBF0[] __attribute__((section(".rodata"))) = "Would you like to display in progressive";

#define VERTEX(px, py, s, t)    \
    GXPosition3s16(px, py, 0);  \
    GXColor4u8(0xFF, 0xFF, 0xFF, 0xFF); \
    GXTexCoord2s16(s, t);

/* Draws the prompt's message lines from `base` on, one textured quad per glyph, each
   line 24 pixels below the last, advancing by 5/6 of each glyph's width. */
void fn_801A411C(s32 base) {
    s16 i = 0;
    Descriptor *d;

    do {
        s32 m = base + i;
        s16 y = i * 0x18 + 200;
        s16 x = 30;
        u8 *item = lbl_8030BD74[m];
        s32 j;
        d = &lbl_8024AACC[m];
        for (j = 0; j < d->count; j++) {
            s16 right, bottom;
            fn_8000C398(item);
            item += 0x120;
            GXBegin(0x80, 0, 4);
            right = x + 0x14;
            bottom = y + 0x18;
            VERTEX(x, y, 0, 0)
            VERTEX(right, y, 0x18, 0)
            VERTEX(right, bottom, 0x18, 0x18)
            VERTEX(x, bottom, 0, 0x18)
            x = (f32)x + (f32)lbl_8030BD9C[m][j] * 0.8333333f;
        }
        i++;
    } while (d->more != 0);
}
