#include "game.h"

typedef struct GameC97 {
    u8 pad[0xC97];
    s8 modeC97;
} GameC97;

void fn_800D94E0(void);
void fn_800D9CDC(void);
void fn_80120964(void);
void fn_8012A260(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);

s32 fn_800D9A08(void) {
    switch (((GameC97 *)lbl_803381B0)->modeC97) {
    case 1:
        fn_8012A478();
        fn_8012A260(0);
        fn_8012A260(1);
        ((GameC97 *)lbl_803381B0)->modeC97 = 2;
        return 1;
    case 2:
        if (fn_8012A4B0() == 0) {
            return 1;
        }
        ((GameC97 *)lbl_803381B0)->modeC97 = 0;
        fn_80120964();
        fn_800D9CDC();
        fn_800D94E0();
        return 1;
    case 0:
    default:
        ((GameC97 *)lbl_803381B0)->modeC97 = 0;
        return 0;
    }
}
