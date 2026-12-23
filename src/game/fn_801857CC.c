/* The episode-end menu: the "SAVE / NEXT EPISODE" screen, the game-over "power up and go
   on" screen, the difficulty select and the pause/clear screens around them, with their
   background sprites, cursor and camera moves. One source file: the functions share the
   constant pool 0x8020C9F8..0x8020CC98, and those of the menu the work at lbl_8030BAE0. */
#include "game.h"

#define PI 3.14159274f
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define U16AT(p, o) (*(u16 *)((u8 *)(p) + (o)))
/* The mode flags, through their address: the original keeps the address in a register for
   read-modify-write accesses. */
#define FLAGS (*(volatile u32 *)&lbl_803381B4)

/* A text label: the pieces fn_8011B688 creates, NULL-terminated. */
typedef struct {
    void *parts[15];
} Label;

/* The episode-end menu work: eleven labels. labels[1] holds the background sprites and
   labels[5].parts[0] the cursor sprite. */
typedef struct {
    Label labels[11];
} EndMenu;
extern EndMenu lbl_8030BAE0;
#define MENU lbl_8030BAE0

/* The menu's sprites (GameWorldObject-like). */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0xA8 - 0x9C];
    f32 valueA8;
    f32 valueAC;
    f32 valueB0;
    u8 padB4[0xD0 - 0xB4];
    u32 flagsD0;
    u8 padD4[0x10B - 0xD4];
    u8 order10B;
    u32 value10C;
    u8 pad110[0x222 - 0x110];
    u16 type222;
    u8 pad224[0x24D - 0x224];
    u8 value24D;
} MenuPiece;

/* The menu controllers' own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 sub92;
    u8 pad93[0xA0 - 0x93];
    s16 countA0;
    u8 padA2[2];
    f32 fadeA4;
    f32 valueA8;
    f32 valueAC;
    u8 padB0[4];
    GameVec3 stepB4;
    u8 padC0[0xD8 - 0xC0];
    GameEntity *objD8;
    GameEntity *objDC;
} MenuCtl;

/* The controller of the last two functions, with the objects fn_801885E8 creates. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xD8 - 0x91];
    GameEntity *objsD8[10];
} ObjectCtl;

/* The camera target block Game+0x18 points at. */
typedef struct {
    u8 pad0[4];
    GameVec3 position;
    u8 pad10[8];
    f32 value18;
} CamTarget;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x18];
    CamTarget *camera18;
    u8 pad1C[0xD4 - 0x1C];
    u32 flagsD4;
    u8 padD8[0xE0 - 0xD8];
    u16 valueE0;
    u16 valueE2;
    u8 padE4[0xF1 - 0xE4];
    u8 difficultyF1;
    u8 padF2[0x15A - 0xF2];
    s8 stage15A;
    u8 value15B;
    u8 pad15C;
    u8 value15D;
    u8 pad15E[0x160 - 0x15E];
    s8 value160;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* The block at player+0xCC the intro reads. */
typedef struct {
    u8 pad0[0x28];
    f32 value28;
} PlayerParams;

/* Player fields the background setup writes. */
typedef struct {
    u8 pad0[0xFBC];
    void *sprites[3];       /* 0xFBC */
    u8 padFC8[4];
    void *sprites2[3];      /* 0xFCC */
    u8 padFD8[0x28A8 - 0xFD8];
    f32 value28A8;
    u16 value28AC;
} PlayerWords;
#define PW(e) ((PlayerWords *)(e))

/* Controller input words at lbl_8026E940 (pad 0) and lbl_8026E9F8 (pad 1). */
typedef struct {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
    u8 pad1C[4];
    u32 repeat;
} PadState;
extern PadState lbl_8026E940;
typedef struct {
    u8 pad0[5];
    u8 triggerRight;
    u8 pad6[0x18 - 0x6];
    u32 pressed;
    u32 released;
} PadInfo;
extern PadInfo lbl_8026E9F8;
extern u32 lbl_8026EA10[];

extern GameEntity lbl_802C6280;
extern s32 lbl_80249374[];
extern volatile s32 lbl_8033823C;
extern void (*lbl_80249360[])(GameEntity *);
extern void (*lbl_8024939C[])(GameEntity *);
extern void (*lbl_802493A4[])(GameEntity *);

