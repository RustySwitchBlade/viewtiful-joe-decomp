#include "game.h"

/* The two positions this function reads from the block at Game+0x1988. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 eye;          /* 0x19E8 */
    u8 pad6C[0x130 - 0x6C];
    GameVec3 at;           /* 0x1AB8 */
} CamView;

/* The Game fields this function uses. */
typedef struct {
    u8 pad0[0xA70];
    u32 flagsA70;
    u8 padA74[0x1988 - 0xA74];
    CamView view;          /* 0x1988 */
} CamWork;
#define CAM ((CamWork *)lbl_803381B0)

void fn_801A4904(GameVec3 *, GameVec3 *, f32);
void fn_800EA3D0(GameVec3 *, GameVec3 *);
f32 PSVECDotProduct(GameVec3 *, GameVec3 *);

/* Takes point moved by radius along the direction from eye to at (fn_801A4904) and returns 1 when that is at most 1.0
   ahead of the eye along that direction, else 0. Always 0 while either bit of 0x08001000 is set in flagsA70. */
s32 fn_800058E8(GameVec3 *point, f32 radius) {
    GameVec3 dir;
    GameVec3 diff;
    GameVec3 pos;
    CamView *view = &CAM->view;

    if (CAM->flagsA70 & 0x08001000) {
        return 0;
    }
    fn_801A4904(point, &pos, radius);
    dir.x = view->at.x - view->eye.x;
    dir.y = view->at.y - view->eye.y;
    dir.z = view->at.z - view->eye.z;
    fn_800EA3D0(&dir, &dir);
    diff.x = pos.x - view->eye.x;
    diff.y = pos.y - view->eye.y;
    diff.z = pos.z - view->eye.z;
    if (PSVECDotProduct(&dir, &diff) > 1.0f) {
        return 0;
    } else {
        return 1;
    }
}
