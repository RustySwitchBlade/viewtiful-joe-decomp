#include "types.h"
#include "game_math.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x2D4 - 0x78];
    f32 referenceY;
    u8 pad2D8[0x2FC - 0x2D8];
    u32 state2FC;
    u8 pad300[0x796 - 0x300];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u32 flags7E8;
    u8 pad7EC[0x10E4 - 0x7EC];
    u8 value10E4;
    u8 pad10E5[0x10EB - 0x10E5];
    u8 value10EB;
    f32 value10EC;
} Player;

typedef struct GameWork {
    u8 pad0[0x160];
    u8 value160;
    u8 pad161[0xA88 - 0x161];
    u32 flagsA88;
} GameWork;

/* Controller input words. */
typedef struct PadState {
    u8 pad0[0x14];
    u32 held;
    u32 pressed;
} PadState;

extern GameWork *lbl_803381B0;
extern PadState lbl_8026E940;

void fn_800FE8C0(Player *, s32, s32);
void fn_800FF638(Player *, s32);
s32 fn_800FFF8C(Player *);
void fn_80101DDC(Player *);
s32 fn_80105D04(Player *);
s32 fn_8010AF28(Player *);

/*
 * Picks the next state: three checks, each of which may set a state itself, then, only while value796 is set,
 * sub-state 0xF when position.y is more than 20 above referenceY, then the held and pressed input words.
 */
void fn_80102330(Player *e)
{
    if (fn_800FFF8C(e) != 0) {
        return;
    }
    if (fn_80105D04(e) != 0) {
        return;
    }
    if (fn_8010AF28(e) != 0) {
        return;
    }
    if (e->value796 == 0) {
        return;
    }
    if (e->transform.position.y > e->referenceY + 20.0f) {
        if (e->state7E7 == 0) {
            fn_800FE8C0(e, 1, 0xF);
            return;
        }
    } else if (e->state7E7 == 0 && (lbl_8026E940.held & 0x03080008)) {
        fn_80101DDC(e);
        return;
    }
    if (lbl_803381B0->flagsA88 & 0x80000000) {
        return;
    }
    if ((lbl_8026E940.pressed & 0x800) && (lbl_8026E940.held & 0x0C040004) && e->state7E7 == 0
        && !(e->transform.position.y > e->referenceY + 20.0f)) {
        e->value10EB = 0;
        e->value10EC = 0.0f;
        fn_800FE8C0(e, 1, 9);
        return;
    }
    if ((lbl_8026E940.pressed & 0x100) && !(lbl_803381B0->flagsA88 & 0x40000000)) {
        if (e->state7E7 == 0) {
            if ((lbl_8026E940.held & 0x0C040004) && (e->state2FC & 0xFF000000) == 0x7F000000) {
                e->referenceY = 0.0f;
                fn_800FE8C0(e, 1, 0xC);
                return;
            }
            fn_800FF638(e, 0);
            return;
        }
        if (e->value10E4 != 0 || lbl_803381B0->value160 == 8) {
            if (!(e->flags7E8 & 0x200) || lbl_803381B0->value160 == 7) {
                fn_800FF638(e, 1);
            }
        }
    }
}
