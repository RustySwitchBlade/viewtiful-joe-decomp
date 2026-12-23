#include "game.h"
#define FABS(x) ((x) < 0.0f ? -(x) : (x))
int fn_8019D630(void);
int fn_8004D6F4(GameEntity *e, int a, int b);
int fn_8004E3F4(GameEntity *e) {
    int outside;
    f32 dz = e->transform.position.z - lbl_802C6280.transform.position.z;
    if ((dz < 0.0f && FABS(e->transform.rotation.y) < 1.5707964f)
        || (dz > 0.0f && FABS(e->transform.rotation.y) > 1.5707964f)) {
        outside = 0;
    } else {
        outside = 1;
    }
    switch (*(s16 *)((u8 *)e + 0x9B4)) {
    case 1:
    case 2:
        if (FABS(dz) > 150.0f) {
            fn_8004D6F4(e, 1, 1);
        } else if (outside == 0) {
            if (fn_8019D630() & 1) {
                fn_8004D6F4(e, 1, 5);
            } else {
                fn_8004D6F4(e, 1, 6);
            }
        } else {
            fn_8004D6F4(e, 1, 9);
        }
        return 1;
    case 0:
    case 3:
        fn_8004D6F4(e, 1, 0);
        return 1;
    }
    return 0;
}
