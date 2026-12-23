/* Spawns an object at a fixed offset from the object at value84 for each zero word among the first two of
   the entity's 0xFB8 array, then one at a partly random offset for each zero word among all six. Then sets
   0x80000000 in the entity's flags7A8 and clears 0x80000000 in owner1060's flagsA14 and 0x20 in its flags7A8. */
#include "game.h"

/* Entity array game_entity.h does not name, seen as a second view. */
typedef struct {
    u8 pad0[0xFB8];
    s32 linksFB8[6];
} LinkEntity;
#define LINKS(e) (((LinkEntity *)(e))->linksFB8)

s32 fn_80129D10(s32, s32);
GameEntity *fn_8019D610(u32 id, int a);
void PSMTXMultVec(GameEntity *owner, GameVec3 *pos, GameVec3 *out);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
u32 fn_8019D630(void);
f32 fn_8019D6A4(void);
f32 fn_8019D704(void);

#define RAND_ANGLE(x) ((f32)(x) * 360.0f * (1.0f / 4096.0f))
#define RAND() fn_8019D630()

void fn_800904C4(GameEntity *e) {
    GameVec3 pos;
    GameVec3 offsets[2] = {{0.0f, 200.0f, 0.0f}, {0.0f, 35.0f, 0.0f}};
    f32 scales[2] = {1.15f, 1.2f};
    GameEntity *owner = fn_8019D610(e->value84, 0);
    GameWorldObject *o;
    s16 i;

    for (i = 0; i <= 1; i++) {
        if (LINKS(e)[i] == 0) {
            pos.x = owner->transform.position.x + offsets[i].x;
            pos.y = owner->transform.position.y + offsets[i].y;
            pos.z = owner->transform.position.z + offsets[i].z;
            PSMTXMultVec(owner, &pos, &pos);
            o = fn_800C513C(i + 0x2E9, 2, &pos);
            if (o != NULL) {
                o->position90.z = scales[i];
                o->vector74.y -= 1.57079637f;
                o->flagsD0 |= 0x80;
                o->valueC4 = 0.94f;
                o->value70 = -1.0f;
                o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
                o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
                o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                o->vector58.z = fn_8019D704() * 10.0f;
                o->vector58.x = fn_8019D704() * 10.0f;
            }
        }
    }
    for (i = 0; i <= 5; i++) {
        if (LINKS(e)[i] == 0) {
            pos.x = owner->transform.position.x;
            pos.y = owner->transform.position.y + fn_8019D704() * 50.0f + 100.0f;
            pos.z = owner->transform.position.z + fn_8019D704() * 20.0f;
            PSMTXMultVec(owner, &pos, &pos);
            o = fn_800C513C((RAND() & 1) + 0x2EB, 2, &pos);
            if (o != NULL) {
                o->position90.z = fn_8019D6A4() * 0.5f + 1.0f;
                o->vector74.y -= 1.57079637f;
                o->flagsD0 |= 0x80;
                o->valueC4 = 0.94f;
                o->value70 = -1.0f;
                o->value88 = RAND_ANGLE((u8)(RAND() % 6) - 3);
                o->value84 = RAND_ANGLE((s32)(RAND() & 3) - 2);
                o->vector58.y = (fn_8019D6A4() + 1.0f) * 10.0f;
                o->vector58.z = fn_8019D704() * 10.0f;
                o->vector58.x = fn_8019D704() * 10.0f;
            }
        }
    }
    fn_80129D10(1, 0x22);
    e->flags7A8 |= 0x80000000;
    e->owner1060->flagsA14 &= 0x7FFFFFFF;
    e->owner1060->flags7A8 &= ~0x20;
}
