#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x114 - 0x91];
    GameEntity *obj114;
    u8 pad118[0x124 - 0x118];
    GameEntity *obj124;
    GameEntity *obj128;
} Ctl57400;

/* Fields of the main work area that game.h does not name yet. */
typedef struct {
    u8 pad0[0x120];
    u32 flags120;
    u8 pad124[0x144 - 0x124];
    u32 flags144;
} GameFlags;

#define FLAGS ((GameFlags *)lbl_803381B0)

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
GameEntity *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_80157664(Ctl57400 *);
void fn_801578C0(Ctl57400 *);
void fn_8019CF9C(void *);

/* State 0 creates three entities, the third with one of two placements depending on bit 0x80000000 of flags144.
 * State 1 runs fn_80157664 and fn_801578C0. State 2 compares the player's z with that of the first entity. */
void fn_80157400(Ctl57400 *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj;

    switch (e->state) {
    case 0:
        obj = fn_800F47C8(-1, 0x40007, 0x42, 0xC, 0xFF, 0.0f, 20.0f, 0.0f, 4990.0f, 0x202, 0);
        e->obj114 = obj;
        if (obj != NULL) {
            obj->angle194 = -0.02f;
        }
        e->obj124 = fn_8009F3C4(-1, 0x3016B707, 0x37, 0, 0xFF, 0.0f, 0.0f, -25.0f, 4600.0f, 0x202, 0xFF, 0);
        if (lbl_803381B0->flagsAF0 & 0x80000000) {
            FLAGS->flags144 |= 0x80000000;
        }
        if (FLAGS->flags144 & 0x80000000) {
            obj = fn_8009F3C4(-1, 0x2006B707, 0xB7, 0, 0xFF, 0.0f, 0.0f, 350.0f, 4600.0f, 0x202, 0xFF, 0);
            e->obj128 = obj;
            if (obj != NULL) {
                obj->value9FC = 350.0f;
                obj->flagsA14 |= 0x20000000;
                obj->value9F0 = 1000.0f;
            }
        } else {
            obj = fn_8009F3C4(-1, 0x2006B707, 0xB7, 0, 0xFF, 0.0f, 0.0f, 300.0f, 1850.0f, 0x202, 0xFF, 0);
            e->obj128 = obj;
            if (obj != NULL) {
                obj->value9FC = 350.0f;
                obj->flagsA14 |= 0x20000000;
                obj->value9F0 = 1000.0f;
            }
        }
        if (FLAGS->flags144 & 0x80000000) {
            fn_8019CF9C(e);
        } else {
            e->state++;
        }
        break;
    case 1:
        fn_80157664(e);
        fn_801578C0(e);
        break;
    case 2:
        if (FLAGS->flags120 & 0x4000) {
            fn_8019CF9C(e);
        } else {
            obj = e->obj114;
            if (player->transform.position.z < obj->transform.position.z) {
                fn_80157664(e);
            } else {
                obj->state91 = 4;
            }
        }
        break;
    }
}
