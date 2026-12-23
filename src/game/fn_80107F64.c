#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0xA0 - 0x78];
    s16 countA0;
    s16 countA2;
    f32 timerA4;
    f32 timerA8;
    u8 padAC[0x10E4 - 0xAC];
    u8 value10E4;
    u8 pad10E5[0x1100 - 0x10E5];
    f32 value1100;
} Player;

typedef struct GameWork {
    u8 pad0[0xAA4];
    u32 flagsAA4;
    u32 flagsAA8;
    u32 flagsAAC;
    u8 padAB0[0x52484 - 0xAB0];
    f32 value52484;
} GameWork;

typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800FE8C0(Player *, s32, s32);

/*
 * Moves the entity in y and z by the held direction bits, step * 6.0f on two axes or step * 8.0f on one; moving in y
 * alone also turns rotation.z, up to 0.3926991f either way. timerA4 and timerA8 count up to 8.0f. If value10E4 is set,
 * held 0x900 (once timerA4 is 8.0f) and pressed 0x400 each either call fn_800FE8C0 or add to countA0 or countA2,
 * depending on flagsAA4 and flagsAAC. While none of held 0xC000C is set, rotation.z goes back to 0.
 */
void fn_80107F64(Player *e)
{
    f32 step = lbl_803381B0->value52484 * e->value1100;

    if (lbl_8026E940.held & 0x01000000) {
        e->transform.position.y += step * 6.0f;
        e->transform.position.z -= step * 6.0f;
    } else if (lbl_8026E940.held & 0x02000000) {
        e->transform.position.y += step * 6.0f;
        e->transform.position.z += step * 6.0f;
    } else if (lbl_8026E940.held & 0x04000000) {
        e->transform.position.y -= step * 6.0f;
        e->transform.position.z -= step * 6.0f;
    } else if (lbl_8026E940.held & 0x08000000) {
        e->transform.position.y -= step * 6.0f;
        e->transform.position.z += step * 6.0f;
    } else if (lbl_8026E940.held & 0x00080000) {
        e->transform.position.y += step * 8.0f;
        e->transform.rotation.z -= 0.04f;
        if (e->transform.rotation.z < -0.3926991f) {
            e->transform.rotation.z = -0.3926991f;
        }
    } else if (lbl_8026E940.held & 0x00040000) {
        e->transform.position.y -= step * 8.0f;
        e->transform.rotation.z += 0.04f;
        if (e->transform.rotation.z > 0.3926991f) {
            e->transform.rotation.z = 0.3926991f;
        }
    } else if (lbl_8026E940.held & 0x00010000) {
        e->transform.position.z -= step * 8.0f;
    } else if (lbl_8026E940.held & 0x00020000) {
        e->transform.position.z += step * 8.0f;
    } else if ((lbl_8026E940.held & 9) == 9) {
        e->transform.position.y += step * 6.0f;
        e->transform.position.z -= step * 6.0f;
    } else if ((lbl_8026E940.held & 0xA) == 0xA) {
        e->transform.position.y += step * 6.0f;
        e->transform.position.z += step * 6.0f;
    } else if ((lbl_8026E940.held & 5) == 5) {
        e->transform.position.y -= step * 6.0f;
        e->transform.position.z -= step * 6.0f;
    } else if ((lbl_8026E940.held & 6) == 6) {
        e->transform.position.y -= step * 6.0f;
        e->transform.position.z += step * 6.0f;
    } else if (lbl_8026E940.held & 8) {
        e->transform.position.y += step * 8.0f;
        e->transform.rotation.z -= 0.04f;
        if (e->transform.rotation.z < -0.3926991f) {
            e->transform.rotation.z = -0.3926991f;
        }
    } else if (lbl_8026E940.held & 4) {
        e->transform.position.y -= step * 8.0f;
        e->transform.rotation.z += 0.04f;
        if (e->transform.rotation.z > 0.3926991f) {
            e->transform.rotation.z = 0.3926991f;
        }
    } else if (lbl_8026E940.held & 1) {
        e->transform.position.z -= step * 8.0f;
    } else if (lbl_8026E940.held & 2) {
        e->transform.position.z += step * 8.0f;
    }

    e->timerA4 += step;
    if (e->timerA4 > 8.0f) {
        e->timerA4 = 8.0f;
    }
    e->timerA8 += step;
    if (e->timerA8 > 8.0f) {
        e->timerA8 = 8.0f;
    }

    if (e->value10E4 != 0) {
        if ((lbl_8026E940.held & 0x900) && e->timerA4 >= 8.0f) {
            if (lbl_803381B0->flagsAA4 & 0x01000000) {
                fn_800FE8C0(e, 1, 0x19);
            } else if (lbl_803381B0->flagsAA4 & 0x08000000) {
                if ((lbl_803381B0->flagsAAC & 0xFFC0) != 0xFFC0) {
                    e->countA0++;
                }
            } else {
                if ((lbl_803381B0->flagsAAC & 0xE000) != 0xE000) {
                    e->countA0++;
                }
            }
        }
        if (lbl_8026E940.pressed & 0x400) {
            if (lbl_803381B0->flagsAA4 & 0x01000000) {
                fn_800FE8C0(e, 1, 0x1A);
            } else if (lbl_803381B0->flagsAA4 & 0x08000000) {
                if ((lbl_803381B0->flagsAAC & 0x3E) != 0x3E) {
                    e->countA2++;
                }
            } else {
                if ((lbl_803381B0->flagsAAC & 0x30) != 0x30) {
                    e->countA2++;
                }
            }
        }
    }

    if (!(lbl_8026E940.held & 0x000C000C)) {
        if (e->transform.rotation.z < 0.0f) {
            e->transform.rotation.z += 0.04f;
            if (e->transform.rotation.z > 0.0f) {
                e->transform.rotation.z = 0.0f;
            }
        } else if (e->transform.rotation.z > 0.0f) {
            e->transform.rotation.z -= 0.04f;
            if (e->transform.rotation.z < 0.0f) {
                e->transform.rotation.z = 0.0f;
            }
        }
    }
}