void fn_8011B688(const char *text, s32 x, s32 y, s32 kind, f32 scale, Label *label);
void fn_8011B53C(Label *label, f32 r, f32 g, f32 b, f32 a);
void fn_8011B394(Label *label, s32 a, f32 value);
void fn_8011B354(Label *label, s32 a, f32 value);
void fn_8011B2FC(Label *label);
MenuPiece *fn_800C5228(s32 id, s32 a, GameVec3 *pos, s32 kind);
MenuPiece *fn_801877B0(int mode, f32 x, f32 y, f32 value);
void fn_800C4AE4(MenuPiece *o, u16 a, int b);
s32 fn_80129D10(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_80119B30(void);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8019CF9C(void *);
void fn_8019CAC0(void *);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8011A15C(void);
void fn_8011A244(void);
void fn_8011A328(void);
s32 fn_8011828C(void);
void fn_8010EC3C(MenuPiece *, s32);
void fn_8011F584(GameEntity *);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
GameEntity *fn_800F47C8(int a, int b, int c, f32 x, f32 y, int d, f32 z, int e, f32 w, int f, u8 group);
GameEntity *fn_8019D610(u32, int);
void fn_8018A344(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800EA618(void *, GameEntity *, int);
void fn_8018A634(GameEntity *, s32);
void fn_80187638(void);
void fn_8018804C(void);


void fn_801857CC(GameEntity *e) {
    lbl_80249360[e->kind90](e);
}

/* Episode end: decide which menu runs. */
void fn_80185804(MenuCtl *e) {
    u32 flags;
    u32 newf;
    s32 kind;
    lbl_803381B0->flagsA98 &= ~0x8000;
    lbl_803381B0->flagsA80 |= 0x036D8000;
    memset(&MENU, 0, sizeof(EndMenu));
    lbl_803381B0->flagsA70 |= 0x08000000;
    flags = FLAGS;
    newf = flags & ~0x80000;
    FLAGS = newf;
    if (U16AT(lbl_803381B0, 0x15A) == 4) {
        kind = 3;
    } else {
        if (GAME_WORDS->value15B == 0 || U16AT(lbl_803381B0, 0x15A) == 0x501) { FLAGS = newf | 0x80000; e->state90 = 1; return; }
        kind = (flags & 0x100000) ? 2 : 4;
    }
    e->state90 = kind;
}

/* Stage clear: save / next episode, then the power-up screen. */
void fn_801858D0(MenuCtl *e) {
    GameVec3 pos2;
    GameVec3 pos;
    GameEntity *a = e->objD8;
    GameEntity *b = e->objDC;
    MenuPiece *piece;
    s32 id;
    Label *labels;
    u32 *fp;

    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        id = lbl_80249374[GAME_WORDS->stage15A];
        fp = (u32 *)&lbl_803381B4;
        if (!(*fp & 0x100000)) {
            piece = fn_800C5228(id, 0, &pos, 0x14);
            labels = MENU.labels;
            labels[1].parts[0] = piece;
            fn_80187638();
        }
        if (*fp & 0x100000) {
            e->objD8 = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, 0.0f, 0xFF, 0.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            e->objDC = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, PI, 0xFF, 1.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            U32AT(e->objD8, 0x2C4) &= ~0x40000;
            U32AT(e->objDC, 0x2C4) &= ~0x40000;
            e->state91 = 10;
            goto state10;
        }
        fn_8011A15C();
        pos2.x = 340.0f;
        pos2.y = 280.0f;
        pos2.z = 0.0f;
        fn_8011B688("SAVE", 0x5A, 0x12C, 0x10, 0.4f, &labels[2]);
        fn_8011B688("NEXT EPISODE", 0xDC, 0x12C, 0x10, 0.4f, &labels[3]);
        piece = fn_800C5228(0x33B, 0, &pos2, 0x13);
        labels[5].parts[0] = piece;
        piece->value10C = 0x1040100;
        fn_8011B53C(&labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
        e->valueAC = 1.0f;
        e->state91++;
    case 1:
        if (lbl_8026E940.pressed & 0x20002) {
            e->sub92++;
            if (e->sub92 > 1) {
                e->sub92 = 1;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x10001) {
            if (e->sub92 != 0) {
                e->sub92--;
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x200) {
            fn_80129D10(1, 1);
            e->sub92 = 1;
        } else if (lbl_8026E940.pressed & 0x100) {
            if (e->sub92 == 0) {
                fn_80129D10(1, 0xB);
            } else {
                fn_80129D10(1, 0xD);
            }
            e->state91++;
        }
        if (e->sub92 == 0) {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B394(&MENU.labels[2], 0, 300.0f);
            fn_8011B394(&MENU.labels[3], 1, 300.0f);
        } else {
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 300.0f);
            fn_8011B394(&MENU.labels[3], 0, 300.0f);
            e->valueAC += 4.0f;
            if (e->valueAC > 253.0f) {
                e->valueAC = 1.0f;
            }
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 254.0f - e->valueAC);
            fn_8011B354(&MENU.labels[5], 0, e->valueAC / 511.0f + 1.0f);
        }
        break;
    case 2:
        if (e->sub92 == 0) {
            fn_80119B30();
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(e);
        } else {
            fn_8019CAC0(MENU.labels[5].parts[0]);
            e->objD8 = fn_8009F3C4(-1, 0x16B707, 0xC6, 0, 0.0f, 0xFF, 0.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            piece = (MenuPiece *)fn_8009F3C4(-1, 0x16B707, 0xC6, 0, PI, 0xFF, 1.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            e->sub92 = 0;
            e->objDC = (GameEntity *)piece;
            e->state91++;
            lbl_803381B0->flagsA98 |= 0x80000000;
        }
        break;
    case 3:
        if (a->state91 == 2 && b->state91 == 2) {
            U32AT(a, 0x2C4) &= ~0x40000;
            U32AT(b, 0x2C4) &= ~0x40000;
            fn_8011B2FC(&MENU.labels[2]);
            fn_8011B2FC(&MENU.labels[3]);
            {
                Label *l = MENU.labels;

                fn_8019CAC0(l[1].parts[0]);
                fn_8019CAC0(l[1].parts[1]);
                fn_8019CAC0(l[1].parts[2]);
                fn_8019CAC0(l[1].parts[3]);
                fn_8019CAC0(l[1].parts[4]);
                fn_8019CAC0(l[1].parts[5]);
                fn_8019CAC0(l[1].parts[6]);
                fn_8019CAC0(l[1].parts[7]);
                fn_8019CAC0(l[1].parts[8]);
                fn_8019CAC0(l[5].parts[0]);
            }
            FLAGS |= 0x100000;
            lbl_803381B0->flagsA98 |= 0x04000000;
            e->valueA8 = 60.0f;
            e->state91++;
        }
        break;
    case 4:
        e->valueA8 -= 1.0f;
        if (e->valueA8 <= 0.0f) {
            e->state91++;
        }
        break;
    case 5:
        fn_800E28FC(0, 0, 0xFF, 0x3C, 0);
        e->state91++;
    case 6:
        if (fn_800E2A20(0) != 0) {
            lbl_803381B0->flagsA98 &= ~0x04000000;
            e->valueA8 = 120.0f;
            e->state91++;
        }
        break;
    case 7:
        e->valueA8 -= 1.0f;
        if (e->valueA8 <= 0.0f || (lbl_8026E940.pressed & 0x110)) {
            fn_800E28FC(0, 0xFF, 0, 0x1E, 0);
            e->state91++;
        }
        break;
    case 8:
        if (fn_800E2A20(0) != 0) {
            e->state91++;
        }
        break;
    case 9:
        e->state91++;
        break;
    case 10:
    state10:
        fn_8018804C();
        pos = (GameVec3){380.0f, 285.0f, 0.0f};
        piece = fn_800C5228(0x33B, 0, &pos, 0x13);
        {
            Label *l = MENU.labels;

            l[5].parts[0] = piece;
            piece->value10C = 0x1040100;
            fn_8011B53C(&l[5], 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B688("POWER UP", 0x46, 0x12C, 0x10, 0.4f, &l[2]);
            fn_8011B688("PLAY!", 0x140, 0x12C, 0x10, 0.4f, &l[3]);
        }
        e->valueA8 = 5.0f;
        e->valueAC = 1.0f;
        e->state91++;
    case 11:
        fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, e->valueAC);
        fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, e->valueAC);
        fn_8011B354(&MENU.labels[2], 0, e->valueA8);
        fn_8011B354(&MENU.labels[3], 0, e->valueA8);
        e->valueA8 -= 0.15f;
        if (e->valueA8 < 0.4f) {
            e->valueA8 = 0.4f;
        }
        e->valueAC += 4.0f;
        if (e->valueAC > 200.0f) {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            e->valueAC = 1.0f;
            e->state91++;
        }
    case 12:
        if (lbl_8026E940.pressed & 0x20002) {
            e->sub92++;
            if (e->sub92 > 1) {
                e->sub92 = 1;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x10001) {
            if (e->sub92 != 0) {
                e->sub92--;
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x200) {
            fn_80129D10(1, 1);
            e->sub92 = 1;
        } else if (e->state91 == 0xC && (lbl_8026E940.pressed & 0x100)) {
            if (e->sub92 == 1) {
                fn_80129D10(1, 0xF);
                if (GAME_WORDS->stage15A & 1) {
                    fn_80129D10(1, 0x13);
                } else {
                    fn_80129D10(1, 0x11);
                }
            } else {
                fn_80129D10(1, 0xB);
            }
            e->state91++;
        }
        e->valueA8 -= 0.15f;
        if (e->valueA8 < 0.4f) {
            e->valueA8 = 0.4f;
        }
        if (e->sub92 == 0) {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B394(&MENU.labels[2], 0, 300.0f);
            fn_8011B394(&MENU.labels[3], 1, 300.0f);
        } else {
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 300.0f);
            fn_8011B394(&MENU.labels[3], 0, 300.0f);
            e->valueAC += 4.0f;
            if (e->valueAC > 253.0f) {
                e->valueAC = 1.0f;
            }
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 254.0f - e->valueAC);
            fn_8011B354(&MENU.labels[5], 0, e->valueAC / 511.0f + 0.7f);
        }
        break;
    case 13:
        fn_800E28FC(0, 0, 0xFF, 0x4B, 0);
        if (e->sub92 == 1) {
            a->state91 = 1;
            b->state91 = 1;
        }
        e->state91++;
        break;
    case 14:
        if (fn_800E2A20(0) != 0) {
            fn_8011B2FC(&MENU.labels[2]);
            fn_8011B2FC(&MENU.labels[3]);
            fn_8019CAC0(MENU.labels[5].parts[0]);
            e->state91++;
        }
        break;
    case 15:
        if (e->sub92 == 0) {
            e->state91++;
            e->sub92 = 0;
            fn_8018A220(8, 1, 0, 0.0f, 0.0f, 0.0f);
        } else {
            FLAGS &= ~0x100000;
            fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
        }
        fn_8019CF9C(e);
        break;
    }
}

/* Game over: power up and go on. */
void fn_8018657C(MenuCtl *e) {
    GameVec3 pos;
    MenuPiece *piece;

    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        MENU.labels[1].parts[0] = fn_800C5228(0x33C, 0, &pos, 0x14);
        fn_80187638();
        fn_8018804C();
        e->state91++;
    case 1:
        fn_8011A244();
        pos.x = 350.0f;
        pos.y = 340.0f;
        pos.z = 0.0f;
        fn_8011B688("POWER UP", 0x32, 0x12C, 0x10, 0.4f, &MENU.labels[2]);
        if (GAME_WORDS->value160 == 0) {
            fn_8011B688("JOE MUST GO ON", 0xB4, 0x168, 0x10, 0.4f, &MENU.labels[3]);
        } else {
            fn_8011B688("YOU MUST GO ON", 0xB4, 0x168, 0x10, 0.4f, &MENU.labels[3]);
        }
        piece = fn_800C5228(0x33B, 0, &pos, 0x13);
        {
            Label *l = MENU.labels;

            l[5].parts[0] = piece;
            piece->value10C = 0x1040100;
            fn_8011B53C(&l[5], 255.0f, 255.0f, 255.0f, 1.0f);
        }
        e->valueAC = 1.0f;
        e->state91++;
    case 2:
        if (lbl_8026E940.pressed & 0x60006) {
            e->sub92++;
            if (e->sub92 > 1) {
                e->sub92 = 1;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x90009) {
            if (e->sub92 != 0) {
                e->sub92--;
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x200) {
            fn_80129D10(1, 1);
            e->sub92 = 1;
        } else if (lbl_8026E940.pressed & 0x100) {
            e->fadeA4 = 255.0f;
            e->valueA8 = 0.0f;
            if (e->sub92 == 1) {
                fn_80129D10(1, 0xF);
                fn_80129D10(1, 0x15);
            } else {
                fn_80129D10(1, 0xB);
            }
            fn_800E28FC(0, 0, 0xFF, 0x1E, 0);
            e->state91++;
        }
        if (e->sub92 == 0) {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 0, 300.0f);
            fn_8011B394(&MENU.labels[3], 1, 360.0f);
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
        } else {
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 300.0f);
            fn_8011B394(&MENU.labels[3], 0, 360.0f);
            e->valueAC += 4.0f;
            if (e->valueAC > 253.0f) {
                e->valueAC = 1.0f;
            }
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 254.0f - e->valueAC);
            fn_8011B354(&MENU.labels[5], 0, e->valueAC / 511.0f + 1.0f);
        }
        break;
    case 3:
        if (fn_800E2A20(0) != 0) {
            fn_8011B2FC(&MENU.labels[2]);
            fn_8011B2FC(&MENU.labels[3]);
            fn_8019CAC0(MENU.labels[5].parts[0]);
            e->state91++;
        }
        break;
    case 4:
        if (e->sub92 == 0) {
            fn_8018A220(8, 1, 0, 0.0f, 0.0f, 0.0f);
        } else {
            if (e->sub92 == 1) {
                FLAGS &= ~0x100000;
                fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
            }
            fn_8019CF9C(e);
        }
        break;
    }
}

/* Episode clear: save / go on, then the difficulty select. */
void fn_80186AE0(MenuCtl *e) {
    GameVec3 pos;
    GameEntity *a = e->objD8;
    GameEntity *b = e->objDC;
    MenuPiece *piece;
    s8 prev;
    GameWords *game;

    switch (e->state91) {
    case 0:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        if (lbl_803381B4 & 0x100000) {
            e->objD8 = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, 0.0f, 0xFF, 0.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            e->objDC = fn_8009F3C4(-1, 0x16B707, 0xC6, 1, PI, 0xFF, 1.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            game = GAME_WORDS;
            U32AT(e->objD8, 0x2C4) &= ~0x40000;
            U32AT(e->objDC, 0x2C4) &= ~0x40000;
            if (game->difficultyF1 == 0) {
                e->state91 = 7;
            } else {
                e->state91 = 4;
            }
            goto state4;
        }
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        piece = fn_800C5228(0x33C, 0, &pos, 0x14);
        {
            Label *l = MENU.labels;

            l[1].parts[0] = piece;
            fn_80187638();
            pos.x = 350.0f;
            pos.y = 340.0f;
            pos.z = 0.0f;
            fn_8011B688("SAVE", 0x32, 0x12C, 0x10, 0.4f, &l[2]);
            if (GAME_WORDS->value160 == 0) {
                fn_8011B688("JOE MUST GO ON", 0xB4, 0x168, 0x10, 0.4f, &l[3]);
            } else {
                fn_8011B688("YOU MUST GO ON", 0xB4, 0x168, 0x10, 0.4f, &l[3]);
            }
        }
        piece = fn_800C5228(0x33B, 0, &pos, 0x13);
        {
            Label *l = MENU.labels;

            l[5].parts[0] = piece;
            piece->value10C = 0x1040100;
            fn_8011B53C(&l[5], 255.0f, 255.0f, 255.0f, 1.0f);
        }
        e->valueAC = 1.0f;
        e->state91++;
        break;
    case 1:
        if (lbl_8026E940.pressed & 0x20002) {
            e->sub92++;
            if (e->sub92 > 1) {
                e->sub92 = 1;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x10001) {
            if (e->sub92 != 0) {
                e->sub92--;
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x200) {
            fn_80129D10(1, 1);
            e->sub92 = 1;
        } else if (lbl_8026E940.pressed & 0x100) {
            if (e->sub92 == 0) {
                fn_80129D10(1, 0xB);
            } else {
                fn_80129D10(1, 0xD);
            }
            e->state91++;
        }
        if (e->sub92 == 0) {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
            fn_8011B394(&MENU.labels[2], 0, 300.0f);
            fn_8011B394(&MENU.labels[3], 1, 360.0f);
        } else {
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 300.0f);
            fn_8011B394(&MENU.labels[3], 0, 360.0f);
            e->valueAC += 4.0f;
            if (e->valueAC > 253.0f) {
                e->valueAC = 1.0f;
            }
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 254.0f - e->valueAC);
            fn_8011B354(&MENU.labels[5], 0, e->valueAC / 511.0f + 1.0f);
        }
        break;
    case 2:
        if (e->sub92 == 0) {
            fn_80119B30();
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
            fn_8019CF9C(e);
        } else {
            fn_8019CAC0(MENU.labels[5].parts[0]);
            e->objD8 = fn_8009F3C4(-1, 0x16B707, 0xC6, 0, 0.0f, 0xFF, 0.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            piece = (MenuPiece *)fn_8009F3C4(-1, 0x16B707, 0xC6, 0, PI, 0xFF, 1.0f, 0.0f, 30000.0f, 0x202, 0xFF, 0);
            e->sub92 = 0;
            e->objDC = (GameEntity *)piece;
            e->state91++;
        }
        break;
    case 3:
        if (a->state91 == 2 && b->state91 == 2) {
            U32AT(a, 0x2C4) &= ~0x40000;
            U32AT(b, 0x2C4) &= ~0x40000;
            fn_8011B2FC(&MENU.labels[2]);
            fn_8011B2FC(&MENU.labels[3]);
            {
                Label *l = MENU.labels;

                fn_8019CAC0(l[1].parts[0]);
                fn_8019CAC0(l[1].parts[1]);
                fn_8019CAC0(l[1].parts[2]);
                fn_8019CAC0(l[1].parts[3]);
                fn_8019CAC0(l[1].parts[4]);
                fn_8019CAC0(l[1].parts[5]);
                fn_8019CAC0(l[1].parts[6]);
                fn_8019CAC0(l[1].parts[7]);
                fn_8019CAC0(l[1].parts[8]);
                fn_8019CAC0(l[5].parts[0]);
            }
            if (GAME_WORDS->difficultyF1 == 0) {
                e->state91 = 7;
            } else {
                e->state91++;
            }
        }
        break;
    case 4:
    state4:
        fn_8011B688("SELECT DIFFICULTY", 0x6E, 0x50, 0x10, 0.3f, NULL);
        piece = fn_801877B0(1, 244.0f, 144.0f, 0.35f);
        {
            Label *l = MENU.labels;

            l[5].parts[0] = piece;
            fn_8011B688("@-RATED", 0xAA, 0xE0, 0x10, 0.4f, &l[2]);
            if (GAME_WORDS->flagsD4 & 2) {
                e->countA0 = 2;
                fn_8011B688("# @-RATED", 0xAA, 0x128, 0x10, 0.4f, &l[3]);
            } else {
                e->countA0 = 1;
            }
        }
        e->state91++;
        break;
    case 5:
        prev = e->sub92;
        if (lbl_8026E940.pressed & 0x40004) {
            e->sub92++;
            if (e->sub92 > e->countA0) {
                e->sub92 = e->countA0;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x80008) {
            if (e->sub92 != 0) {
                e->sub92--;
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x100) {
            fn_80129D10(1, 0xF);
            GAME_WORDS->difficultyF1 = e->sub92 + 1;
            e->state91++;
        }
        e->valueA8 -= 0.15f;
        if (e->valueA8 < 0.4f) {
            e->valueA8 = 0.4f;
        }
        switch (e->sub92) {
        case 0:
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 224.0f);
            fn_8011B394(&MENU.labels[3], 1, 296.0f);
            break;
        case 1:
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 0, 224.0f);
            fn_8011B394(&MENU.labels[3], 1, 296.0f);
            break;
        case 2:
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 224.0f);
            fn_8011B394(&MENU.labels[3], 0, 296.0f);
            break;
        }
        if (e->sub92 != prev && (e->sub92 == 0 || prev == 0)) {
            fn_8011B2FC(&MENU.labels[5]);
            if (e->sub92 == 0) {
                MENU.labels[5].parts[0] = fn_801877B0(1, 244.0f, 144.0f, 0.35f);
            } else {
                MENU.labels[5].parts[0] = fn_801877B0(0, 244.0f, 144.0f, 0.35f);
            }
        }
        {
            Label *l = MENU.labels;

            if (((MenuPiece *)l[5].parts[0])->flagsD0 & 1) {
                l[5].parts[0] = fn_801877B0(2, 244.0f, 144.0f, 0.35f);
            }
        }
        break;
    case 6:
        e->state91++;
    case 7:
        fn_800E28FC(0, 0, 0xFF, 0x4B, 0);
        fn_8011B2FC(&MENU.labels[2]);
        fn_8011B2FC(&MENU.labels[3]);
        fn_8019CAC0(MENU.labels[5].parts[0]);
        a->state91 = 1;
        b->state91 = 1;
        e->state91++;
        break;
    case 8:
        if (fn_800E2A20(0) != 0) {
            e->state91++;
        }
        break;
    case 9:
        FLAGS &= ~0x100000;
        fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
        fn_8019CF9C(e);
        break;
    }
}

/* The six background sprites behind the menu. */
void fn_80187638(void) {
    GameVec3 pos;
    MenuPiece *o;
    u32 i;

    PW(&lbl_802C6280)->value28A8 = -4.0f;
    PW(&lbl_802C6280)->value28AC = 0x28;
    lbl_803381B0->flagsA8C &= ~0x02000000;
    lbl_803381B0->flagsA8C &= ~0x00010000;
    pos.z = 0.0f;
    pos.x = 0.0f;
    pos.y = -20.0f;
    for (i = 0; i <= 2; i++) {
        o = fn_800C5228(0, 9, &pos, 0x12);
        if (o != NULL) {
            fn_8010EC3C(o, 0x80);
            o->valueA8 = 255.0f;
            o->valueAC = 255.0f;
            o->valueB0 = 255.0f;
        }
        PW(&lbl_802C6280)->sprites[i] = o;
        pos.x += 256.0f;
    }
    pos.x = 0.0f;
    pos.y = 468.0f;
    for (i = 0; i <= 2; i++) {
        o = fn_800C5228(0, 9, &pos, 0x12);
        pos.x += 256.0f;
        if (o != NULL) {
            fn_8010EC3C(o, 0x81);
            o->valueA8 = 255.0f;
            o->valueAC = 255.0f;
            o->valueB0 = 255.0f;
        }
        PW(&lbl_802C6280)->sprites2[i] = o;
    }
}

/* The difficulty-select cursor sprite: mode 0 the lower, 1 the upper, 2 the next frame. */
MenuPiece *fn_801877B0(int mode, f32 x, f32 y, f32 value) {
    GameVec3 p;
    MenuPiece *o;
    int order;

    p.x = x;
    p.y = y;
    p.z = 0.0f;
    if (mode == 0) {
        lbl_8033823C = 0x330;
        o = fn_800C5228(0x330, 0, &p, 0xF);
        order = 0;
    } else if (mode == 1) {
        lbl_8033823C = 0x32F;
        o = fn_800C5228(0x32F, 0, &p, 0xE);
        order = 4;
    } else {
        s32 last = lbl_8033823C;

        order = 4;
        if (last != 0x331) {
            lbl_8033823C = last + 1;
        } else {
            lbl_8033823C = 0x32F;
        }
        {
            s32 id = lbl_8033823C;

            __asm__ volatile("" ::: "memory");
            o = fn_800C5228(id, 0, &p, 0xE);
        }
    }
    o->value98 = value;
    o->order10B = order;
    o->flagsD0 |= 0x8000;
    if (mode == 0) {
        o->value24D = 3;
    }
    fn_800C4AE4(o, o->type222, 0);
    return o;
}

/* Game over: save / power up / go on. */
void fn_801878B8(MenuCtl *e) {
    GameVec3 pos;
    MenuPiece *piece;

    switch (e->state91) {
    case 0: {
        Label *l = MENU.labels;

        memset(l, 0, sizeof(EndMenu));
        fn_800050EC(0, 0, 0);
        fn_80004FF8(0.0f, 238.0f, 0.0f, 0.15f, 4.71f, 525.0f);
        pos.x = 256.0f;
        pos.y = 224.0f;
        pos.z = 0.0f;
        l[1].parts[0] = fn_800C5228(0x33C, 0, &pos, 0x14);
        fn_80187638();
        fn_8011A15C();
        pos.x = 240.0f;
        pos.y = 340.0f;
        pos.z = 0.0f;
        piece = fn_800C5228(0x33B, 0, &pos, 0x13);
        l[5].parts[0] = piece;
        piece->value10C = 0x1040100;
        fn_8011B53C(&l[5], 255.0f, 255.0f, 255.0f, 1.0f);
        fn_8011B688("SAVE", 0x64, 0x104, 0x10, 0.4f, &l[2]);
        fn_8011B688("POWER UP", 0x64, 0x136, 0x10, 0.4f, &l[3]);
        if (GAME_WORDS->value160 == 0) {
            fn_8011B688("JOE MUST GO ON", 0x64, 0x168, 0x10, 0.4f, &l[4]);
        } else {
            fn_8011B688("YOU MUST GO ON", 0x64, 0x168, 0x10, 0.4f, &l[4]);
        }
        fn_8018804C();
        e->valueAC = 1.0f;
        e->state91++;
    }
    case 1:
        if (lbl_8026E940.pressed & 0x100) {
            switch (e->sub92) {
            case 0:
                fn_80129D10(1, 0xB);
                break;
            case 1:
                fn_80129D10(1, 0xB);
                break;
            default:
                fn_80129D10(1, 0xF);
                fn_80129D10(1, 0x15);
                break;
            }
            e->valueA8 = 0.0f;
            e->fadeA4 = 255.0f;
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
            e->state91++;
            fn_800E28FC(0, 0, 0xFF, 0x1E, 0);
        }
        if (lbl_8026E940.pressed & 0x40004) {
            e->sub92++;
            if (e->sub92 > 2) {
                e->sub92 = 2;
            } else {
                fn_80129D10(1, 0);
            }
        } else if (lbl_8026E940.pressed & 0x80008) {
            if (e->sub92 != 0) {
                e->sub92--;
                fn_80129D10(1, 0);
            }
        }
        if (e->sub92 == 0) {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 30.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 0, 260.0f);
            fn_8011B394(&MENU.labels[3], 1, 310.0f);
            fn_8011B394(&MENU.labels[4], 1, 360.0f);
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
        } else if (e->sub92 == 1) {
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 30.0f, 255.0f, 255.0f, 255.0f);
            fn_8011B53C(&MENU.labels[4], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 260.0f);
            fn_8011B394(&MENU.labels[3], 0, 310.0f);
            fn_8011B394(&MENU.labels[4], 1, 360.0f);
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 1.0f);
        } else {
            fn_8011B53C(&MENU.labels[2], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[3], 128.0f, 128.0f, 128.0f, 255.0f);
            fn_8011B53C(&MENU.labels[4], 255.0f, 30.0f, 255.0f, 255.0f);
            fn_8011B394(&MENU.labels[2], 1, 260.0f);
            fn_8011B394(&MENU.labels[3], 1, 310.0f);
            fn_8011B394(&MENU.labels[4], 0, 360.0f);
            e->valueAC += 4.0f;
            if (e->valueAC > 253.0f) {
                e->valueAC = 1.0f;
            }
            fn_8011B53C(&MENU.labels[5], 255.0f, 255.0f, 255.0f, 254.0f - e->valueAC);
            fn_8011B354(&MENU.labels[5], 0, e->valueAC / 511.0f + 1.0f);
        }
        break;
    case 2:
        e->fadeA4 -= 8.0f;
        e->valueA8 += 1.0f;
        if (e->fadeA4 <= 0.0f) {
            e->state91++;
        } else {
            fn_8011B53C(&MENU.labels[2], 255.0f, 255.0f, 255.0f, e->fadeA4);
            fn_8011B53C(&MENU.labels[3], 255.0f, 255.0f, 255.0f, e->fadeA4);
            fn_8011B53C(&MENU.labels[4], 255.0f, 255.0f, 255.0f, e->fadeA4);
            if (e->sub92 == 0) {
                fn_8011B354(&MENU.labels[2], 0, e->valueA8);
            } else if (e->sub92 == 1) {
                fn_8011B354(&MENU.labels[3], 0, e->valueA8);
            } else {
                fn_8011B354(&MENU.labels[4], 0, e->valueA8);
            }
        }
        break;
    case 3:
        if (fn_800E2A20(0) != 0) {
            fn_8011B2FC(&MENU.labels[2]);
            fn_8011B2FC(&MENU.labels[3]);
            fn_8011B2FC(&MENU.labels[4]);
            fn_8019CAC0(MENU.labels[5].parts[0]);
            e->state91++;
        }
        break;
    case 4:
        if (e->sub92 == 0) {
            fn_80119B30();
            fn_8018A220(8, 2, 0, 0.0f, 0.0f, 0.0f);
        } else if (e->sub92 == 1) {
            fn_8018A220(8, 1, 0, 0.0f, 0.0f, 0.0f);
        } else {
            FLAGS &= ~0x100000;
            fn_8018A220(8, -1, 0, 0.0f, 0.0f, 0.0f);
        }
        fn_8019CF9C(e);
        break;
    }
}

