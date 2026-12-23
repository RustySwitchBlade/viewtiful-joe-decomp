#include "game.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    GameVec3 rotation6C;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 state93;
    u8 pad94[0x25C - 0x94];
    GameVec3 position25C;
    u8 pad268[0x2EC - 0x268];
    f32 angle2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
    u8 pad7AC[0x7B4 - 0x7AC];
    f32 value7B4;
    u8 pad7B8[0x7E7 - 0x7B8];
    u8 state7E7;
    u32 flags7E8;
    f32 value7EC;
    f32 value7F0;
    u8 pad7F4[0x830 - 0x7F4];
    u8 value830;
    u8 pad831[0xFB0 - 0x831];
    GameEntity *entityFB0;
    u8 padFB4[0x10D2 - 0xFB4];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[0x10D8 - 0x10D6];
    f32 value10D8;
    u8 pad10DC[0x10E0 - 0x10DC];
    s16 value10E0;
    u8 pad10E2[0x10FC - 0x10E2];
    s16 value10FC;
    s16 value10FE;
    u8 pad1100[0x28A0 - 0x1100];
    f32 value28A0;
    s16 value28A4;
    u8 value28A6;
    u8 value28A7;
    u8 pad28A8[0x28F6 - 0x28A8];
    s16 value28F6;
} Player;

/* A field of Game that game.h does not name. */
typedef struct GameView {
    u8 pad0[0xE4];
    s16 valueE4;
} GameView;

#define G ((GameView *)lbl_803381B0)

extern u32 lbl_8026E958[];

