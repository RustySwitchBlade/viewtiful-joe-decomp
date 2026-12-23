#include "game.h"

/* The fields of the argument that this function uses. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 state92;
    u8 pad93[0xB4 - 0x93];
    GameVec3 targetB4;
    u8 padC0[0x198 - 0xC0];
    s32 id198;
} Ctl571F8;

void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
f32 fn_800E9358(const GameVec3 *a, const GameVec3 *b, f32 current, f32 maxStep);
s32 fn_800E2A20(s32);

/* State 0 stores the player's position with 2000 added to x. States 1 and 2 turn the player towards that point and add
 * 4.5 to its x each call; state90 becomes 2 when fn_800E2A20 returns nonzero for the id from fn_800E28FC. */
void fn_801571F8(Ctl571F8 *ctl)
{
    GameEntity *player = &lbl_802C6280;

    switch (ctl->state92) {
    case 0:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(1013.0f, 220.0f, 3126.0f, 0.08f, 5.17f, 780.0f);
        ctl->targetB4 = player->position184;
        ctl->targetB4.x += 2000.0f;
        player->flags7A8 &= ~1;
        fn_800F93A4(player, 2, 0, 1, 10);
        ctl->state92++;
        break;
    case 1:
        if (player->position184.x > 200.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1454.0f, 360.0f, 3017.0f, -0.31f, 4.75f, 570.0f);
            lbl_803381B0->value1BFC = 1.5f;
            lbl_803381B0->value1C00 = 1.5f;
            lbl_803381B0->flagsA78 |= 0x08000000;
        }
        if (player->position184.x > 600.0f) {
            ctl->id198 = fn_800E28FC(0x04000000, 0, 0xFF, 60, 0);
            ctl->state92++;
        }
        /* fall through */
    case 2:
        player->angle194 += fn_800E9358(&player->position184, &ctl->targetB4, player->angle194, 0.05235988f);
        player->position184.x += 4.5f;
        if (fn_800E2A20(ctl->id198) != 0) {
            ctl->state90 = 2;
        }
        break;
    }
}
