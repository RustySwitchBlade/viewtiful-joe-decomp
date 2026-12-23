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
    u8 padDC[0x1A0 - 0xDC];
    s16 value1A0;
} Ctl;

typedef struct Actor {
    u8 pad0[0x174];
    u32 flags174;
    u8 pad178[0x17C - 0x178];
    u32 flags17C;
} Actor;

/* The words of Game this file touches, by offset; game.h names them too. */
typedef struct {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0x1BFC - 0xA7C];
    f32 value1BFC;
    f32 value1C00;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
s32 fn_8011825C(s32);
void fn_800D8464(GameEntity *, s32);
void fn_8015988C(void);
void fn_80159964(void);
void fn_800FE8C0(Ctl *, s32, s32);

/* Steps the actor at 0xD8 and the player through a sequence indexed by state92; the last step
 * advances state91. Step 0 continues into step 1. */
void fn_8015A0D4(Ctl *e)
{
    GameEntity *player = &lbl_802C6280;
    Actor *actor = e->actorD8;

    switch (e->state92) {
    case 0:
        e->state92++;
        /* fall through */
    case 1:
        player->position184.z = 1095.0f;
        e->value1A0 = 0;
        fn_800E348C(actor, 0x19, 0, 0, 15);
        actor->flags17C &= ~0x00100000;
        actor->flags17C |= 0x00080000;
        actor->flags17C |= 0x00040000;
        actor->flags17C &= ~0x00020000;
        e->timer9C = 0;
        e->state92++;
        break;
    case 2:
        if (e->timer9C == 0x205) {
            fn_80004FF8(1835.0f, 470.0f, 1100.0f, 0.11f, 3.11f, 910.0f);
            GW->flagsA78 |= 0x08000000;
            GW->value1BFC = 1.5f;
            GW->value1C00 = 1.5f;
        }
        if (e->timer9C == 0x355) {
            fn_80004FF8(1835.0f, 470.0f, 1100.0f, 0.11f, 3.11f, 910.0f);
            GW->flagsA78 |= 0x08000000;
            GW->value1BFC = 2.0f;
            GW->value1C00 = 2.0f;
        }
        if (++e->timer9C == 0x4A4) {
            e->state92++;
        }
        break;
    case 3:
        fn_800D8464(player, fn_8011825C(8));
        fn_800050EC(0, 0, 0);
        fn_800F93A4(player, 0x88, 0, 0, 5);
        player->flags17C &= ~0x01000000;
        player->flags17C |= 0x00800000;
        player->flags17C &= ~0x00600000;
        player->flags17C |= 0x00100000;
        player->flags17C &= ~0x00080000;
        fn_8015988C();
        e->timer9C = 0;
        e->state92++;
        break;
    case 4:
        if (e->timer9C == 0x40) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2021.0f, 120.0f, 650.0f, 0.39f, 3.21f, 300.0f);
            GW->flagsA78 |= 0x08000000;
            GW->value1BFC = 1.5f;
            GW->value1C00 = 1.5f;
        }
        if (++e->timer9C == 200) {
            e->state92++;
        }
        break;
    case 5:
        fn_800050EC(0, 0, 0);
        fn_800E348C(actor, 0x1A, 0, 0, 5);
        actor->flags17C = (actor->flags17C & ~0x00180000) | 0x00060000;
        fn_80159964();
        e->timer9C = 0;
        e->state92++;
        break;
    case 6:
        e->timer9C++;
        if (actor->flags174 & 0x10000) {
            fn_800FE8C0(e, e->state90, ++e->state91);
        }
        break;
    }
}
