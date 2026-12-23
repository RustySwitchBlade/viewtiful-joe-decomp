#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xD8 - 0x9E];
    struct Actor *actorD8;
} Ctl;

/* The block at actor+0xCC; game_entity.h names 0xF4 as the animation frame. */
typedef struct {
    u8 pad0[0x28];
    f32 frame28;
    u8 pad2C[0x30 - 0x2C];
    f32 value30;
} Anim;

typedef struct Actor {
    u8 pad0[0xCC];
    Anim animCC;
    u8 pad100[0x174 - 0x100];
    u32 flags174;
    u8 pad178[0x194 - 0x178];
    f32 angle194;
} Actor;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0x18];
    GameRecord2C *records18;
    u8 pad1C[0xA78 - 0x1C];
    u32 flagsA78;
    u8 padA7C[0x1B24 - 0xA7C];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 value1BFC;
    f32 value1C00;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

void fn_8018B2E8(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
s32 fn_8011825C(s32);
void fn_800D8464(GameEntity *, s32);
void fn_801599D0(void);
void fn_800FE8C0(Ctl *, s32, s32);

/* Steps the actor at 0xD8 and the player through a sequence indexed by state92; the last step
 * advances state91. Step 0 continues into step 1. */
void fn_8015A8AC(Ctl *e)
{
    GameRecord2C *cam = GW->records18;
    GameEntity *player = &lbl_802C6280;
    Actor *actor = e->actorD8;
    Anim *anim = &actor->animCC;

    switch (e->state92) {
    case 0:
        e->state92++;
        /* fall through */
    case 1:
        fn_8018B2E8(0x410, 500);
        fn_800050EC(0, 0, 0);
        fn_800F93A4(player, 0x82, 0, 1, 5);
        fn_800E348C(actor, 0x1E, 0, 0, 5);
        actor->angle194 = 2.88f;
        fn_801599D0();
        e->timer9C = 0;
        e->state92++;
        cam->value18 = -2.03f;
        break;
    case 2:
        fn_800050EC(0, 0, 1);
        if (e->timer9C == 187) {
            fn_8018B2E8(0x411, 500);
            fn_80004FF8(2083.0f, 90.0f, 658.0f, 0.22f, 2.02f, 360.0f);
            GW->flagsA78 |= 0x08000000;
            GW->value1BFC = 2.5f;
            GW->value1C00 = 2.5f;
        }
        if (e->timer9C == 459) {
            fn_800F93A4(player, 0x94, 0, 1, 8);
            fn_8018B2E8(0x412, 500);
        }
        if (e->timer9C == 720) {
            fn_8018B2E8(0x413, 500);
        }
        e->timer9C++;
        if (anim->frame28 > anim->value30 - 33.0f) {
            e->state92++;
        }
        break;
    case 3:
        fn_800D8464(player, fn_8011825C(14));
        fn_800F93A4(player, 0x8B, 0, 0, 5);
        fn_8018B2E8(0x414, 500);
        fn_800050EC(0, 0, 0);
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 0.2f;
        GW->value1C00 = 0.2f;
        e->timer9C = 0;
        fn_80004FF8(2287.0f, 110.0f, 612.0f, 0.53f, 4.64f, 190.0f);
        cam->value18 = -0.25f;
        e->state92++;
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        GW->value1B24 -= 0.25f;
        if (e->timer9C == 139) {
            fn_8018B2E8(0x415, 500);
        }
        e->timer9C++;
        if (player->flags174 & 0x10000) {
            e->state92++;
        }
        break;
    case 5:
        fn_800E348C(actor, 0x1F, 0, 0, 5);
        fn_8018B2E8(0x416, 500);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2031.0f, 110.0f, 580.0f, 0.22f, 15.01f, 210.0f);
        cam->value18 = -0.67f;
        e->timer9C = 0;
        e->state92++;
        break;
    case 6:
        if (actor->flags174 & 0x10000) {
            fn_800E348C(actor, 0, 0, 1, 20);
            e->timer9C = 0;
            e->state92++;
        }
        break;
    case 7:
        if (++e->timer9C > 35) {
            fn_800FE8C0(e, e->state90, ++e->state91);
        }
        break;
    }
}
