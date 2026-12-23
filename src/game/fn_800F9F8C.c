#include "game.h"
#include "game_entity.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

s32 fn_800C3358(void *, s32);
void fn_8019CAC0(void *);

void fn_800F9F8C(s32 show)
{
    u32 *visible = (u32 *)((u8 *)lbl_803381B0 + 0x4C2E0);
    u8 *object;
    int i;

    if (show) {
        for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
            if ((visible[i >> 5] >> (i & 0x1F)) & 1) {
                object = (u8 *)lbl_803381B0->worldObjects + i * 0x388;
                if (fn_800C3358(object, 0x89)) {
                    object[0xC9] = 1;
                    object[0xA4] = 1;
                }
            }
        }
    } else {
        for (i = 0; i < lbl_803381B0->worldObjectCount; i++) {
            if ((visible[i >> 5] >> (i & 0x1F)) & 1) {
                object = (u8 *)lbl_803381B0->worldObjects + i * 0x388;
                if (fn_800C3358(object, 0x89)) {
                    fn_8019CAC0(object);
                }
            }
        }
    }
}
