#include "game.h"

/* One record of the array at Game+0xC. */
typedef struct Record7C8 {
    u8 pad0[0xA4];
    f32 offsetA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 id7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Record7C8;

void PSMTXTrans(f32 (*)[4], f32, f32, f32);

/* Advances a record's offset by step times Game's value52484, wrapping at 1.0, and makes the record's matrix
   a translation by (offset, 0, 1). */
void fn_80151F84(Record7C8 *record, f32 step) {
    f32 frameStep = lbl_803381B0->value52484;

    record->flags178 |= 0x10;
    record->offsetA4 += step * frameStep;
    if (record->offsetA4 >= 1.0f) {
        record->offsetA4 -= 1.0f;
    }
    PSMTXTrans(record->matrix27C, record->offsetA4, 0.0f, 1.0f);
}
