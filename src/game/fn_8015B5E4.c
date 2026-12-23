#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0x9C - 0x91];
    s16 timer9C;
} Ctl;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0x124];
    u32 flags124;
    u8 pad128[0xA80 - 0x128];
    u32 flagsA80;
    u8 padA84[0xA98 - 0xA84];
    u32 flagsA98;
    u8 padA9C[0xAB0 - 0xA9C];
    u32 flagsAB0;
    u8 padAB4[0x1BFC - 0xAB4];
    f32 value1BFC;
    f32 value1C00;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

typedef struct {
    u32 flags;
    GameVec3 position;
} Overlay8248;

extern Overlay8248 *lbl_80338248;
extern u32 lbl_8026E954[];

void fn_8019CF9C(Ctl *);
void fn_8018A344(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_8018A744(Ctl *, s32);

/* State 0 waits for flag 0x800000 of flagsAB0, then sets flag 0x80 of flags124, the view and state 1;
 * if flag 0x80 is already set it clears the controller. State 1 passes a fixed point to
 * fn_8019D768 each frame and, from the 60th frame on, clears the controller once a bit of 0xF10
 * is set in lbl_8026E954. */
void fn_8015B5E4(Ctl *e)
{
    switch (e->state90) {
    case 0:
        if (GW->flags124 & 0x80) {
            fn_8019CF9C(e);
        } else if (GW->flagsAB0 & 0x800000) {
            GW->flags124 |= 0x80;
            fn_8018A344(3, 3);
            GW->flagsA80 |= 0xC0000;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(201.0f, -119.0f, 4436.0f, 0.11f, 4.4f, 190.0f);
            GW->value1BFC = 0.1f;
            GW->value1C00 = 0.1f;
            e->timer9C = 0;
            e->state90++;
        }
        break;
    case 1: {
        GameVec3 point;

        point.x = 570.0f;
        point.y = -90.0f;
        point.z = 4600.0f;
        lbl_80338248->flags |= 1;
        fn_8019D768(point, &lbl_80338248->position);
        GW->flagsA98 |= 0x100;
        if (e->timer9C >= 60 || ++e->timer9C >= 60) {
            if (lbl_8026E954[0] & 0xF10) {
                fn_8018A744(e, 0);
                fn_8019CF9C(e);
            }
        }
        break;
    }
    }
}
