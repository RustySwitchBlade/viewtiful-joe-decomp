#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

void *fn_8009F844(s32);
void fn_8019CF9C(void *);
void fn_8019284C(void *, Vec3 *);

void fn_80132C60(u8 *entity)
{
    Vec3 target;
    if (AT(u32, lbl_803381B0, 0xAB0) & 0x800000) {
        u8 *boss = fn_8009F844(0x89);
        if (boss != 0) {
            if (AT(u32, boss, 0xA14) & 0x02000000) {
                AT(u32, lbl_803381B0, 0xA8C) |= 0x8000;
                fn_8019CF9C(entity);
            } else if (AT(u32, boss, 0xA14) & 0x01000000) {
                target.x = AT(f32, boss, 0x184) + 0.0f;
                target.y = AT(f32, boss, 0x188) + 100.0f;
                target.z = AT(f32, boss, 0x18C) + 0.0f;
                fn_8019284C(entity, &target);
            }
        }
    } else {
        AT(f32, entity, 0xA4) = 0.0f;
    }
}
