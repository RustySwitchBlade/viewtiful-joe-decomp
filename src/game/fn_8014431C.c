#include "game.h"
#define AT(T,p,o) (*(T *)((u8 *)(p)+(o)))
void fn_800F93A4(void *,int,int,int,int);
void fn_800FE808(void *,f32,f32);
void fn_800E28FC(u32,int,int,int,int);
void fn_8014431C(u8 *e)
{
    GameEntity *player = &lbl_802C6280;
    switch (AT(u8,e,0xCD)) {
    case 0:
        fn_800F93A4(player,2,0,1,6);
        AT(s16,e,0xA0) = 30;
        AT(u32,player,0x8C) &= ~0x40000;
        AT(u8,e,0xCD)++;
        break;
    case 1:
        {
            Game *game = lbl_803381B0;
            AT(f32,game,0x1B24) -= 8.0f;
            AT(f32,game,0x1AF8) -= 2.0f;
            AT(f32,game,0x1B04) -= 4.0f;
        }
        AT(f32,player,0x70) += 0.05235988f;
        if (--AT(s16,e,0xA0) < 0) {
            AT(s16,e,0xA0) = 180;
            AT(u8,e,0xCD)++;
        }
        fn_800FE808(player,2.0f,AT(f32,player,0x70));
        break;
    case 2:
        if (AT(s16,e,0xA0) == 60)
            fn_800E28FC(0x04000000,0,255,61,0);
        fn_800FE808(player,2.0f,AT(f32,player,0x70));
        if (--AT(s16,e,0xA0) < 0)
            AT(u8,e,0x91)++;
        break;
    }
}
