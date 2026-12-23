#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S8AT(p, o) (*(s8 *)((u8 *)(p) + (o)))

void fn_80164230(GameVec3, f32, f32, f32);
s32 fn_8012A0C4(s32, s32);
void fn_80129D10(s32, s32);
void fn_80003568(void);

void fn_80163C50(u8 *e) {
    GameVec3 left = {-1.57079637f, 0.0f, 0.0f};
    GameVec3 right = {1.57079637f, 0.0f, 0.0f};
    s32 done = 0;

    switch (e[0x90]) {
    case 0:
        if (S8AT(lbl_803381B0, 0xF1) > 1) {
            fn_80164230(left, 60.0f, -11100.0f, 2800.0f);
            fn_80164230(right, 60.0f, -10800.0f, 3295.0f);
            fn_80164230(left, 60.0f, -10500.0f, 2800.0f);
            fn_80164230(right, 60.0f, -10200.0f, 3295.0f);
        }
        fn_80164230(left, 0.0f, -4770.0f, 1500.0f);
        fn_80164230(right, 0.0f, -4130.0f, 2330.0f);
        fn_80164230(left, 0.0f, -3800.0f, 1705.0f);
        fn_80164230(right, 0.0f, -3400.0f, 2324.0f);
        fn_80164230(right, 0.0f, -3100.0f, 2324.0f);
        fn_80164230(left, 0.0f, -2810.0f, 1704.0f);
        fn_80164230(right, 0.0f, -2570.0f, 2324.0f);
        fn_80164230(left, 0.0f, -2190.0f, 1520.0f);
        fn_80164230(left, 0.0f, -1870.0f, 1700.0f);
        fn_80164230(left, 0.0f, -1500.0f, 1510.0f);
        fn_80164230(right, 0.0f, -1311.0f, 2600.0f);
        fn_80164230(left, 0.0f, -790.0f, 1500.0f);
        fn_80164230(right, 0.0f, -616.0f, 2325.0f);
        fn_80164230(left, 0.0f, -278.0f, 1700.0f);
        e[0x90]++;
        break;
    case 1:
        if (!(U32AT(lbl_803381B0, 0xA70) & 0x8004000)) {
            if (fn_8012A0C4(1, 10) == 0) {
                fn_80129D10(1, 10);
            }
            if (fn_8012A0C4(1, 11) == 0) {
                fn_80129D10(1, 11);
            }
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            if (S8AT(game, 0xF1) > 1 && (U32AT(game, 0xAB0) & 0x2000000)) {
                F32AT(game, 0x1BA8) = 100.0f;
                F32AT(game, 0x1BC8) = 100.0f;
                done = 1;
            }
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            if (U32AT(game, 0xAB0) & 0x8000000) {
                F32AT(game, 0x1BA8) = 125.0f;
                F32AT(game, 0x1BC8) = 150.0f;
                done = 1;
            }
        }
        if (!done) {
            fn_80003568();
        }
        break;
    }
}
