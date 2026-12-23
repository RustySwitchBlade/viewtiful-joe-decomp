#include "game.h"
GameEntity *fn_8009F3C4(int a, int type, int b, int c, int d, f32 rotationY, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
u32 fn_8019D630(void);
void fn_80138264(u8 *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *list = lbl_803381B0->entityListC78;
    s8 count = 0;
    if (*(u32 *)((u8 *)lbl_803381B0 + 0xAB0) & 0x00100000) {
        s32 t = *(u16 *)(e + 0xA2) - 1;
        *(u16 *)(e + 0xA2) = t;
        if (t & 0x8000) {
            for (; list != 0; list = list->next784) {
                if (list->state94 == 0) {
                    count++;
                }
            }
            if ((s16)*(u16 *)(e + 0x1A2) <= 7 && count <= 1) {
                GameEntity *o;
                if ((u8)(fn_8019D630() % 3) != 0) {
                    o = fn_8009F3C4(-1, 0x6B707, 0, 0, 0, 0.0f, -300.0f, player->position184.y - 115.0f, player->position184.z, 0x100511, 0xFF, 0);
                } else {
                    o = fn_8009F3C4(-1, 0x6B707, 0, 1, 0, 0.0f, -300.0f, player->position184.y - 115.0f, player->position184.z, 0x100511, 0xFF, 0);
                }
                if (o != 0) {
                    *((u8 *)o + 0x105E) = 2;
                    *(u16 *)(e + 0x1A2) += 1;
                }
            }
            *(u16 *)(e + 0xA2) = 0x50;
        }
    }
}
