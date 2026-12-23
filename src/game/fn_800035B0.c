/* Resets the camera to follow the player and runs one camera update with flag 0x01000000 set. */
#include "game.h"

/* The words of Game this function touches; game.h names only some of them. */
typedef struct {
    u8 pad0[0xA78];
    u32 flagsA78;
    u8 padA7C[0x1A10 - 0xA7C];
    u8 mode1A10;
    u8 pad1A11[0x1BD0 - 0x1A11];
    f32 top1BD0;
    f32 bottom1BD4;
    f32 height1BD8;
    u8 pad1BDC[0x1DCC - 0x1BDC];
    GameEntity *target;    /* 0x1DCC */
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

extern GameEntity lbl_802C6280;

void fn_80003480(void);
void fn_80003FEC(void);
void fn_800050EC(s32, s32, s32);

void fn_800035B0(void) {
    CAM->target = &lbl_802C6280;
    CAM->mode1A10 = 3;
    CAM->top1BD0 = 32000.0f;
    CAM->bottom1BD4 = -32000.0f;
    fn_80003480();
    CAM->height1BD8 = lbl_802C6280.transform.position.y;
    fn_800050EC(0, 2, 0);
    CAM->flagsA78 |= 0x01000000;
    fn_80003FEC();
    CAM->flagsA78 &= ~0x01000000;
    fn_800050EC(0, 3, 1);
}
