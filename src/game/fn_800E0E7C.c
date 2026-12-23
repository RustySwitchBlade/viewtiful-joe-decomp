#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern volatile u8 lbl_803381AC;
extern volatile s32 lbl_803381A0;
extern u32 lbl_802D95D0[];
extern char lbl_80201AF4[];
extern char lbl_80201B04[];
extern char lbl_80201B14[];
extern char lbl_80201B24[];
extern char lbl_80201B34[];
void fn_8000BE1C(s32);
s32 fn_800E0FF0(void);
void fn_8000BA48(void);
void fn_800E3330(s32 frames);
s32 fn_8000ACA4(const char *path, u32 buffer, u32 address, s32 async);
u32 fn_8000ACF8(void);
u32 fn_8000AD08(void);

void fn_800E0E7C(s32 async)
{
    s8 stage;
    Game *game;

    if (lbl_803381AC == 1) {
        fn_8000BE1C(6);
        while (fn_800E0FF0() == 0) {
            fn_8000BA48();
            fn_800E3330(1);
        }
        return;
    }
    if (AT(u32, lbl_803381B0, 0x588) != 0) {
        return;
    }
    fn_8000BE1C(7);
    game = lbl_803381B0;
    AT(u32, game, 0x580) = 0x808D0000;
    AT(u32, game, 0x584) = lbl_802D95D0[0];
    lbl_803381AC = 1;
    AT(u32, game, 0x588) = AT(u32, game, 0x580);
    AT(u32, game, 0x58C) = AT(u32, game, 0x584);
    AT(u32, game, 0x59C) = 0;
    AT(u32, game, 0x5A0) = 0;
    stage = AT(s8, game, 0x15D);
    if (stage == 0) {
        lbl_803381A0 = fn_8000ACA4(lbl_80201AF4, AT(u32, game, 0x580), AT(u32, game, 0x584), async);
    } else if (stage == 6) {
        lbl_803381A0 = fn_8000ACA4(lbl_80201B04, AT(u32, game, 0x580), AT(u32, game, 0x584), async);
    } else if (stage == 7) {
        lbl_803381A0 = fn_8000ACA4(lbl_80201B14, AT(u32, game, 0x580), AT(u32, game, 0x584), async);
    } else if (stage == 8) {
        lbl_803381A0 = fn_8000ACA4(lbl_80201B24, AT(u32, game, 0x580), AT(u32, game, 0x584), async);
    } else if (stage == 4) {
        lbl_803381A0 = fn_8000ACA4(lbl_80201B34, AT(u32, game, 0x580), AT(u32, game, 0x584), async);
    }
    if (async == 0) {
        AT(u32, lbl_803381B0, 0x580) += (fn_8000ACF8() + 31) & ~31;
        AT(u32, lbl_803381B0, 0x584) += (fn_8000AD08() + 31) & ~31;
        lbl_803381AC = 0;
    }
}
