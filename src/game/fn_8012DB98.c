#include "game.h"
s32 fn_800F93A4(void *, s32, s32, s32, s32);
extern const f32 lbl_802067F8[];
void fn_8012DB98(u8 *e) {
    GameEntity *player = &lbl_802C6280;
    switch (e[0xCD]) {
    case 0:
        fn_800F93A4(player, 0x74, 0, 1, 0xA);
        *(u16 *)(e + 0x9E) = 0x3C;
        e[0xCD]++;
        break;
    case 1: {
        s32 t = *(u16 *)(e + 0x9E) - 1;
        *(u16 *)(e + 0x9E) = t;
        if (t & 0x8000) {
            fn_800F93A4(player, 0x77, 0, 1, 0xA);
            e[0xCD]++;
        }
        break;
    }
    case 2:
        if (e[0xCC] > 1) {
            fn_800F93A4(player, 0, 0, 1, 0xF0);
            *(f32 *)((u8 *)player + 0x104) = lbl_802067F8[0];
            e[0xCD]++;
        }
        break;
    }
}
