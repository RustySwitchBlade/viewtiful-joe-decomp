#include "game.h"
#include "game_entity.h"

/* One 0x1270-byte entry of the game's entity list; only the fields used here are named. */
typedef struct {
    GameTransform transform;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x1042 - 0x90];
    u8 value1042;
    u8 value1043;
    f32 value1044;
    u8 pad1048[0x1270 - 0x1048];
} Actor;

typedef struct {
    u8 pad0[0x4];
    Actor* actors;
    u8 pad8[0x38 - 0x8];
    u32 actorCount;
} EntityLists;

#define LISTS ((EntityLists*)lbl_803381B0)

extern float sqrtf(float x);
f32 fn_800E90EC(const GameVec3* a, const GameVec3* b);

/* Lists the entities that have bits 1 and 2 of flags8C set and bit 0x100000 clear, sorts them by their distance from the
   player in the x-z plane, then by height, swapping neighbours only when more than 180 apart, and numbers them
   (value1042) within groups. A group starts at each entity more than 180 from the last group's first one in y; those
   with a larger z than the player (value1043 is 0) and the others are numbered separately. The player gets the last
   group's two counts. */
void fn_800A3BF0(void) {
    GameEntity* player = &lbl_802C6280;
    Actor* list[0x38];
    Actor* actor;
    Actor* a;
    Actor* b;
    u8 countA = 0;
    u8 countB = 0;
    s16 count = 0;
    s16 i;
    s16 j;
    u32 actorCount = LISTS->actorCount;
    f32 y;

    for (actor = LISTS->actors; actor < LISTS->actors + actorCount; actor++) {
        if ((actor->flags8C & 0x100003) == 3) {
            actor->value1044 = sqrtf(fn_800E90EC(&player->transform.position, &actor->transform.position));
            if (player->transform.position.z < actor->transform.position.z) {
                actor->value1043 = 0;
            } else {
                actor->value1043 = 1;
            }
            list[count] = actor;
            count++;
        }
    }
    for (i = count - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            a = list[j];
            b = list[j + 1];
            if (a->value1044 > b->value1044) {
                list[j] = b;
                list[j + 1] = a;
            }
        }
    }
    for (i = count - 1; i > 0; i--) {
        for (j = 0; j < i; j++) {
            a = list[j];
            b = list[j + 1];
            if (a->transform.position.y > b->transform.position.y + 180.0f) {
                list[j] = b;
                list[j + 1] = a;
            }
        }
    }
    y = 65535.0f;
    for (j = 0; j < count; j++) {
        actor = list[j];
        if (y > actor->transform.position.y + 180.0f || y < actor->transform.position.y - 180.0f) {
            y = actor->transform.position.y;
            countA = 0;
            countB = 0;
        }
        if (actor->value1043 == 0) {
            actor->value1042 = countA;
            countA++;
        } else {
            actor->value1042 = countB;
            countB++;
        }
    }
    player->value2936 = countB;
    player->value2937 = countA;
}
