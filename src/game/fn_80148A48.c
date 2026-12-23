#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 count9C;
    u8 pad9E[0x198 - 0x9E];
    s32 fade;
} StageCtl;

void fn_8018A344(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_8018AB50(void *, f32, f32, f32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018A990(s32);
void fn_8018A744(void *, s32);
void fn_800FE8C0(GameEntity *, s32, s32);

/* Three-state stage script: starts a fade when a flag of Game is set, places the player once the fade is over,
 * and returns to state 0 when the player's value7EC drops below zero. */
void fn_80148A48(StageCtl *e)
{
    GameEntity *player = &lbl_802C6280;

    switch (e->state) {
    case 0:
        if (lbl_803381B0->flagsAB0 & 0x1000000) {
            fn_8018A344(1, 3);
            lbl_803381B0->flagsA80 |= 0x2000000;
            if (lbl_803381B0->modeC8C != 4) fn_8012A1C0(0);
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x14, 0);
            e->count9C = 0;
            e->state++;
        }
        break;
    case 1:
        if (lbl_803381B0->modeC8C != 4 && fn_8012A200(0) == 0) break;
        if (fn_800E2A20(e->fade) == 0) break;
        fn_800E2A5C(e->fade);
        fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
        if (lbl_803381B0->modeC8C == 4) {
            fn_8018AB50(player, 0.0f, 6774.0f, 0.0f, 0);
        } else {
            fn_8018AB50(player, 0.0f, 7150.0f, 0.0f, 0);
        }
        fn_800F93A4(player, 0x30, 0, 1, 0);
        player->value7EC = 80.0f;
        player->limit2E0 = 32000.0f;
        player->referenceY = -32000.0f;
        player->flags8C &= ~0x2000;
        player->transform.rotation.y = 3.1415927f;
        lbl_803381B0->flagsA80 &= ~0x2000000;
        fn_80129D10(0, 0xE);
        fn_8018A990(0);
        if (lbl_803381B0->modeC8C != 4) fn_8012A0E4(0, 0);
        e->state++;
        break;
    case 2:
        if (player->value7EC < 0.0f) {
            fn_8018A744(e, 0);
            fn_800FE8C0(player, 1, 0xF);
            player->flags8C |= 0x2000;
            e->state = 0;
        }
        break;
    }
}
