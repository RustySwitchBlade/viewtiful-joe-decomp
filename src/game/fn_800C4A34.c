#include "game.h"

typedef struct Tables {
    u8 pad0[0x4C308];
    s32 values[0x500];
    u16 slots[0x500];
} Tables;

void fn_800C2610();
void OSReport(const char *, ...);

s32 fn_800C4A34(s32 id)
{
    Tables *tables = (Tables *)lbl_803381B0;
    u16 slot = tables->slots[id];
    s32 value = tables->values[slot];
    if (slot == 0xFFFF) {
        fn_800C2610(0x100, 0xE0, 0, 1, "ESP_NO_DATA %x", id);
        OSReport("NO ANM DATA ==> ANM ID[%x]\n", id);
        return 1;
    }
    if (value == 0) {
        fn_800C2610(0x100, 0xE0, 0, 1, "ESP_NO_ANM %x", id);
        OSReport("NO ANM DATA ==> ANM ID[%x]\n", id);
        return 1;
    }
    return 0;
}
