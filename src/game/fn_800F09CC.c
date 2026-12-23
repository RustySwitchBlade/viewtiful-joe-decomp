#include "game.h"
#include "game_entity.h"
#include "game_math.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef f32 Mtx34[3][4];

void PSMTXTrans(Mtx34, f32, f32, f32);
void PSMTXRotRad(Mtx34, char, f32);
void PSMTXConcat(Mtx34, Mtx34, Mtx34);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);

void fn_800F09CC(GameEntity *e)
{
    GameVec3 offset;
    Mtx34 toCenter;
    Mtx34 rotation;
    Mtx34 back;
    GameVec3 *direction;
    GameVec3 *position = &AT(GameVec3, e, 0x60);

    AT(u32, e, 0x178) |= 0x42;
    PSMTXTrans(toCenter, -0.5f, -0.5f, 0.0f);
    PSMTXRotRad(rotation, 'y', 3.1415927f);
    PSMTXTrans(back, 0.5f, 0.5f, 0.0f);
    PSMTXConcat(rotation, toCenter, AT(Mtx34, e, 0x27C));
    PSMTXConcat(back, AT(Mtx34, e, 0x27C), AT(Mtx34, e, 0x27C));
    direction = (GameVec3 *)((u8 *)lbl_803381B0 + 0x1B74);
    AT(f32, e, 0x70) = 3.1415927f;
    AT(GameVec3, e, 0x60) = lbl_802C6280.vector19C;
    PSVECScale(direction, &offset, 10.0f);
    PSVECAdd(position, &offset, position);
}
