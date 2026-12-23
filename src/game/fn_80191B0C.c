#include "game.h"

typedef struct Actor92 {
    u8 pad0[0x92];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 timer9C;
    u8 pad9E[0xB4 - 0x9E];
    GameVec3 vectorB4;
    GameVec3 vectorC0;
} Actor92;

typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x19C - 0x90];
    GameVec3 vector19C;
    GameVec3 vector1A8;
    u8 pad1B4[0x1D0 - 0x1B4];
    f32 value1D0;
    u8 pad1D4[0x214 - 0x1D4];
    f32 angle214;
    u8 pad218[0x25C - 0x218];
    GameVec3 vector25C;
    u8 pad268[0x2D4 - 0x268];
    f32 value2D4;
    u8 pad2D8[0x7A8 - 0x2D8];
    u32 flags7A8;
} Player;

s32 fn_800C513C(s32, s32, GameVec3 *);
void fn_80129D10(s32, s32);
void fn_8019BF80(s32);
f32 fn_800EA2D4(f32);
f32 fn_800EAC80(f32, f32, f32, f32);

/* Counts the timer down; each time it runs out, restarts it at `period` and calls fn_800C513C with `position`. */
void fn_80191B0C(f32 *timer, GameVec3 *position, f32 period)
{
    if ((*timer -= lbl_803381B0->value52478) <= 0.0f) {
        *timer = period;
        fn_800C513C(0x141, 0x33, position);
        fn_80129D10(0, 0x71);
        fn_8019BF80(12);
    }
}

/* State 2 keeps the player's vectors at 0x19C and 0x1A8 in the actor and adds a full turn to the angle at 0x214.
   State 3 puts the player timer9C / 350 of the way from those to (x, y, z) and `angle`, and
   lowers the angle at 0x214 by one degree per call down to 0. */
void fn_80191B7C(Actor92 *e, f32 x, f32 y, f32 z, f32 angle)
{
    Player *player = (Player *)&lbl_802C6280;

    if (e->state92 == 2) {
        e->vectorB4 = player->vector19C;
        e->vectorC0 = player->vector1A8;
        player->flags8C &= ~0x4B000;
        player->angle214 += 6.2831855f;
        player->angle214 = fn_800EA2D4(player->angle214);
    }
    if (e->state92 == 3) {
        player->flags7A8 = (player->flags7A8 & ~1) | 0x20;
        player->position60.x = fn_800EAC80(e->vectorB4.x, x, e->timer9C, 350.0f);
        player->position60.y = fn_800EAC80(e->vectorB4.y, y, e->timer9C, 350.0f);
        player->position60.z = fn_800EAC80(e->vectorB4.z, z, e->timer9C, 350.0f);
        player->rotation6C.y = fn_800EAC80(e->vectorC0.y, angle, e->timer9C, 350.0f);
        player->vector25C.x = player->position60.x;
        player->vector19C.y = player->vector25C.y = player->position60.y;
        player->vector25C.z = player->position60.z;
        player->value1D0 = player->rotation6C.y;
        player->vector19C.x = player->position60.x;
        player->vector19C.z = player->position60.z;
        player->vector1A8.y = player->rotation6C.y;
        player->value2D4 = player->position60.y;
        player->angle214 -= 0.017453292f;
        if (player->angle214 <= 0.0f) {
            player->angle214 = 0.0f;
            lbl_803381B0->flagsA78 |= 0x02000000;
        }
        lbl_803381B0->flagsA78 |= 0x08000000;
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.5f;
    }
}
