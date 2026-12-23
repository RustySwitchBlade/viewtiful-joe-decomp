#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

void PSMTXTrans(void *, f32, f32, f32);

void fn_800F12AC(void *entity)
{
    f32 step = AT(f32, lbl_803381B0, 0x52484);
    AT(u32, entity, 0x178) |= 0x10;
    AT(u32, entity, 0x8C) |= 0x40;
    if (AT(u8, entity, 0x95) == 0) {
        AT(f32, entity, 0xA4) += step * 0.0010000000474974513f;
    } else {
        AT(f32, entity, 0xA4) -= step * 0.00039999998989515007f;
        AT(f32, entity, 0x70) = 3.1415927410125732f;
    }
    if (AT(f32, entity, 0xA4) > 1.0f) AT(f32, entity, 0xA4) = 0.0f;
    PSMTXTrans((u8 *)entity + 0x27C, AT(f32, entity, 0xA4), 0.0f, 1.0f);
}
