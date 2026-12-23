#include "game.h"

/* The two objects this function creates; only the fields it touches are named. */
typedef struct {
    u8 pad0[0x184];
    GameVec3 position184;
    f32 angle190;
    u8 pad194[0x7A8 - 0x194];
    u32 flags7A8;
    GameVec3 vector7AC;
    u8 pad7B8[0x7C4 - 0x7B8];
    GameVec3 vector7C4;
    u8 pad7D0[0xA0C - 0x7D0];
    f32 valueA0C;
    u8 padA10[0xA14 - 0xA10];
    u32 flagsA14;
} Part;

typedef struct {
    u8 pad0[0x90];
    u8 kind90;
    u8 pad91[0xB4 - 0x91];
    GameVec3 positionB4;
    GameVec3 positionC0;
    u8 padCC[0xD8 - 0xCC];
    Part *partD8;
    Part *partDC;
} Ctl;

/* A word of the main work area that game.h does not name. */
typedef struct {
    u8 pad0[0x144];
    u32 flags144;
} GameWords;

void fn_8019CF9C(Ctl *);
Part *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8012A478(void);
void fn_800FE8C0(Part *, s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);

/* Creates the objects at 0xD8 and 0xDC while they are missing; once both exist, sets them up and
 * moves kind90 on to 1. */
void fn_80144860(Ctl *e) {
    if (((GameWords *)lbl_803381B0)->flags144 & 0x800000) {
        fn_8019CF9C(e);
        return;
    }
    if (e->partD8 == NULL) {
        e->partD8 = fn_8009F3C4(-1, 0x6B707, 0x18, 1, 0xFF, -1.0471976f, 950.0f, 1607.0f, 25544.0f, 0x100201, 0xFF, 0);
        if (e->partD8 != NULL) {
            Part *part = e->partD8;

            part->flagsA14 |= 0x20000;
            part->valueA0C = 0.0f;
        }
    }
    if (e->partDC == NULL) {
        e->partDC = fn_8009F3C4(-1, 0x6B707, 0x18, 0, 0xFF, -2.0943952f, 950.0f, 1607.0f, 24684.0f, 0x300201, 2, 0);
        if (e->partDC != NULL) {
            Part *part = e->partDC;

            part->flagsA14 |= 0x20000;
            part->valueA0C = 0.0f;
        }
    }
    if (e->partD8 != NULL && e->partDC != NULL) {
        fn_8012A478();
        e->partD8->flags7A8 |= 0x20;
        e->partDC->flags7A8 |= 0x20;
        fn_800FE8C0(e->partD8, 6, 0);
        fn_800FE8C0(e->partDC, 6, 0);
        e->partD8->angle190 = 0.5235988f;
        e->partDC->angle190 = 0.5235988f;
        e->positionB4.x = 0.0f;
        e->positionB4.y = 326.0f;
        e->positionB4.z = 25273.0f;
        e->positionC0.x = 0.0f;
        e->positionC0.y = 513.0f;
        e->positionC0.z = 24473.0f;
        e->partD8->vector7AC = e->partD8->position184;
        e->partDC->vector7AC = e->partDC->position184;
        e->partD8->vector7C4 = e->positionB4;
        e->partDC->vector7C4 = e->positionC0;
        lbl_803381B0->flagsA8C |= 0x2000000;
        fn_8018A344(1, 0);
        fn_8009FEC0(0x18, 3, 6);
        fn_8009FEC0(0x6A, 3, 6);
        fn_8009FEC0(0x6B, 3, 6);
        fn_8009FEC0(0x93, 3, 6);
        fn_8009FEC0(0x24, 3, 6);
        fn_8009FEC0(0x26, 3, 6);
        fn_8009FEC0(0x25, 3, 6);
        e->kind90 = 1;
    }
}
