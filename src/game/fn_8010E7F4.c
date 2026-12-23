#include "game.h"

/* The animation block at 0xCC. */
typedef struct AnimState {
    u32 words[16];
} AnimState;

/* One of the 60 past states that fn_800FD5D8 and fn_800FD6DC keep at 0x112C, newest first. */
typedef struct PlayerEntry {
    AnimState anim;
    GameVec3 position;
    GameVec3 rotation;
    u8 pad58[0x64 - 0x58];
} PlayerEntry;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0xB0 - 0x93];
    f32 timerB0;
    u8 padB4[0xCC - 0xB4];
    AnimState animCC;
    u8 pad10C[0x2EC - 0x10C];
    f32 angle2EC;
    u8 pad2F0[0x7EC - 0x2F0];
    f32 value7EC;
    u8 pad7F0[0x1100 - 0x7F0];
    f32 value1100;
    u8 pad1104[0x1115 - 0x1104];
    u8 count1115;
    s16 index1116;
    u8 pad1118[0x112C - 0x1118];
    PlayerEntry entries112C[60];
} Player;

void fn_80003480(void);
void fn_800050EC(s32, s32, s32);
void fn_80005108(s32, s32);
s32 fn_80005378(s32, s32, f32);
GameWorldObject *fn_800C503C(int type, int a, u32 b, int c);
s32 fn_800E36CC(Player *);
void fn_800FA450(Player *, s32);
void fn_800FE8D8(Player *, s32, s32, s32, s32);

/* Handler for the player's state92 steps 0 to 5. Step 2 copies one entry of entries112C per call, from index 6 down
   to 0, over the player's animation block (animCC), position and y rotation. Step 3 spawns object 0x109, its fields
   chosen by angle2EC and count1115; step 4 goes back to step 1 until count1115 reaches 0. */
void fn_8010E7F4(Player *player)
{
    f32 dt = lbl_803381B0->value52484;
    GameWorldObject *object;

    player->value7EC = dt * player->value1100 * 1.8f;
    switch (player->state92) {
    case 0:
        player->count1115 = 3;
        player->index1116 = 7;
        player->flags8C &= ~0x8000;
        player->timerB0 = 5.0f;
        player->state92++;
        /* fall through */
    case 1:
        player->timerB0 -= dt;
        if (player->timerB0 > 0.0f) {
            break;
        }
        fn_800FA450(player, 3);
        fn_80005108(2, 1);
        player->state92++;
        /* fall through */
    case 2:
        player->index1116--;
        player->animCC = (player->entries112C + player->index1116)->anim;
        player->position60.x = player->entries112C[player->index1116].position.x;
        player->position60.y = player->entries112C[player->index1116].position.y;
        player->position60.z = player->entries112C[player->index1116].position.z;
        player->rotation6C.y = player->entries112C[player->index1116].rotation.y;
        fn_800E36CC(player);
        if (player->index1116 <= 0) {
            player->state92++;
        }
        break;
    case 3:
        fn_80005378(1, 10, 20.0f);
        if (player->angle2EC >= 1.5707964f) {
            if (player->count1115 > 1) {
                object = fn_800C503C(0x109, 1, player->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    object->value9C = 0.1f;
                    object->value230 = 50.0f;
                    object->value238 = -40.0f;
                    object->flagsD0 |= 8;
                }
            } else {
                object = fn_800C503C(0x109, 1, player->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    object->value9C = 0.1f;
                    object->value238 = -40.0f;
                    object->flagsD0 |= 0xC;
                }
            }
        } else {
            if (player->count1115 > 1) {
                object = fn_800C503C(0x109, 1, player->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    object->value9C = 0.1f;
                    object->value230 = 50.0f;
                    object->flagsD0 |= 8;
                }
            } else {
                object = fn_800C503C(0x109, 1, player->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    object->value9C = 0.1f;
                    object->flagsD0 |= 0xC;
                }
            }
        }
        player->timerB0 = 10.0f;
        player->state92++;
        /* fall through */
    case 4:
        if (player->timerB0 <= 0.0f) {
            player->count1115--;
            if (player->count1115 == 0) {
                fn_80003480();
                fn_800050EC(0, 3, 0);
                player->state92++;
            } else {
                player->index1116 = 7;
                player->timerB0 = 5.0f;
                player->state92 = 1;
            }
        }
        player->timerB0 -= dt;
        break;
    case 5:
        fn_800050EC(0, 3, 1);
        lbl_803381B0->flagsA80 &= ~0x00800000;
        player->flags8C |= 0x8000;
        fn_800FE8D8(player, 1, 20, 4, 0);
        break;
    }
}
