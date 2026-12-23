#include "game.h"
#include "game_entity.h"

GameEntity *fn_8009F8A4(s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
int fn_80129E1C(GameEntity *, int, int);
s32 fn_80005378(s32, s32, f32);
void fn_8019BF80(s32);
void *fn_800DD9A0(GameEntity *, const void *);

/* A word of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x11C];
    u32 flags11C;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* Two shorts of an entity that game_entity.h does not name. */
typedef struct {
    u8 pad0[0x7F4];
    s16 value7F4;
    s16 value7F6;
} EntityShorts;

extern u8 lbl_802199C0[];
extern u8 lbl_802199F8[];

/* Sets an entity's flags and values, calls fn_800DD9A0 on it with two tables, then steps kind90. */
void fn_800733FC(GameEntity *e) {
    e->flags8C = (e->flags8C | 0x7B707) & ~0x700;
    e->state830 = 0;
    e->flags7A8 = 1;
    e->valueFAC = 20000;
    e->value2E8 = 10000.0f;
    fn_800DD9A0(e, lbl_802199C0);
    fn_800DD9A0(e, lbl_802199F8);
    e->kind90++;
    ((EntityShorts *)e)->value7F6 = 0;
    ((EntityShorts *)e)->value7F4 = 0;
}

void fn_80073490(void) {
}

/* While state91 is 1, steps through state92. Step 0 moves the entity 15 away from lbl_802C6280 in z; if state95 is 0 and
   fn_8009F8A4 returns NULL or an entity less than 100 away in z, it sets value7EC to 14 and goes on instead. Step 1
   updates value7EC until the entity is at or below referenceY. Step 2 calls fn_80129E1C and fn_80005378.
   In any other state91 it moves the entity the same way and calls fn_8019BF80. */
void fn_80073494(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 step = lbl_803381B0->value52484;

    if (e->state91 == 1) {
        switch (e->state92) {
        case 0:
            if (e->state95 == 0) {
                GameEntity *other = fn_8009F8A4(0x34, 1);

                if (other != NULL) {
                    if (e->transform.position.z > other->transform.position.z - 100.0f &&
                        e->transform.position.z < other->transform.position.z + 100.0f) {
                        GAME_WORDS->flags11C |= 0x20000000;
                    } else {
                        if (player->transform.position.z > e->transform.position.z) {
                            e->transform.position.z -= 15.0f;
                        } else {
                            e->transform.position.z += 15.0f;
                        }
                        fn_800FE8C0(e, 0, 0);
                        break;
                    }
                }
            } else {
                if (player->transform.position.z > e->transform.position.z) {
                    e->transform.position.z -= 15.0f;
                } else {
                    e->transform.position.z += 15.0f;
                }
                fn_800FE8C0(e, 0, 0);
                break;
            }
            e->value7EC = 14.0f;
            e->state92++;
            break;
        case 1:
            if (e->value7EC < 0.0f) {
                e->value7EC -= step * 1.6f;
            } else {
                e->value7EC += step * 1.68f;
            }
            e->value7EC *= 0.975f;
            if (e->transform.position.y <= e->referenceY) {
                e->state92++;
            }
            break;
        case 2:
            fn_800FE8C0(e, 0, 0);
            fn_80129E1C(e, 1, 0);
            fn_80005378(2, 0x1E, 20.0f);
            break;
        }
    } else {
        if (player->transform.position.z > e->transform.position.z) {
            e->transform.position.z -= 15.0f;
        } else {
            e->transform.position.z += 15.0f;
        }
        fn_800FE8C0(e, 0, 0);
        fn_8019BF80(0xA);
    }
    e->valueFAC = 20000;
    e->state830 = 0;
}
