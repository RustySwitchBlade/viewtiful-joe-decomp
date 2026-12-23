#include "game.h"

void fn_800E36CC(s32);
void fn_800FE8C0(s32, s32, s32);

void fn_800EBE88(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    (*(f32 *)((u8 *)arg0 + 0x100)) = (f32) lbl_803381B0->value52478;
    if ((s32) (*(u8 *)((u8 *)arg0 + 0x95)) == 0) {
        if (((s32) ((*(s32 *)(((u8 *)player) + 0x90)) & 0xFFFF0000) != 0x010D0000) || ((u8) player->state92 > 3U)) {
            fn_800FE8C0(arg0, 2, 0);
            return;
        }
        goto block_6;
    }
    if (((s32) ((*(s32 *)(((u8 *)player) + 0x90)) & 0xFFFF0000) == 0x01190000) && ((u8) player->state92 <= 1U)) {
block_6:
        fn_800E36CC(arg0);
        return;
    }
    fn_800FE8C0(arg0, 2, 0);
}
