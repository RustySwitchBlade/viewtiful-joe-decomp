#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

extern void (*lbl_8023AC74[][7])(void);
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_800E28FC(u32, s32, s32, s32, s32);

void fn_801181B4(void)
{
    Game *game = lbl_803381B0;
    void (*setup)(void) = lbl_8023AC74[AT(s8, game, 0xC8C)][AT(s8, game, 0xC8D)];
    if (setup != 0) {
        setup();
        fn_8009F3C4(-1, 3, 0xC5, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        fn_800E28FC(0x54000000, 0xFF, 0, 0x14, 0);
    }
}
