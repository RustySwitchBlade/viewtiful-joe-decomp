#include "game.h"

extern s32 fn_800D8224(void *);
extern u8 lbl_802230B8[];

void fn_800D8318(void *entityArg, void *streamArg) {
    register u8 *entity asm("r30") = entityArg;
    register u8 *stream asm("r31") = streamArg;
    s32 flags;
    register s32 remaining asm("r0");
    register u8 *data asm("r9");
    s32 selector;
    s32 category;
    register s32 tableIndex asm("r11");
    register s32 decrementValue asm("r9");
    register u8 *table asm("r9");
    register u8 *nextTable asm("r10");

    flags = *(s32 *)stream;
    if (!(flags & 1)) goto done;
    remaining = *(s32 *)(stream + 8);
    if (remaining > 0) goto decrement;
    data = (u8 *)*(u32 *)(stream + 4);
    remaining = *(u16 *)data;
    *(s32 *)(stream + 8) = remaining;
    if (remaining != 0) {
        selector = (u8)fn_800D8224(entity);
        data = (u8 *)*(u32 *)(stream + 4);
        category = data[3];
        if (*(s32 *)(stream + 8) > 4) {
            if (*(s32 *)stream < 0) {
                tableIndex = category + category + selector * 0x38;
                table = lbl_802230B8;
                nextTable = table + 1;
                *(entity + 0x2B5) = table[tableIndex];
                *(entity + 0x2AD) = nextTable[tableIndex];
            } else {
                tableIndex = category + category + selector * 0x38;
                table = lbl_802230B8;
                nextTable = table + 1;
                *(entity + 0x2B4) = table[tableIndex];
                *(entity + 0x2AC) = nextTable[tableIndex];
            }
        }
        *(entity + 0x2BF) = 2;
        *(u8 **)(stream + 4) += 4;
    } else {
        *(s32 *)stream = 0;
    }
decrement:
    decrementValue = *(s32 *)(stream + 8);
    *(s32 *)(stream + 8) = decrementValue - 1;
done:
    return;
}
