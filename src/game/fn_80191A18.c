#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct { f32 x, y, z; } V3;
typedef f32 Mtx34[3][4];

void PSMTXRotRad(Mtx34, char, f32);
void PSMTXMultVec(Mtx34, V3 *, V3 *);
void PSVECAdd(V3 *, V3 *, V3 *);
u8 *fn_800C513C(int type, int a, V3 *pos);
void *fn_80129D10(int a, int b);
void fn_8019BF80(s32);

void fn_80191A18(f32 *timer, f32 period)
{
    u8 *player = (u8 *)&lbl_802C6280;
    Mtx34 m;
    V3 v;
    u8 *obj;

    if ((*timer -= lbl_803381B0->value52478) <= 0.0f) {
        *timer = period;
        PSMTXRotRad(m, 'y', AT(f32, player, 0x214));
        v.x = 0.0f;
        v.y = 100.0f;
        v.z = -150.0f;
        PSMTXMultVec(m, &v, &v);
        PSVECAdd(&v, (V3 *)(player + 0x19C), &v);
        obj = fn_800C513C(0x141, 0x33, &v);
        if (obj) {
            AT(s16, obj, 0x226) = 5;
            AT(u32, obj, 0x22C) |= 0x40000;
        }
        fn_80129D10(0, 0x71);
        fn_8019BF80(12);
    }
}
