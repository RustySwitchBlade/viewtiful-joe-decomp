#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

#define V3 GameVec3

void PSVECSubtract(V3 *, V3 *, V3 *);
void PSVECScale(V3 *, V3 *, f32);
void PSVECAdd(V3 *, V3 *, V3 *);
f32 fn_800E90A4(V3 *, V3 *);
void fn_800FE8C0(u8 *, s32, s32);

void fn_8008BF4C(u8 *obj)
{
    u8 *player = (u8 *)&lbl_802C6280;
    V3 target;
    V3 d;

    AT(u32, obj, 0x8C) &= ~0xF000;
    AT(u32, obj, 0x7A8) |= 0x20;
    target = AT(V3, player, 0x60);
    target.y += 30.0f;
    PSVECSubtract(&target, (V3 *)(obj + 0x60), &d);
    fn_800EA3D0(&d, &d);
    PSVECScale(&d, &d, lbl_803381B0->value52478 * 20.0f);
    PSVECAdd(&d, (V3 *)(obj + 0x60), (V3 *)(obj + 0x60));
    if (fn_800E90A4((V3 *)(obj + 0x19C), (V3 *)(player + 0x19C)) < 6400.0f) {
        AT(u8 *, obj, 0x109C) = player;
        AT(u32, obj, 0x8C) |= 0x1000;
        fn_800FE8C0(obj, 1, 2);
    }
}
