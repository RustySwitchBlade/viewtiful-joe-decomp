#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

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
void fn_800FE1A8(void *);
s32 fn_800C4C4C(void *);

void fn_800C7210(void *effect)
{
    u8 *player = (u8 *)&lbl_802C6280;
    Cell *cell = (Cell *)((u8 *)effect + 0x114);

    PSVECAdd((Vec3 *)((u8 *)effect + 0x74), (Vec3 *)((u8 *)effect + 0x80), (Vec3 *)((u8 *)effect + 0x74));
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
    if (cell->follow) {
        fn_800FE1A8(effect);
    }
    if (fn_800C4C4C(effect) == 1) {
        AT(u32, effect, 0xD0) |= 1;
    }
}
