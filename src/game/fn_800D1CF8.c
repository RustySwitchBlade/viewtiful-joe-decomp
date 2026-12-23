#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;
typedef f32 Mtx34[3][4];

void fn_800F89C4(Mtx34, Vec3);
void PSMTXMultVec(Mtx34, Vec3 *, Vec3 *);
void PSVECAdd(Vec3 *, Vec3 *, Vec3 *);

void fn_800D1CF8(void *effect)
{
    f32 *v = (f32 *)((u8 *)effect + 0x114);
    Vec3 *position = (Vec3 *)((u8 *)effect + 0x74);
    Vec3 out;
    Mtx34 m;
    u8 *player = (u8 *)&lbl_802C6280;
    AT(f32, effect, 0x40) = v[1] + (s8)player[0x2900];
    AT(f32, effect, 0x44) = v[2];
    AT(f32, effect, 0x44) += (s8)player[0x2901];
    fn_800F89C4(m, *position);
    PSMTXMultVec(m, (Vec3 *)((u8 *)effect + 0x58), &out);
    PSVECAdd((Vec3 *)((u8 *)effect + 0x40), &out, (Vec3 *)((u8 *)effect + 0x40));
    PSVECAdd(position, (Vec3 *)((u8 *)effect + 0x80), position);
    AT(f32, effect, 0x98) += AT(f32, effect, 0x9C);
    AT(f32, effect, 0xB4) *= AT(f32, effect, 0xC4);
    if (AT(f32, effect, 0xB4) < 1.0f
        || (AT(f32, effect, 0xA8) < 1.0f && AT(f32, effect, 0xAC) < 1.0f && AT(f32, effect, 0xB0) < 1.0f)) {
        AT(u32, effect, 0xD0) |= 1;
    }
}

void fn_800D1E58(void *effect)
{
    f32 *v = (f32 *)((u8 *)effect + 0x114);
    Vec3 target;
    u8 step = AT(u8, effect, 0xA7);
    target.x = v[5];
    target.y = v[6];
    target.z = 0.0f;
    if (step < 24) {
        AT(f32, effect, 0x40) = (target.x - v[1]) / 24.0f * (s32)step + v[1];
        AT(f32, effect, 0x44) = (target.y - v[2]) / 24.0f * (s32)step + v[2];
    } else {
        v[1] = target.x;
        v[2] = target.y;
        v[3] = target.z;
        AT(u8, effect, 0xA4) = 1;
    }
    AT(f32, effect, 0x48) = 0.0f;
    AT(u8, effect, 0xA7)++;
}
