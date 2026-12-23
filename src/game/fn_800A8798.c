#include "game.h"
#include "game_math.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void fn_80032FC0(GameVec3 *, GameVec3 *, GameVec3 *);
f32 PSVECMag(GameVec3 *);
void PSVECScale(GameVec3 *, GameVec3 *, f32);
void PSVECAdd(GameVec3 *, GameVec3 *, GameVec3 *);

void fn_800A8798(u8 *obj)
{
    f32 step = lbl_803381B0->value52484;
    GameVec3 d;

    AT(u32, obj, 0x7A8) |= 0x10;
    fn_80032FC0((GameVec3 *)(obj + 0x7AC), (GameVec3 *)(obj + 0x60), &d);
    if (PSVECMag(&d) > (step *= 4.0f)) {
        fn_800EA3D0(&d, &d);
        PSVECScale(&d, &d, step);
        PSVECAdd((GameVec3 *)(obj + 0x60), &d, (GameVec3 *)(obj + 0x60));
    } else {
        AT(GameVec3, obj, 0x60) = AT(GameVec3, obj, 0x7AC);
        if (AT(u8, obj, 0x830) != 0xFF) {
            AT(u32, obj, 0x7A8) &= ~0x10;
        }
        AT(u32, AT(u8 *, obj, 0xFE0), 0x10C) = 0;
        AT(f32, AT(u8 *, obj, 0xFE0), 0xB4) = 255.0f;
        AT(u8, obj, 0x93) = 0;
        AT(f32, obj, 0xA4) = 0.0f;
        AT(u8, obj, 0x92)++;
    }
}
