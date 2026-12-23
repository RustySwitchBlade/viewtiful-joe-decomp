#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

s32 fn_8008B6A8(void *);
void fn_8008BE94(Vec3 *, f32, f32);
void fn_8009E47C(void *);

void fn_8008B368(u8 *entity)
{
    if (AT(void *, entity, 0x109C) != &lbl_802C6280 && fn_8008B6A8(entity) == 0) return;
    AT(Vec3, entity, 0x7C4) = AT(Vec3, AT(u8 *, entity, 0x109C), 0x60);
    AT(f32, entity, 0x7C8) += AT(f32, AT(u8 *, entity, 0x109C), 0x78) * 65.0f;
    fn_8008BE94((Vec3 *)(entity + 0x7C4), -60.0f, AT(f32, AT(u8 *, entity, 0x109C), 0x70));
    fn_8009E47C(entity);
    if (AT(f32, entity, 0xB0) >= 1.0f) {
        AT(u32, entity, 0x8C) &= 0xFFFF6FFF;
        entity[0x91]++;
    }
}
