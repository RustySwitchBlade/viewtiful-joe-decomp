#include "game.h"
#include "game_entity.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 pad91[0xA8 - 0x91];
    f32 valueA8;
    u8 padAC[0xD8 - 0xAC];
    GameEntity *linkD8;
    GameEntity *linkDC;
} Ctl;

typedef struct {
    u8 pad0[0x124];
    u32 flags124;
} GameFlags;

GameEntity *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_8019CF9C(Ctl *);
void fn_80194208(GameEntity *, f32, f32);
void fn_8018A344(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);

/* Creates two entities with fn_800F47C8 and keeps them at 0xD8 and 0xDC. If flag 0x02000000 of the game's
 * word 0x124 is set it calls fn_8019CF9C; otherwise it moves the two by -200 along the first one's angle -/+ pi/2
 * and sets the player's z to 4700 and angle to pi. */
void fn_80158C94(Ctl *e)
{
    GameEntity *player = &lbl_802C6280;
    GameEntity *first;
    GameEntity *second;
    f32 angle;

    first = fn_800F47C8(-1, 0x40040007, 0x38, 0, 0xFF, 0.14f, 155.0f, 200.0f, 4350.0f, 0x202, 0);
    e->linkD8 = first;
    second = fn_800F47C8(-1, 0x40040007, 0x39, 0, 0xFF, 0.14f, -45.0f, 200.0f, 4377.0f, 0x202, 0);
    e->linkDC = second;
    if (((GameFlags *)lbl_803381B0)->flags124 & 0x02000000) {
        fn_8019CF9C(e);
        return;
    }
    angle = 1.5707964f;
    fn_80194208(first, -200.0f, first->angle194 - angle);
    fn_80194208(second, -200.0f, first->angle194 + angle);
    fn_8018A344(1, 0);
    fn_800050EC(0, 0, 0);
    fn_80004FF8(563.0f, 200.0f, 2369.0f, 0.15f, 4.45f, 560.0f);
    fn_800F93A4(player, 2, 0, 1, 0);
    player->flags8C &= ~0x1000;
    player->position184.z = 4700.0f;
    player->angle194 = 3.1415927f;
    e->valueA8 = 6.6666665f;
    e->state90 = 1;
}
