#include "game.h"
void fn_800D73B8(s32 command) {
    u8 *work = (u8 *)lbl_803381B0 + 0xC20;
    if (command == 0) {
        *(u8 *)(work + 0x16) = 1;
        *(s32 *)(work + 8) += 1;
    }
    if (command == 7)
        *(s32 *)(work + 8) -= 1;
    if (*(s32 *)(work + 8) < 0)
        *(s32 *)(work + 8) = 0;
    if (*(s32 *)(work + 8) > 30000)
        *(s32 *)(work + 8) = 30000;
}
