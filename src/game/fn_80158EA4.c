#include "game.h"

void fn_800F93A4(s32, s32, s32, s32, s32);
void fn_80129D10(s32, s32);
void fn_80194208(s32, f32, f32);
extern f32 lbl_80209910[];
extern f32 lbl_80209914[];
extern f32 lbl_80209918[];
extern f32 lbl_8020991C[];

void fn_80158EA4(void *arg0) {
    GameEntity *player = &lbl_802C6280;
    f32 temp_f0;
    f32 temp_f31;
    register s16 temp_r9 asm("r9");
    register s16 temp_r9_2 asm("r9");
    register s16 temp_r9_3 asm("r9");
    u8 temp_r0;
    u8 temp_r0_2;
    void *temp_r28;
    void *temp_r29;

    temp_r0 = (*(u8 *)((u8 *)arg0 + 0x91));
    temp_r29 = (*(s32 *)((u8 *)arg0 + 0xD8));
    temp_r28 = (*(s32 *)((u8 *)arg0 + 0xDC));
    switch ((s32) temp_r0) {
    case 0:
        temp_r9 = (*(u16 *)((u8 *)arg0 + 0x9C)) + 1;
        (*(u16 *)((u8 *)arg0 + 0x9C)) = (u16) temp_r9;
        if (temp_r9 > 0x14) {
            temp_f0 = player->position184.z - lbl_80209910[0];
            player->position184.z = temp_f0;
            if (temp_f0 < lbl_80209914[0]) {
                fn_800F93A4(((u8 *)player), 0, 0, 1, 4);
                (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
            }
        }

    case 1:
        if (player->position184.z < lbl_80209918[0]) {
            temp_r0_2 = (*(u8 *)((u8 *)arg0 + 0x92));
            switch ((s32) temp_r0_2) {
            case 0:
                fn_80129D10(1, 0xC);
                (*(u8 *)((u8 *)arg0 + 0x92)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x92)) + 1);

            case 1:
                temp_f31 = lbl_8020991C[0];
                fn_80194208(temp_r29, (*(f32 *)((u8 *)arg0 + 0xA8)), (*(f32 *)((u8 *)temp_r29 + 0x194)) - temp_f31);
                fn_80194208(temp_r28, (*(f32 *)((u8 *)arg0 + 0xA8)), (*(f32 *)((u8 *)temp_r29 + 0x194)) + temp_f31);
                temp_r9_2 = (*(u16 *)((u8 *)arg0 + 0x9E)) + 1;
                (*(u16 *)((u8 *)arg0 + 0x9E)) = (u16) temp_r9_2;
                if (temp_r9_2 > 0x1D) {
                    fn_80129D10(1, 8);
                    (*(u16 *)((u8 *)arg0 + 0x9E)) = 0U;
                    (*(u8 *)((u8 *)arg0 + 0x91)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x91)) + 1);
                    return;
                }
                break;
            }
        } else {
            return;
        }
        break;
    case 2:
        temp_r9_3 = (*(u16 *)((u8 *)arg0 + 0x9E)) + 1;
        (*(u16 *)((u8 *)arg0 + 0x9E)) = (u16) temp_r9_3;
        if (temp_r9_3 > 0x13) {
            (*(u8 *)((u8 *)arg0 + 0x90)) = (u8) ((*(u8 *)((u8 *)arg0 + 0x90)) + 1);
        }
        break;
    }
}