/* The frame and the "VIEWTIFUL" logo of the power-up screen. */
void fn_8018804C(void) {
    GameVec3 pos;
    MenuPiece *o;

    pos.x = 433.0f;
    pos.y = 73.0f;
    fn_800C5228(0xF, 0, &pos, 0x11);
    pos.x = 393.0f;
    pos.y = 70.0f;
    o = fn_800C5228(0xC2, 0, &pos, 0x10);
    if (o != NULL) {
        o->value98 = 0.7f;
    }
    fn_8011F584(&lbl_802C6280);
}

void fn_801880E0(GameEntity *e) {
    lbl_8024939C[e->kind90](e);
}

void fn_80188118(MenuCtl *e) {
    lbl_803381B0->flagsA80 |= 0x02000000;
    e->state90 = 1;
}

void fn_80188134(void) {
}

void fn_80188138(GameEntity *e) {
    lbl_802493A4[e->kind90](e);
}

void fn_80188170(MenuCtl *e) {
    lbl_803381B0->flagsA98 &= ~0x8000;
    lbl_803381B0->flagsA80 |= 0x036D8000;
    lbl_803381B0->flagsA70 |= 0x08000000;
    e->state90 = 1;
}

/* Save prompt. */
void fn_801881A8(MenuCtl *e) {
    switch (e->state91) {
    case 0:
        fn_80119B30();
        if (lbl_803381B4 & 0x200000) {
            fn_8011A328();
            GAME_WORDS->valueE0 = GAME_WORDS->valueE2;
        }
        e->state91++;
        break;
    case 1:
        if (fn_8011828C() == 1) {
            u32 flags = FLAGS;

            if (flags & 0x200000) {
                FLAGS = (flags & ~0x200000) | 0x08000000;
            } else {
                fn_8018A220(8, 0, 0, 0.0f, 0.0f, 0.0f);
            }
        }
        break;
    }
}

