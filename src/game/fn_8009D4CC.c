#include "game.h"

/* The game's flag words at 0xA90, indexed by bit number. */
typedef struct FlagWords {
    u8 pad0[0xA90];
    u32 flagsA90[2];
} FlagWords;

#define FLAGS ((FlagWords *)lbl_803381B0)

void fn_800A3FB8(GameEntity *entity, s32 a);
void *fn_800C513C(s32 type, s32 a, GameVec3 *position);
void fn_800C52FC(void *object, u32 flags, s32 a, s32 b, s32 c, f32 x, f32 y, f32 z, f32 w);
void fn_800FE8C0(GameEntity *entity, s32 a, s32 b);
s32 fn_80129D10(s32 a, s32 b);
void fn_801921F0(GameEntity *entity, s32 a, GameVec3 *position, s32 *types, s32 count);

/* Returns early through fn_800FE8C0 in state95 2 or 3 while valueFAC is positive. Otherwise sets the game flag bit
   numbered countA2, raises the entity by 100, hands one of two object type lists to fn_801921F0 (typesB for state94
   0xB6), creates object 0x126 at vector19C (150 higher in state95 0) and ends in fn_800A3FB8. */
void fn_8009D4CC(GameEntity *entity)
{
    GameVec3 position;
    s32 typesA[8] = {0x2ED, 0x2EE, 0x2EF, 0x2F0, 0x2ED, 0x2EE, 0x2EF, 0x2F0};
    s32 typesB[8] = {0x348, 0x349, 0x34A, 0x34B, 0x348, 0x349, 0x34A, 0x34B};
    s32 *types;
    void *object;

    switch (entity->state95) {
    case 2:
    case 3:
        if (entity->valueFAC > 0) {
            fn_800FE8C0(entity, 1, 0);
            return;
        }
        break;
    }
    FLAGS->flagsA90[entity->countA2 >> 5] |= 0x80000000 >> (entity->countA2 & 31);
    fn_80129D10(1, 0x11);
    types = typesA;
    if (entity->state94 == 0xB6) {
        types = typesB;
    }
    position.x = entity->transform.position.x;
    position.y = entity->transform.position.y += 100.0f;
    position.z = entity->transform.position.z;
    if (entity->state95 == 2) {
        fn_801921F0(entity, 1, &position, types, 8);
    } else {
        fn_801921F0(entity, 0, &position, types, 8);
    }
    position = entity->vector19C;
    if (entity->state95 == 0) {
        position.x += 0.0f;
        position.y += 150.0f;
        position.z += 0.0f;
    }
    object = fn_800C513C(0x126, 0, &position);
    if (object != NULL) {
        fn_800C52FC(object, 0x8000, 0xFD, 8, 2, 1.0f, 5.0f, 0.0f, 0.0f);
    }
    fn_800A3FB8(entity, 1);
}
