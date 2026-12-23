#include "game.h"

void C_MTXLookAt(u8 *, u8 *, u8 *, u8 *);
void PSVECAdd(GameVec3 *, u8 *, u8 *);

/* Adds the offsets at 0x1AA0 and 0x1AAC to the camera's eye (0x19E8) and look-at point (0x1AB8), and builds the view
   matrix at 0x1A58 from the sums (0x1A88 and 0x1A94) and the up vector at 0x1B80. */
void fn_800041B8(void) {
    PSVECAdd(&lbl_803381B0->position19E8, &lbl_803381B0->pad19F4[0xAC], &lbl_803381B0->pad19F4[0x94]);
    PSVECAdd(&lbl_803381B0->position1AB8, &lbl_803381B0->pad19F4[0xB8], &lbl_803381B0->pad19F4[0xA0]);
    C_MTXLookAt(&lbl_803381B0->pad19F4[0x64], &lbl_803381B0->pad19F4[0x94], &lbl_803381B0->pad1AC4[0xBC], &lbl_803381B0->pad19F4[0xA0]);
}
