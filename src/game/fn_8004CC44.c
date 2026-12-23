#include "game.h"
extern const f32 lbl_801FA16C[];
extern const f32 lbl_801FA170[];
extern const f32 lbl_801FA174[];
extern const f32 lbl_801FA178[];
extern const f32 lbl_801FA17C[];
extern const f32 lbl_801FA180[];
extern const f32 lbl_801FA184[];
f32 fn_8019D6A4(void);
int fn_800FE8C0(GameEntity *e, int a, int b);
int fn_8004CC44(GameEntity *e) {
    GameEntity *player = &lbl_802C6280;
    f32 r = fn_8019D6A4();
    f32 d = e->transform.position.z - player->transform.position.z;
    if (d < lbl_801FA16C[0]) {
        d = -d;
    }
    if (e->index9B8 == 0) {
        if (player->kind90 == 2) {
            fn_800FE8C0(e, 1, 1);
        } else if (d > lbl_801FA170[0]) {
            fn_800FE8C0(e, 1, 0xE);
        } else if (d > lbl_801FA174[0]) {
            if (r < lbl_801FA178[0]) {
                fn_800FE8C0(e, 1, 7);
            } else if (r < lbl_801FA17C[0]) {
                fn_800FE8C0(e, 1, 8);
            } else if (r < lbl_801FA180[0]) {
                fn_800FE8C0(e, 1, 1);
            }
        } else if (d > lbl_801FA184[0]) {
            fn_800FE8C0(e, 1, 2);
        } else {
            fn_800FE8C0(e, 1, 2);
        }
    }
    return 0;
}
