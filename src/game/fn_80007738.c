#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800EA898(u8 **list, s32 kind, s32 flags);
void fn_8000783C(void *pos, void *b);
void fn_800078C0(void *pos, void *b);

void fn_80007738(void)
{
    u8 *list[256];
    u8 *p;
    s16 i;
    s32 n;
    u32 stage;

    if (!(lbl_803381B0->flagsA8C & 0x40000000)) {
        return;
    }
    p = (u8 *)&lbl_802C6280;
    if (AT(u32, p, 0x8C) & 0x40000) {
        fn_8000783C(p + 0x60, p + 0x25C);
    }
    stage = AT(u32, lbl_803381B0, 0xC8C) & 0xFFFF0000;
    if (stage == 0x05050000 || stage == 0x03020000 || stage == 0x05040000 || stage == 0x04020000) {
        n = fn_800EA898(list, 3, 0);
        for (i = 0; i < n; i++) {
            p = list[i];
            if ((AT(u32, p, 0x8C) & 0x40000) && AT(u8, p, 0x97) == 3) {
                fn_8000783C(p + 0x60, p + 0x25C);
                fn_800078C0(p + 0x60, p + 0x25C);
            }
        }
    }
}
