#include "game.h"
#define AT(T,p,o) (*(T *)((u8 *)(p)+(o)))
GameEntity *fn_8009F3C4(int,int,int,int,int,f32,f32,f32,f32,int,u8,u8);
GameEntity *fn_8009F844(int);
void fn_80005108(int,int);
void fn_800050EC(int,int,int);
void fn_80003FEC(void);
void fn_80137668(u8 *e)
{
    GameEntity *list = lbl_803381B0->entityListC78;
    GameEntity *actor;
    switch (AT(u8,e,0x92)) {
    case 0:
        if (fn_8009F3C4(-1,0x1036B707,29,0,0,0.0f,0.0f,1000.0f,7620.0f,0x202,255,0)) {
            for (; list; list = list->next784) {
                if (list->state94 == 27 && AT(f32,list,0x188) != AT(f32,list,0x2D4))
                    AT(u32,list,0x7A8) |= 0x80000000;
            }
            AT(s16,e,0x9C) = 10;
            AT(u8,e,0xCE)++;
            AT(u8,e,0x92)++;
        }
        break;
    case 1:
        actor = fn_8009F844(29);
        if (actor && AT(f32,actor,0x64) == AT(f32,actor,0x2D4) + 160.0f) {
            AT(u8,e,0x91)++;
            AT(u8,e,0x92) = 0;
            AT(u8,e,0x93) = 0;
            AT(s16,e,0x9C) = 0;
            AT(s16,e,0x9E) = 0;
            AT(s16,e,0xA0) = 0;
            AT(s16,e,0xA2) = 0;
            fn_80005108(0,1);
            fn_800050EC(0,3,0);
            fn_80003FEC();
        }
        break;
    }
}
