#include "game.h"

void fn_800FE8C0(s32, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8018A744(s32, s32);
void fn_8019CF9C(s32);
extern f32 lbl_80208F8C[];
extern f32 lbl_80208F90[];
extern f32 lbl_80208F94[];

typedef struct View0 { u8 pad0[0x91]; u8 v91; } View0;
typedef struct View1 { u8 pad0[0x120]; s32 v120; u8 pad124[0xB38]; s32 vC5C; } View1;
void fn_80151974(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    u8 temp_r0;

    temp_r0 = ((View0 *)arg0)->v91;
    switch ((s32) temp_r0) {
    case 0:
        player->position184.x = lbl_80208F8C[0];
        player->position184.y = lbl_80208F90[0];
        player->position184.z = lbl_80208F94[0];
        lbl_803381B0->flagsA98 &= 0xFFFFFF7F;
        fn_8018A744(arg0, 0);
        fn_800FE8C0(((u8 *)player), 1, 0x17);
        ((View1 *)lbl_803381B0)->vC5C = (s32) (((View1 *)lbl_803381B0)->vC5C | 0x80000000);
        lbl_803381B0->flagsA78 |= 0x800000;
        fn_8012A1C0(0);
        ((View0 *)arg0)->v91 = (u8) (((View0 *)arg0)->v91 + 1);

    case 1:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 0);
            ((View1 *)lbl_803381B0)->v120 = (s32) (((View1 *)lbl_803381B0)->v120 | 0x80000000);
            fn_8019CF9C(arg0);
        }
        return;
    }
}
