#include "game.h"

void fn_8011FD58(s32, s32);
extern volatile u8 lbl_802D9664[];

void fn_80129C20(void) {
    u8 *base = lbl_802D9664;
    (*(s32 *)(base + 0x418)) = 0xC8;
    (*(s32 *)(base + 0x41C)) = 0xC0;
    (*(s32 *)(base + 0x420)) = 0xA;
    (*(s32 *)(base + 0x424)) = 0x3F;
    (*(s32 *)(base + 0x428)) = 0x3D;
    (*(s32 *)(base + 0x42C)) = 0;
    (*(s32 *)(base + 0x430)) = 0x46;
    (*(s32 *)(base + 0x434)) = 0x47;
    (*(s32 *)(base + 0x438)) = 0;
    fn_8011FD58(0, 4);
}
