#include "game.h"
#include "game_entity.h"

typedef struct StartPoint {
    GameVec3 position;
    f32 valueC;
} StartPoint;

/* Part of fn_8011B954's record for a stage and area. */
typedef struct StageRecord {
    u8 pad0[0x8];
    GameVec3 position;
    u8 pad14[0x18 - 0x14];
} StageRecord;

/* The player fields this function touches, by offset. */
typedef struct Player {
    u8 pad0[0x60];
    GameVec3 position60;
    u8 pad6C[0x184 - 0x6C];
    GameVec3 position184;
    u8 pad190[0x194 - 0x190];
    f32 value194;
    u8 pad198[0x1B4 - 0x198];
    GameVec3 position1B4;
    u8 pad1C0[0x25C - 0x1C0];
    GameVec3 position25C;
    u8 pad268[0x2D4 - 0x268];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 value2EC;
    u8 pad2F0[0x830 - 0x2F0];
    u8 state830;
} Player;

/* The bytes of Game this function touches, by offset. */
typedef struct GameWork {
    u8 pad0[0x57C];
    s8 value57C;
    u8 pad57D[0xC8C - 0x57D];
    s8 modeC8C;
    s8 modeC8D;
} GameWork;

#define WORK ((GameWork *)lbl_803381B0)

extern StartPoint *lbl_80227EC4[][7];
extern StageRecord *lbl_8023B7C4[];

/* Puts the player at a start point of the current stage and area: number value57C + 1 of the list in lbl_80227EC4, or,
   without a start point, the position in the stage's record. */
void fn_80112794(void)
{
    Player *player = (Player *)&lbl_802C6280;
    StartPoint *start = NULL; /* never read, but with index = 0 it gives the original's zero register */
    StageRecord *record;
    GameVec3 position;
    f32 value;
    s16 index = 0;

    if (WORK->value57C == -1) {
        index = 0;
    } else {
        index = WORK->value57C + 1;
    }
    start = lbl_80227EC4[WORK->modeC8C][WORK->modeC8D] + index;
    if (start != NULL) {
        position = start->position;
        value = start->valueC;
    } else {
        record = lbl_8023B7C4[WORK->modeC8C] + WORK->modeC8D;
        position.x = 0.0f;
        position.y = record->position.y;
        position.z = record->position.z;
        value = record->position.x;
    }
    player->position25C = player->position60 = player->position1B4 = player->position184 = position;
    player->state830 = 0;
    player->value194 = value;
    player->value2EC = value;
    player->referenceY = player->position184.y;
}
