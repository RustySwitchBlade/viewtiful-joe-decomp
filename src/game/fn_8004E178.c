#include "game.h"
#include "game_entity.h"

#define ABS(x) ((x) < 0.0f ? -(x) : (x))

void fn_8004D6F4(GameEntity *, s32, s32);
s32 fn_8019D630(void);

s32 fn_8004E178(GameEntity *e) {
    f32 dz = e->transform.position.z - lbl_802C6280.transform.position.z;
    s32 away;

    if ((dz < 0.0f && ABS(e->transform.rotation.y) < 1.5707964f) ||
        (dz > 0.0f && ABS(e->transform.rotation.y) > 1.5707964f)) {
        away = 0;
    } else {
        away = 1;
    }

    switch (*(s16 *)((u8 *)e + 0x9B4)) {
    case 0:
        fn_8004D6F4(e, 1, 8);
        break;
    case 1:
    case 3:
        if (ABS(dz) > 150.0f) {
            fn_8004D6F4(e, 1, 1);
        } else if (away == 0) {
            if (fn_8019D630() & 1) {
                fn_8004D6F4(e, 1, 5);
            } else {
                fn_8004D6F4(e, 1, 6);
            }
        } else {
            fn_8004D6F4(e, 1, 9);
        }
        break;
    case 2:
        if (*(s16 *)((u8 *)e + 0x9C2) == 0) {
            fn_8004D6F4(e, 1, 7);
            (*(s16 *)((u8 *)e + 0x9C2))++;
            return 1;
        }
        if (ABS(dz) > 150.0f) {
            fn_8004D6F4(e, 1, 1);
        } else if (away == 0) {
            if (fn_8019D630() & 1) {
                fn_8004D6F4(e, 1, 5);
            } else {
                fn_8004D6F4(e, 1, 6);
            }
        } else {
            fn_8004D6F4(e, 1, 9);
        }
        *(s16 *)((u8 *)e + 0x9C2) = 0;
        return 1;
    }
    return 1;
}
