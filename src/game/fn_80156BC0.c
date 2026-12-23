#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void *fn_8009F844(s32);
void fn_8018F640(void *, s32, s32, s32, s32, f32, f32, f32);
double fn_801B5398(double);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);

void fn_80156BC0(u8 *self)
{
    u8 *target = fn_8009F844(0x89);
    GameVec3 delta;
    f64 y;

    fn_8018F640(self, 4, 6, 2, 1, 300.0f, 15150.0f, 3.1415927f);
    if (target != NULL && !(AT(u32, lbl_803381B0, 0xA70) & 0x08000000)) {
        switch (AT(s16, self, 0x1A0)) {
        case 0:
            AT(GameVec3, self, 0xB4) = AT(GameVec3, target, 0x184);
            AT(f32, self, 0xC4) = 0.0f;
            AT(s16, self, 0x1A0)++;
            break;
        case 1:
            y = AT(f32, target, 0x188);
            AT(f32, target, 0x188) = y + fn_801B5398(AT(f32, self, 0xC4) * 3.1415927f / 180.0f);
            AT(f32, self, 0xC4) += 1.0f;
            if (AT(f32, self, 0xC4) >= 360.0f) {
                AT(f32, target, 0x188) = AT(f32, self, 0xB8);
                AT(f32, self, 0xC4) -= 360.0f;
            }
            delta.x = AT(f32, target, 0x184) - AT(f32, target, 0x1B4);
            delta.y = AT(f32, target, 0x188) - AT(f32, target, 0x1B8);
            delta.z = AT(f32, target, 0x18C) - AT(f32, target, 0x1BC);
            fn_800E9730(AT(s32, target, 0x304), &delta, 1, 1);
            break;
        }
    }
}
