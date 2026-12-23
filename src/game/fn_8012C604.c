/* Moves the player (lbl_802C6280) in steps keyed on the script controller's stateCD. Step 0 calls fn_800F93A4 and
   stores a target position; step 1 raises value7EC each call until position184.y equals referenceY; step 2 counts
   count9E down, places the player, sets the x step to 1500 / 80 (not from the target) and the z step, not used here,
   to 1/80 of the way to the target; step 3 adds the x step 30 times, then calls fn_800E28FC; step 4 keeps adding it
   until countA0 runs out and advances state91. */
#include "game.h"
#include "game_entity.h"

/* The script controller's own fields. */
typedef struct Script {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 count9C;
    s16 count9E;
    s16 countA0;
    u8 padA2[0xB4 - 0xA2];
    GameVec3 stepB4;
    u8 padC0[0xCD - 0xC0];
    u8 stateCD;
} Script;

int fn_800E36CC(GameEntity *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FC5E0(s32);

void fn_8012C604(Script *script)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 target = { 5980.0f, 256.0f, 10850.0f };

    switch (script->stateCD) {
    case 0:
        player->kind90 = 6;
        fn_800FC5E0(1);
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 1, 5);
        } else {
            fn_800F93A4(player, 0, 0, 1, 5);
        }
        lbl_803381B0->flagsA70 |= 0x08000000;
        player->angle194 = 1.5707964f;
        script->stepB4 = target;
        script->count9E = 180;
        script->stateCD++;
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y) {
            fn_800F93A4(player, 0, 0, 1, 5);
            script->stateCD++;
        }
        break;
    case 2:
        if (--script->count9E < 0) {
            player->position184.z = 24800.0f;
            player->position184.y = 0.0f;
            player->referenceY = 0.0f;
            script->stepB4.x = 1500.0f;
            script->stepB4.x /= 80.0f;
            script->stepB4.z = (script->stepB4.z - player->transform.position.z) / 80.0f;
            fn_800F93A4(player, 2, 0, 1, 10);
            script->stateCD++;
        }
        break;
    case 3:
        player->position184.z = 24800.0f;
        fn_800E36CC(player);
        fn_800E36CC(player);
        script->count9C++;
        player->position184.x += script->stepB4.x;
        if (script->count9C == 30) {
            script->countA0 = 50;
            fn_800E28FC(0x04000000, 0, 0xFF, 50, 0);
            script->stateCD++;
        }
        break;
    case 4:
        player->position184.x += script->stepB4.x;
        if (--script->countA0 < 0) {
            script->state91++;
            script->count9C++;
            script->stateCD++;
        }
        break;
    }
}
