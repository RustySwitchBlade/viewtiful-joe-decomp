#include "types.h"
#include "game_math.h"

/* The player fields this function touches, by offset. */
typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 pad93[0x2AC - 0x93];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0x2D4 - 0x2C0];
    f32 referenceY;
    u8 pad2D8[0x796 - 0x2D8];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u8 pad7E8[0x10D2 - 0x7E8];
    s16 value10D2;
    s16 value10D4;
    u8 pad10D6[0x10D8 - 0x10D6];
    f32 value10D8;
} Player;

typedef struct GameWork {
    u8 pad0[0x524AC];
    u32 value524AC;
    u32 flags524B0;
} GameWork;

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct Entry {
    u8 pad0[0x16];
    u8 value16;
    u8 pad17[0x1A - 0x17];
    u8 value1A;
    u8 pad1B[0x38 - 0x1B];
} Entry;

extern GameWork *lbl_803381B0;
extern Entry lbl_802230B8[];
extern u8 lbl_80337690;

int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(Player *);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F73C(Player *, int, int);
s32 fn_80192A6C(void);
u32 fn_8019D630(void);

/*
 * Two-step state machine on state92. Step 0 calls fn_800E348C with 0x4D, 0x4C or 0x44, a different one each time
 * (lbl_80337690 counts 0 to 2), picks value2AC/value2B4 from lbl_802230B8 and sets value524AC. Step 1 waits for
 * fn_800E36CC, clears value524AC and calls fn_800FE8D8 or fn_800FE8C0, depending on state7E7 and on whether
 * position.y is more than 20 above referenceY; fn_800FE8C0(e, 1, 0x1E) follows in every case.
 */
void fn_8010BAB4(Player *e)
{
    switch (e->state92) {
    case 0:
        if (lbl_80337690 == 0) {
            fn_800E348C(e, 0x4D, 0, 0x10, 1);
        }
        if (lbl_80337690 == 1) {
            fn_800E348C(e, 0x4C, 0, 0x10, 1);
        }
        if (lbl_80337690 == 2) {
            fn_800E348C(e, 0x44, 0, 0x10, 1);
        }
        lbl_80337690++;
        if (lbl_80337690 > 2) {
            lbl_80337690 = 0;
        }
        e->value10D2 = 0;
        e->value10D4 = 0;
        e->value10D8 = 0.0f;
        e->value796 = 0;
        fn_8010F73C(e, 0xB, 8);
        e->value2BF = 1;
        e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
        e->value2B4 = lbl_802230B8[fn_80192A6C()].value1A;
        lbl_803381B0->value524AC = (u8)(fn_8019D630() % 10) + 5;
        lbl_803381B0->flags524B0 |= 2;
        e->state92++;
        /* fall through */
    case 1:
        if (fn_800E36CC(e) != 0) {
            fn_8010F73C(e, 0xA, 7);
            e->value2BF = 1;
            e->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            e->value2B4 = lbl_802230B8[fn_80192A6C()].value16;
            lbl_803381B0->value524AC = 0;
            if (e->transform.position.y > e->referenceY + 20.0f) {
                if (e->state7E7 == 0) {
                    fn_800FE8C0(e, 1, 0xF);
                } else {
                    fn_800FE8D8(e, 1, 0xF, 0, 1);
                }
            } else {
                if (e->state7E7 != 0) {
                    fn_800FE8D8(e, 1, 0xF, 0, 1);
                } else {
                    fn_800FE8C0(e, 1, 0);
                }
            }
            fn_800FE8C0(e, 1, 0x1E);
        }
        break;
    }
}
