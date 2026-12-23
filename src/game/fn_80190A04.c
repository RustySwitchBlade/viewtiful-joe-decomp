#include "game.h"

typedef struct StageCtl {
    u8 pad0[0x91];
    u8 state91;
    u8 state92;
} StageCtl;

s32 fn_8018AE80(void *, s32, s32);
void fn_8018A344(s32, s32);
void fn_800D75D4(s32);
void fn_8018996C(GameEntity *, u32);
s32 fn_8018AF60(void *, u32);
s32 fn_80190B90(StageCtl *, s32, s32);
s32 fn_80190FA4(StageCtl *, s32, s32);
s32 fn_801911D0(StageCtl *, s32);
s32 fn_801915AC(StageCtl *, s32);
s32 fn_80191928(StageCtl *, s32, s32);

/* Runs the sequences fn_80190B90, fn_80190FA4, fn_801911D0 and fn_801915AC one after the other (state91), then
 * fn_80191928(e, arg1, arg2) unless flag 4 is set. Returns 1 when all is over. */
s32 fn_80190A04(StageCtl *e, s32 arg1, s32 arg2, s32 type, s32 flags)
{
    GameEntity *player = &lbl_802C6280;

    fn_8018AE80(e, 0, 1);
    switch (e->state91) {
    case 0:
        fn_8018A344(3, 3);
        fn_800D75D4(11);
        e->state92 = 0;
        e->state91++;
        break;
    case 1:
        if (fn_80190B90(e, type, 0) != 0) {
            e->state92 = 0;
            e->state91++;
        }
        break;
    case 2:
        if (fn_80190FA4(e, type, 0) != 0) {
            e->state92 = 0;
            e->state91++;
        }
        break;
    case 3:
        if (fn_801911D0(e, 0) != 0) {
            e->state92 = 0;
            e->state91++;
        }
        break;
    case 4:
        fn_8018996C(player, 13);
        if (fn_801915AC(e, 0) != 0) {
            e->state91 = 100;
            e->state92 = 0;
        }
        break;
    case 100:
        if (fn_8018AF60(e, 4) != 0) break;
        e->state92 = 0;
        e->state91++;
    case 101:
        if (!(flags & 4)) {
            return fn_80191928(e, arg1, arg2);
        }
        return 1;
    }
    return 0;
}
