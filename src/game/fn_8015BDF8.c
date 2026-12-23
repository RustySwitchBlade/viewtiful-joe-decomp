#include "game.h"

/* The controller's own fields. */
typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer;
} StageCtl;

/* One element of the entity array at Game+0x4: the fields used here. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x94 - 0x90];
    u8 type94;
    u8 pad95[0x184 - 0x95];
    GameVec3 position184;
    u8 pad190[0x1270 - 0x190];
} StageEntity;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x4];
    StageEntity *entities;
    u8 pad8[0x38 - 0x8];
    u32 entityCount;
    u8 pad3C[0x124 - 0x3C];
    u32 flags124;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_80192CE4(s16);
void fn_8019CF9C(void *);

/* State 0 waits until the player is below y 100 with z at most 5100 and an entity of type 0x5D is between the
   player's z and 5670. States 1 to 3 put the player at (0, -200, 5050), move it 10 along z on each of 40 calls and
   call fn_80192CE4, then state 0 follows again. With flag 0x40 in Game+0x124 set it only calls fn_8019CF9C. */
void fn_8015BDF8(StageCtl *e)
{
    GameEntity *player = &lbl_802C6280;
    s16 i;

    if (GAME_WORDS->flags124 & 0x40) {
        fn_8019CF9C(e);
        return;
    }
    switch (e->state) {
    case 0:
        if (player->position184.z <= 5100.0f && player->position184.y < 100.0f) {
            for (i = 0; i < GAME_WORDS->entityCount; i++) {
                StageEntity *entity = &GAME_WORDS->entities[i];
                if ((entity->flags8C & 3) == 3 && entity->type94 == 0x5D
                    && player->position184.z <= entity->position184.z && entity->position184.z <= 5670.0f) {
                    e->state++;
                    break;
                }
            }
        }
        break;
    case 1:
        fn_8018A344(1, 0);
        player->flags8C &= ~0xD000;
        player->limit2E0 = 32000.0f;
        player->position184.x = 0.0f;
        player->position184.y = -200.0f;
        player->position184.z = 5050.0f;
        player->transform.rotation.y = 0.0f;
        fn_800F93A4(player, 6, 0, 0, 6);
        player->value7EC = 34.0f;
        e->timer = 0;
        e->state++;
        break;
    case 2:
        player->position184.z += 10.0f;
        if (++e->timer >= 40) {
            e->state++;
        }
        break;
    case 3:
        fn_80192CE4(120);
        fn_8018A744(e, 0);
        e->state = 0;
        break;
    }
}
