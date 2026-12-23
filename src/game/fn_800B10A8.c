#include "game.h"
#include "game_entity.h"

/* The trail object fn_800B1524 updates, with the fields used here; as there, its owner is
   read through the same struct. */
typedef struct Beam Beam;
struct Beam {
    u8 pad0[0x60];
    GameVec3 pos;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x268 - 0x90];
    GameVec3 prev;
    u8 pad274[0x794 - 0x274];
    s8 side;
    u8 pad795[0x7AC - 0x795];
    GameVec3 aim;
    u8 pad7B8[0x831 - 0x7B8];
    u8 value831;
    u8 pad832[0x9B4 - 0x832];
    s16 flags9B4;
    u8 pad9B6[0xFAC - 0x9B6];
    s16 valueFAC;
    u8 padFAE[0x1068 - 0xFAE];
    Beam *partner;
};

Beam *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, u8, u8);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);

/* Creates a trail object of the given type for owner, turned a quarter turn from it, sets
   its position and, by the type, its aim (1 to 7) or prev, from which fn_800B1524 computes
   the aim (8 to 11), and links the two objects to each other. */
Beam *fn_800B10A8(Beam *owner, s32 type)
{
    Beam *beam = fn_8009F3C4(-1, 0x92B007, 0xA9, type, 0xFF, 0.0f, owner->pos.x, owner->pos.y, owner->pos.z, 0x202,
                             owner->value831, owner->side);

    if (beam != NULL) {
        beam->valueFAC = 1;
        beam->rotation.y = owner->rotation.y - 1.5707964f;
        while (beam->rotation.y >= 3.1415927f) {
            beam->rotation.y -= 6.2831855f;
        }
        while (beam->rotation.y <= -3.1415927f) {
            beam->rotation.y += 6.2831855f;
        }
        switch (type) {
        case 1:
            beam->aim = lbl_802C6280.transform.position;
            beam->aim.y = lbl_802C6280.referenceY;
            owner->aim = beam->aim;
            beam->pos = owner->pos;
            beam->pos.y += 115.0f;
            break;
        case 2:
        case 3:
        case 4:
        case 5:
            beam->aim = owner->aim;
            beam->pos = owner->pos;
            beam->pos.y += 115.0f;
            break;
        case 6:
            beam->aim = owner->pos;
            owner->aim.y = -20.0f;
            beam->pos = owner->pos;
            beam->pos.y += 185.0f;
            break;
        case 7: {
            GameVec3 position = owner->pos;
            position.y += 80.0f;
            position.z -= 50.0f;
            fn_800067D0(owner->side, 0x80000, &position, NULL, NULL, &beam->pos, NULL, 0);
            fn_800067D0(owner->side, 0x80000, &owner->aim, NULL, NULL, &beam->aim, NULL, 0);
            beam->flags8C &= ~0x40000;
            break;
        }
        case 8:
        case 9:
        case 10:
        case 11: {
            GameVec3 position = owner->pos;
            position.y += 80.0f;
            position.z -= 50.0f;
            fn_800067D0(owner->side, 0x80000, &position, NULL, NULL, &beam->pos, NULL, 0);
            beam->prev = owner->aim;
            beam->flags8C &= ~0x40000;
            break;
        }
        }
        beam->partner = owner;
        owner->partner = beam;
        owner->flags9B4 |= 4;
    }
    return beam;
}