void fn_800D73B8(s32);
s32 fn_800E36CC(Player *);
void fn_800F89C4(GameMatrix m, GameVec3 angles);
void fn_800F93A4(Player *, s32, s32, s32, s32);
void fn_800F9DD4(s32);
void fn_800FE634(Player *, s32);
void fn_800FE8C0(Player *, s32, s32);
void fn_800FE8D8(Player *, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8019BF80(s32);
void PSMTXMultVec(GameMatrix m, GameVec3 *in, GameVec3 *out);

/* Handler for the player's state92 steps 0 to 6. The early steps turn the player and entityFB0 to opposite
   y rotations (0 and pi) and copy entityFB0's y and z position; step 6, also entered from step 3 when
   entityFB0's kind90 is 2, places the player at an offset rotated with entityFB0 and sets its new state. */
void fn_8010CA54(Player *player)
{
    f32 dt = lbl_803381B0->value52484;
    GameEntity *entity = player->entityFB0;

    switch (player->state92) {
    case 0:
        fn_80129D10(0, 0x19);
        fn_800F93A4(player, 0x70, 0, 0x400, 0);
        fn_800FE634(player, 0);
        player->value28F6 = 1;
        fn_800D73B8(0);
        player->flags7A8 &= ~1;
        player->state7E7 = 0;
        player->flags7E8 = 0;
        player->value7EC = 0.0f;
        player->value7F0 = 0.0f;
        player->value10FC = 0;
        player->value10FE = 0;
        player->value10D2 = 0;
        player->value10D4 = 0;
        player->value10D8 = 0.0f;
        player->value28A4 = 0;
        player->value28A6 = 0;
        player->value28A0 = 1.0f;
        player->value28A7 = 0;
        player->flags8C |= 0x2000000;
        player->value830 = 0x80;
        lbl_803381B0->flagsA78 &= ~0x40000000;
        lbl_803381B0->flagsA80 &= ~0x10000000;
        if (entity->transform.rotation.y < 1.5707964f) {
            player->rotation6C.y = player->angle2EC = 3.1415927f;
            entity->transform.rotation.y = 0.0f;
        } else {
            player->rotation6C.y = player->angle2EC = 0.0f;
            entity->transform.rotation.y = 3.1415927f;
        }
        fn_8019BF80(12);
        player->value10E0 = 10;
        player->position60.z = entity->transform.position.z;
        player->state92++;
        player->state93 = 0;
        /* fall through */
    case 1:
        if (fn_800E36CC(player)) {
            player->state92++;
        }
        player->position60.y = entity->transform.position.y;
        player->value7EC = dt * 1.8f;
        break;
    case 2:
        fn_800F93A4(player, 0x71, 0, 0x401, 0);
        if (entity->transform.rotation.y < 1.5707964f) {
            player->rotation6C.y = player->angle2EC = 3.1415927f;
            entity->transform.rotation.y = 0.0f;
        } else {
            player->rotation6C.y = player->angle2EC = 0.0f;
            entity->transform.rotation.y = 3.1415927f;
        }
        player->position60.z = entity->transform.position.z;
        player->state92++;
        /* fall through */
    case 3:
        if (lbl_8026E958[0] & 0x0F0F000F) {
            player->value10E0--;
        }
        if (fn_800E36CC(player)) {
            if (player->value10E0 <= 0) {
                player->state92++;
            } else {
                player->state92 = 2;
                player->state93++;
                if (player->state93 > 1) {
                    fn_800F9DD4(100);
                    if (G->valueE4 <= 0) {
                        player->state92 = 4;
                    } else {
                        player->state93 = 0;
                    }
                }
            }
        }
        player->position60.y = entity->transform.position.y;
        player->value7EC = dt * 1.8f;
        if (entity->kind90 != 2) {
            break;
        }
        if (entity->transform.rotation.y < 1.5707964f) {
            player->rotation6C.y = player->angle2EC = 3.1415927f;
            entity->transform.rotation.y = 0.0f;
        } else {
            player->rotation6C.y = player->angle2EC = 0.0f;
            entity->transform.rotation.y = 3.1415927f;
        }
        player->position60.z = entity->transform.position.z;
        goto release;
    case 4:
        fn_800F93A4(player, 0x72, 0, 0x10, 0);
        if (entity->transform.rotation.y < 1.5707964f) {
            player->rotation6C.y = player->angle2EC = 3.1415927f;
            entity->transform.rotation.y = 0.0f;
        } else {
            player->rotation6C.y = player->angle2EC = 0.0f;
            entity->transform.rotation.y = 3.1415927f;
        }
        player->position60.z = entity->transform.position.z;
        player->state92++;
        /* fall through */
    case 5:
        if (fn_800E36CC(player)) {
            player->state92++;
        }
        player->position60.y = entity->transform.position.y;
        player->value7EC = dt * 1.8f;
        break;
    case 6:
    release: {
        GameMatrix matrix;
        GameVec3 offset;

        fn_800F93A4(player, 0x45, 0, 0x80000400, 3);
        offset.x = -5.4f;
        offset.y = 110.5f;
        offset.z = -76.4f;
        fn_800F89C4(matrix, entity->transform.rotation);
        PSMTXMultVec(matrix, &offset, &offset);
        player->position60.x = entity->transform.position.x + offset.x;
        player->position60.y = entity->transform.position.y + offset.y;
        player->position60.z = entity->transform.position.z + offset.z;
        player->position25C.x = entity->transform.position.x;
        player->position25C.y = entity->transform.position.y;
        player->position25C.z = entity->transform.position.z;
        player->flags8C &= ~0x2000000;
        player->flags7A8 |= 1;
        player->flags7E8 = 0x80000100;
        player->value7EC = 20.0f;
        player->value7F0 = 0.0f;
        player->state7E7 = 1;
        player->value7B4 = -12.0f;
        if (entity->transform.rotation.y < 1.5707964f) {
            player->rotation6C.y = player->angle2EC = 0.0f;
        } else {
            player->rotation6C.y = player->angle2EC = 3.1415927f;
        }
        fn_8019BF80(12);
        fn_800FE8D8(player, 2, 2, 1, 0);
        if (G->valueE4 <= 0) {
            fn_800FE8C0(player, 3, 0);
        }
        break;
    }
    }
}