void fn_80188264(MenuCtl *e) {
    if (e->state90 == 0) {
        e->state90++;
    }
}

void fn_8018827C(MenuCtl *e) {
    switch (e->state90) {
    case 0:
        e->state90++;
        break;
    case 1:
        e->state90++;
        break;
    }
}

/* Episode intro: the camera pull-in while the player lands. */
void fn_801882A4(MenuCtl *e) {
    CamTarget *cam = GAME_WORDS->camera18;
    GameEntity *player = &lbl_802C6280;
    PlayerParams *params = (PlayerParams *)((u8 *)player + 0xCC);
    PadInfo *pad = &lbl_8026E9F8;
    GameVec3 target = {-248.0f, 160.0f, 90.0f};

    switch (e->state91) {
    case 0:
        if (pad->triggerRight > 0x50 && (pad->released & 0x10)) {
            player->flags7A8 |= 0x20;
            *(f32 *)((u8 *)player + 0x188) = 80.0f;
            *(u8 **)((u8 *)player + 0x2CC) = (u8 *)fn_8019D610(player->value84, 4) + 0xA0;
            fn_8018A344(1, 0);
            fn_800F93A4(player, 0x86, 0, 0x80000000, 0);
            player->flags17C &= ~0x00200000;
            player->flags17C |= 0x00080000;
            player->flags17C &= ~0x01000000;
            player->flags17C |= 0x00800000;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-222.0f, 200.0f, 6.12f, 0.07f, 4.79f, 100.0f);
            lbl_803381B0->flagsA80 |= 0xC000;
            cam->position.x = -320.0f;
            cam->position.y = 80.0f;
            cam->position.z = 110.0f;
            cam->value18 = -1.06f;
            e->fadeA4 = 0.00933333207f;
            e->stepB4.x = (target.x - cam->position.x) / 120.0f;
            e->stepB4.y = (target.y - cam->position.y) / 120.0f;
            e->stepB4.z = (target.z - cam->position.z) / 120.0f;
            e->state91++;
        }
        break;
    case 1:
        fn_800F93A4(player, 0x86, 0, 0x80000000, 0);
        if (pad->triggerRight > 0x50 && (pad->released & 0x10)) {
            lbl_803381B0->flagsA8C |= 0x00240000;
            e->state91++;
        }
        break;
    case 2:
        if (params->value28 > 90.0f) {
            cam->position.x += e->stepB4.x;
            cam->position.y += e->stepB4.y;
            cam->position.z += e->stepB4.z;
            cam->value18 += e->fadeA4;
        }
        if (player->flags174 & 0x10000) {
            e->state91 = 0;
        }
        break;
    }
    if (lbl_8026EA10[0] & 0x200) {
        lbl_803381B0->flagsA80 ^= 0x2000C000;
    }
    if (e->objD8 == NULL) {
        e->objD8 = fn_800F47C8(-1, 7, 1, 0.0f, 0.0f, 1, 0.0f, 0xFF, 0.0f, 0x202, player->group794);
        if (e->objD8 != NULL) {
            fn_800EA618(&e->objD8->unk250, player, 4);
        }
    }
}

