#include "game.h"

typedef struct ListActor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x174 - 0x90];
    u32 flags174;
    u8 pad178[0x250 - 0x178];
    s32 value250;
    u8 pad254[0x2D0 - 0x254];
    u32 area2D0;
    u8 pad2D4[0x790 - 0x2D4];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    u8 pad7AC[0x1270 - 0x7AC];
} ListActor;

typedef struct ListEnemy {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x174 - 0x90];
    u32 flags174;
    u8 pad178[0x250 - 0x178];
    s32 value250;
    u8 pad254[0x2D0 - 0x254];
    u32 area2D0;
    u8 pad2D4[0xA88 - 0x2D4];
} ListEnemy;

typedef struct ListWork {
    u8 pad0[4];
    ListActor *actors;
    ListEnemy *enemies;
    u8 padC[0x38 - 0xC];
    u32 actorCount;
    u32 enemyCount;
    u8 pad40[0xAF0 - 0x40];
    u32 areaBits[8];
} ListWork;

#define WORK ((ListWork *)lbl_803381B0)

void fn_8019C7CC(ListEnemy *enemy);

void fn_8018B024(void)
{
    ListActor *actor;
    ListEnemy *enemy;

    for (actor = WORK->actors; actor < WORK->actors + WORK->actorCount; actor++) {
        if ((actor->flags8C & 1) && actor->area2D0 != 0xFF &&
            (WORK->areaBits[actor->area2D0 >> 5] & (0x80000000 >> (actor->area2D0 & 31))) &&
            !(actor->flags790 & 0x4000) && actor->value250 == 0) {
            actor->flags7A8 |= 0x80000000;
            actor->flags174 |= 0x00400000;
        }
    }
    for (enemy = WORK->enemies; enemy < WORK->enemies + WORK->enemyCount; enemy++) {
        if ((enemy->flags8C & 1) &&
            (WORK->areaBits[enemy->area2D0 >> 5] & (0x80000000 >> (enemy->area2D0 & 31))) &&
            enemy->value250 == 0) {
            enemy->flags174 |= 0x00400000;
            fn_8019C7CC(enemy);
        }
    }
}
