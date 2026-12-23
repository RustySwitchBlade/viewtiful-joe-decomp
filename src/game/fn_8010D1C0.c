#include "game.h"

typedef struct PartEntry {
    u16 id;
    u8 pad2[0x12];
    u32 size14;
} PartEntry;

typedef struct PartModel {
    s32 value0;
    u32 value4;
    s32 id;
    u8 padC[0x2C - 0xC];
} PartModel;

typedef struct Resource {
    u8 pad0[0xC];
    void *data;
} Resource;

/* The Game fields this function touches, by offset. */
typedef struct GameView {
    u8 pad0[0x14C];
    GameVec3 position14C;
    u8 pad158[0x15D - 0x158];
    u8 index15D;
    u8 pad15E[0x5AC - 0x15E];
    PartEntry *entry5AC;
    u8 pad5B0[0x52478 - 0x5B0];
    f32 value52478;
} GameView;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x184];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x2D4 - 0x19C];
    f32 value2D4;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x77C - 0x2F0];
    Resource *resource77C;
    u8 pad780[0xB28 - 0x780];
    void *handleB28;
} Player;

#define GAME ((GameView *)lbl_803381B0)

extern PartModel lbl_80226390[];

void fn_8019D3E8(void *);
Resource *fn_800E2DF8(s32 flags, u32 size);
s32 fn_801A4FD4(Player *player, PartModel *model, s32 extraSize, PartEntry *entry, void *buffer);
void fn_8010F5F8(Player *player);
/* The place of the first f32 among the integer parameters decides the order of the argument loads. */
void *fn_800E6EAC(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, Player *owner);
GameEntity *fn_800F47C8(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *link, Player *player, int mode);
void fn_800FE8C0(Player *player, int a, int b);

/* Sets up the player: takes its record from lbl_80226390 by Game+0x15D, builds its model from the entry at
   Game+0x5AC in a heap block of the size that entry gives,
   sets its position (x 0) and y angle from the vector at Game+0x14C, and Game+0x52478 to 1. For indices 0, 6 and 7
   it also keeps the result of fn_800E6EAC in handleB28; for index 8 it links two entities from fn_800F47C8 to the
   player. */
void fn_8010D1C0(void)
{
    Player *player = (Player *)&lbl_802C6280;
    PartModel *model = &lbl_80226390[(s8)GAME->index15D];
    GameEntity *entity;

    fn_8019D3E8(player);
    player->resource77C = fn_800E2DF8(0, GAME->entry5AC->size14);
    fn_801A4FD4(player, model, GAME->entry5AC->size14, GAME->entry5AC, player->resource77C->data);
    player->position184.x = 0.0f;
    player->position184.y = GAME->position14C.y;
    player->position184.z = GAME->position14C.z;
    player->value2D4 = GAME->position14C.y;
    player->rotation190.x = 0.0f;
    player->rotation190.y = GAME->position14C.x;
    player->rotation190.z = 0.0f;
    player->angle2EC = GAME->position14C.x;
    GAME->value52478 = 1.0f;
    if (GAME->index15D != 4) {
        fn_8010F5F8(player);
    }
    if (GAME->index15D == 0) {
        player->handleB28 = fn_800E6EAC(-1, 7, 0, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, player);
    }
    if (GAME->index15D == 6) {
        player->handleB28 = fn_800E6EAC(-1, 7, 6, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, player);
    }
    if (GAME->index15D == 7) {
        player->handleB28 = fn_800E6EAC(-1, 7, 7, 0, 0.0f, 0, 0.0f, 0.0f, 0.0f, player);
    }
    if (GAME->index15D == 8) {
        entity = fn_800F47C8(-1, 7, 0x49, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0);
        if (entity != NULL) {
            fn_800EA618(&entity->unk250, player, 2);
        }
        entity = fn_800F47C8(-1, 7, 0x4A, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0);
        if (entity != NULL) {
            fn_800EA618(&entity->unk250, player, 1);
        }
    }
    fn_800FE8C0(player, 0, 0);
}