void fn_801885D0(ObjectCtl *e) {
    if (e->state90 == 0) {
        e->state90++;
    }
}

/* Creates ten objects, links further ones to the first four, then steps the state. */
void fn_801885E8(ObjectCtl *e) {
    GameEntity *a;
    GameEntity *b;
    GameEntity *c;

    switch (e->state90) {
    case 0:
        a = fn_8009F3C4(-1, 0x6B707, 0xE1, 0, 0.0f, 0xFF, 0.0f, 0.0f, 10500.0f, 0x100201, 0xFF, 0);
        e->objsD8[0] = a;
        if (a != NULL) {
            memset(&a->flags17C, 0, 8);
            a->flags17C |= 0xFFC90000;
            b = fn_800F47C8(-1, 7, 0x49, 0.0f, 0.0f, 0, 0.0f, 0xFF, 0.0f, 0x202, 0);
            if (b != NULL) {
                fn_800EA618(&b->unk250, a, 2);
            }
            b = fn_800F47C8(-1, 7, 0x4A, 0.0f, 0.0f, 0, 0.0f, 0xFF, 0.0f, 0x202, 0);
            if (b != NULL) {
                fn_800EA618(&b->unk250, a, 1);
            }
        }
        a = fn_8009F3C4(-1, 0x6B707, 0xE2, 0, 0.0f, 0xFF, 0.0f, 0.0f, 10600.0f, 0x100201, 0xFF, 0);
        e->objsD8[1] = a;
        b = fn_800F47C8(-1, 7, 0xB7, 0.0f, 0.0f, 0, 0.0f, 0xFF, 0.0f, 0x202, 0);
        if (b != NULL) {
            fn_800EA618(&b->unk250, a, 4);
        }
        b = fn_800F47C8(-1, 7, 0xBB, 0.0f, 0.0f, 0, 0.0f, 0xFF, 0.0f, 0x202, 0);
        if (b != NULL) {
            fn_800EA618(&b->unk250, a, 4);
            b->flags8C |= 0x10;
            b->alpha277 = 0x80;
        }
        a = fn_8009F3C4(-1, 0x6B707, 0xE3, 0, 0.0f, 0xFF, 0.0f, 0.0f, 10700.0f, 0x100201, 0xFF, 0);
        e->objsD8[2] = a;
        c = fn_8009F3C4(-1, 7, 0xFD, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        if (c != NULL) {
            fn_800EA618(&c->unk250, a, 4);
        }
        a = fn_8009F3C4(-1, 0x6B707, 0xE4, 0, 0.0f, 0xFF, 0.0f, 0.0f, 10800.0f, 0x100201, 0xFF, 0);
        e->objsD8[3] = a;
        c = fn_8009F3C4(-1, 7, 0xFD, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        if (c != NULL) {
            fn_800EA618(&c->unk250, a, 4);
        }
        c = fn_8009F3C4(-1, 7, 0xFE, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        if (c != NULL) {
            fn_800EA618(&c->unk250, a, 4);
        }
        e->objsD8[4] = fn_8009F3C4(-1, 0x6B707, 6, 0, 0.0f, 0xFF, 0.0f, 0.0f, 10900.0f, 0x100201, 0xFF, 0);
        fn_8018A634(e->objsD8[4], 1);
        e->objsD8[5] = fn_8009F3C4(-1, 0x6B707, 0xE6, 0, 0.0f, 0xFF, 0.0f, 0.0f, 11000.0f, 0x100201, 0xFF, 0);
        e->objsD8[6] = fn_8009F3C4(-1, 0x6B707, 0xE7, 0, 0.0f, 0xFF, 0.0f, 0.0f, 11100.0f, 0x100201, 0xFF, 0);
        e->objsD8[7] = fn_8009F3C4(-1, 0x6B707, 0xE8, 0, 0.0f, 0xFF, 0.0f, 0.0f, 11200.0f, 0x100201, 0xFF, 0);
        e->objsD8[8] = fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0.0f, 0xFF, 0.0f, 0.0f, 11300.0f, 0x100201, 0xFF, 0);
        fn_8018A634(e->objsD8[8], 1);
        e->objsD8[9] = fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0.0f, 0xFF, 0.0f, 0.0f, 11400.0f, 0x100201, 0xFF, 0);
        fn_8018A634(e->objsD8[9], 1);
        GAME_WORDS->value15D = 3;
        e->state90++;
        break;
    }
}
