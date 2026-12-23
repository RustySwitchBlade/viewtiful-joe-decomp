#include "types.h"
#include "game_math.h"

typedef struct HitDef HitDef;

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x92 - 0x78];
    u8 state92;
    u8 state93;
    u8 pad94[0x268 - 0x94];
    GameVec3 offset268;
    u8 pad274[0x2D4 - 0x274];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7E7 - 0x797];
    u8 state7E7;
    u8 pad7E8[0x106C - 0x7E8];
    void *link106C;
    u8 pad1070[0x10D2 - 0x1070];
    u16 value10D2;
    u8 pad10D4[0x10EA - 0x10D4];
    u8 value10EA;
    u8 value10EB;
    f32 value10EC;
    f32 value10F0;
} Player;

typedef struct GameWork {
    u8 pad0[0x52484];
    f32 value52484;
} GameWork;

extern GameWork *lbl_803381B0;
extern u32 lbl_8026E954[];
extern HitDef lbl_80226D00;
extern u8 lbl_80227220[][2];

s32 fn_800C3358(void *, s32);
void fn_800DD9A0(Player *, HitDef *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(void *);
void fn_800E9668(GameTransform *, const GameVec3 *);
s32 fn_800FE750(Player *, u32, u32);
void fn_800FE8C0(Player *, int, int);
void fn_800FE8D8(Player *, int, int, int, int);
void fn_8010F614(Player *, s32, s32, s32);
void fn_8010F9EC(Player *, s32);
void fn_8010FB48(Player *, int);
void *fn_80129D10(s32, s32);
void fn_8019CAC0(void *);
u32 fn_8019D630(void);
void fn_8019D93C(Player *);

/*
 * State handler. State 0 sets angle2EC and rotation.y from the pad word lbl_8026E954. State 1 passes the HitDef
 * lbl_80226D00 to fn_800DD9A0 when fn_800FE750 returns nonzero for entry 8 of lbl_80227220, and picks the next
 * state with fn_800FE8C0 or fn_800FE8D8 when fn_800E36CC returns nonzero.
 */
void fn_80102C18(Player *e)
{
    f32 time;
    void *link;
    s32 r;

    time = lbl_803381B0->value52484;
    switch (e->state92) {
    case 0:
        fn_800E348C(e, 0x13, 0, 0x10, 2);
        fn_80129D10(0, 2);
        fn_80129D10(0, 0x33);
        fn_8010F614(e, 0, 0, 0);
        if (lbl_8026E954[0] & 0x04010000) {
            e->transform.rotation.y = e->angle2EC = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x08020000) {
            e->transform.rotation.y = e->angle2EC = 0.0f;
        } else {
            e->transform.rotation.y = e->angle2EC;
        }
        if (e->transform.rotation.y < 1.5707964f) {
            e->value10EB |= 1;
        } else {
            e->value10EB |= 2;
        }
        fn_8010F9EC(e, 8);
        e->value10D2 = 0;
        e->value796 = 0;
        e->value10EA = 0;
        e->state93 = 0;
        e->value10F0 = 0.0f;
        e->state92++;
    case 1:
        if (e->transform.position.y > e->referenceY + 20.0f) {
            if (e->state7E7 == 0) {
                e->state7E7 |= 1;
            }
        }
        if (e->value796 != 0 && e->state93 == 0) {
            if (fn_8019D630() & 0x80) {
                if (fn_8019D630() & 1) {
                    fn_80129D10(0, 0x24);
                } else {
                    fn_80129D10(0, 0x25);
                }
            }
            e->value10EC = 120.0f;
            e->state93++;
        }
        if (fn_800E36CC(e) != 0) {
            if (e->transform.position.y > e->referenceY + 20.0f && e->state7E7 == 0) {
                fn_800FE8C0(e, 1, 0xF);
            } else if (e->state7E7 != 0) {
                fn_800FE8D8(e, 1, 0xF, 0, 1);
            } else {
                fn_8019D93C(e);
                fn_800FE8C0(e, 1, 5);
            }
        }
        fn_800E9668(&e->transform, &e->offset268);
        if (fn_800FE750(e, lbl_80227220[8][0], lbl_80227220[8][1]) != 0) {
            fn_800DD9A0(e, &lbl_80226D00);
        }
        r = fn_800FE750(e, 0, lbl_80227220[8][1]);
        if (r != 0) {
            fn_8010FB48(e, 8);
        } else {
            link = e->link106C;
            if (link != 0) {
                if (fn_800C3358(link, 0x163) != 0) {
                    fn_8019CAC0(link);
                }
                e->link106C = 0;
            }
        }
        if (e->value10EC > 0.0f) {
            e->value10EC -= time;
        }
        break;
    }
}
