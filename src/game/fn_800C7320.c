#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

typedef struct Cell {
    u8 pad0[4];
    f32 x;
    f32 y;
    u8 padC[0x11 - 0xC];
    u8 follow;
    u8 pad12[2];
    u8 front;
} Cell;

void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);
void fn_800F89C4(Mtx34, Vec3);

void fn_800C7320(void *effect)
{
    Vec3 delta;
    Mtx34 mtx;
    u8 *player = (u8 *)&lbl_802C6280;
    Cell *cell = (Cell *)((u8 *)effect + 0x114);

    if (cell->front) {
        AT(f32, effect, 0x40) = cell->x + (s8)player[0x28FC];
    } else {
        AT(f32, effect, 0x40) = cell->x + (s8)player[0x2900];
    }
    AT(f32, effect, 0x44) = cell->y;
    if (cell->front) {
        AT(f32, effect, 0x44) += (s8)player[0x28FD];
    } else {
        AT(f32, effect, 0x44) += (s8)player[0x2901];
    }
    fn_800F89C4(mtx, AT(Vec3, effect, 0x74));
    PSMTXMultVec(mtx, (Vec3 *)((u8 *)effect + 0x58), &delta);
    PSVECAdd((Vec3 *)((u8 *)effect + 0x40), &delta, (Vec3 *)((u8 *)effect + 0x40));
    PSVECAdd((Vec3 *)((u8 *)effect + 0x74), (Vec3 *)((u8 *)effect + 0x80), (Vec3 *)((u8 *)effect + 0x74));
    AT(f32, effect, 0x98) += AT(f32, effect, 0x9C);
    AT(f32, effect, 0xB4) *= AT(f32, effect, 0xC4);
    if (AT(f32, effect, 0xB4) < 1.0f ||
        (AT(f32, effect, 0xA8) < 1.0f && AT(f32, effect, 0xAC) < 1.0f && AT(f32, effect, 0xB0) < 1.0f)) {
        AT(u32, effect, 0xD0) |= 1;
    }
}
