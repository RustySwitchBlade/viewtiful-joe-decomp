#include "game.h"

/* Fields of GameEntity by offset; game_entity.h does not name them all. */
typedef struct Entity {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 state94;
    u8 pad95[0x9E - 0x95];
    s16 value9E;
    s16 countA0;
    s16 countA2;
    u8 padA4[0x184 - 0xA4];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x1D8 - 0x198];
    GameVec3 rotation1D8;
    u8 pad1E4[0x2EC - 0x1E4];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    GameWorldObject *object774;
    u8 pad778[0x790 - 0x778];
    u32 flags790;
    u8 pad794[0x7A8 - 0x794];
    u32 flags7A8;
    u8 pad7AC[0x7C4 - 0x7AC];
    GameVec3 vector7C4;
    u8 pad7D0[0x105E - 0x7D0];
    u8 value105E;
} Entity;

void fn_800FE8C0(Entity *, s32, s32);
void fn_800FE8D8(Entity *, s32, s32, s32, s32);

/* Changes some flag bits, clears three halfwords and vector7C4, and sets angle194, rotation1D8.y and angle2EC
   to pi if position184.z is above the player's, else to 0. Calls fn_800FE8C0 (1, 1); a state94 of 0xB or 8 is
   followed by a further call. */
void fn_8018B92C(Entity *entity)
{
    GameEntity *player = &lbl_802C6280;
    GameVec3 zero = {0.0f, 0.0f, 0.0f};

    entity->flags7A8 &= ~0x11;
    if (entity->value105E != 0xB && entity->value105E != 0xC) {
        entity->flags7A8 |= 1;
    }
    entity->flags8C |= 0xB000;
    entity->flags8C &= ~0x10100000;
    if (!(lbl_803381B0->flagsA70 & 0x8000010) && entity->object774 != NULL) {
        entity->object774->flagsD0 &= ~0x1000;
    }
    entity->value9E = 0;
    entity->countA0 = 0;
    entity->countA2 = 0;
    entity->vector7C4 = zero;
    fn_800FE8C0(entity, 1, 1);
    entity->flags790 &= ~0x10;
    if (entity->position184.z > player->position184.z) {
        entity->angle2EC = entity->angle194 = entity->rotation1D8.y = GAME_PI;
    } else {
        entity->angle2EC = entity->angle194 = entity->rotation1D8.y = 0.0f;
    }
    if (entity->state94 == 0xB) {
        fn_800FE8C0(entity, 1, 0);
        entity->state93 = 3;
    }
    if (entity->state94 == 8) {
        fn_800FE8D8(entity, 1, 0xC, 2, 0);
    }
}
