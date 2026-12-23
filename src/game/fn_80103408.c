#include "game.h"
#include "game_entity.h"

typedef struct Player {
    GameTransform transform;
    u8 pad78[0x84 - 0x78];
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x92 - 0x90];
    u8 state92;
    u8 pad93[0xA4 - 0x93];
    f32 timerA4;
    f32 timerA8;
    u8 padAC[0x174 - 0xAC];
    u32 flags174;
    u8 pad178[0x2D4 - 0x178];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x796 - 0x2F0];
    u8 value796;
    u8 pad797[0x7EC - 0x797];
    f32 value7EC;
    u8 pad7F0[0x1070 - 0x7F0];
    void *link1070;
    u8 pad1074[0x10D4 - 0x1074];
    u16 value10D4;
    u8 pad10D6[0x10E8 - 0x10D6];
    u8 value10E8;
    u8 pad10E9[0x10F0 - 0x10E9];
    f32 value10F0;
    u8 pad10F4[0x1100 - 0x10F4];
    f32 value1100;
} Player;

extern u32 lbl_8026E954[];
extern u8 lbl_80226E18[];

s32 fn_800C3358(void *, s32);
GameWorldObject *fn_800C503C(int, int, u32, int);
void fn_800DD9A0(Player *, void *);
int fn_800E348C(Player *, int, int, int, int);
int fn_800E36CC(void *);
void fn_800FE808(Player *, f32, f32);
void fn_800FE8C0(Player *, int, int);
void fn_8010FE0C(Player *, s32);
void fn_8010FF68(Player *, int);
void *fn_80129D10(s32, s32);
void fn_8019CAC0(void *);
void fn_8019D93C(Player *);

/*
 * State handler. States 3 and 6 submit the HitDef lbl_80226E18 while value796 is 0, spawn an object
 * 0x128 each time timerA8 reaches 3.0 (unless flags174 has 0x80) and call fn_800FE808 with the facing angle.
 */
void fn_80103408(Player *e)
{
    GameWorldObject *object;
    void *link;
    f32 time;
    f32 dt;

    time = lbl_803381B0->value52484;
    dt = time * e->value1100;
    e->flags8C |= 0x800;
    switch (e->state92) {
    case 0:
        if (lbl_8026E954[0] & 0x04010001) {
            e->angle2EC = 3.1415927f;
        } else if (lbl_8026E954[0] & 0x08020002) {
            e->angle2EC = 0.0f;
        }
        e->transform.rotation.y = e->angle2EC;
        fn_80129D10(0, 0x4D);
        fn_800E348C(e, 0x21, 0, 0x10, 0);
        e->transform.position.y = e->referenceY + 5.0f;
        e->value10D4 = 0;
        e->value796 = 0;
        e->state92++;
    case 1:
        e->value7EC = dt * 1.8f;
        if (fn_800E36CC(e) != 0) {
            fn_80129D10(0, 0x28);
            e->state92++;
        }
        break;
    case 2:
        fn_8010FE0C(e, 8);
        fn_800E348C(e, 0x22, 0, 0x10, 1);
        e->timerA8 = e->value10F0 = 0.0f;
        e->state92++;
    case 3:
        fn_8010FF68(e, 8);
        e->timerA8 += time;
        if (e->timerA8 >= 3.0f) {
            if (!(e->flags174 & 0x80)) {
                object = fn_800C503C(0x128, 1, e->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    if (e->angle2EC == 3.1415927f) {
                        object->flagsD0 |= 4;
                    }
                    object->position90.z = 0.6f;
                    object->vector58.y = 1.5f;
                    object->value9C = 0.04f;
                }
            }
            e->timerA8 = 0.0f;
        }
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80226E18);
        } else {
            e->state92 = 4;
        }
        fn_800FE808(e, dt * 20.0f, e->transform.rotation.y);
        e->value7EC = dt * 1.8f;
        if (fn_800E36CC(e) != 0) {
            if (e->value10E8 == 1) {
                e->state92 = 6;
                e->timerA4 = 0.0f;
            } else {
                e->state92 = 4;
            }
        }
        break;
    case 4:
        fn_800E348C(e, 0x23, 0, 0x10, 2);
        link = e->link1070;
        if (link != NULL) {
            if (fn_800C3358(link, 0x163) != 0) {
                fn_8019CAC0(link);
            }
            e->link1070 = NULL;
        }
        e->state92++;
    case 5:
        e->value7EC += dt * 0.7f;
        if (fn_800E36CC(e) != 0) {
            fn_8019D93C(e);
            fn_800FE8C0(e, 1, 5);
        }
        break;
    case 6:
        fn_8010FF68(e, 8);
        fn_800E36CC(e);
        e->timerA8 += time;
        if (e->timerA8 >= 3.0f) {
            if (!(e->flags174 & 0x80)) {
                object = fn_800C503C(0x128, 1, e->value84, 0x13);
                if (object != NULL) {
                    object->flagsD0 |= 0x2000;
                    if (e->angle2EC == 3.1415927f) {
                        object->flagsD0 |= 4;
                    }
                    object->position90.z = 0.6f;
                    object->vector58.y = 1.5f;
                    object->value9C = 0.04f;
                }
            }
            e->timerA8 = 0.0f;
        }
        if (e->value796 == 0) {
            fn_800DD9A0(e, lbl_80226E18);
        } else {
            e->state92 = 4;
        }
        e->timerA4 += time;
        if (e->timerA4 >= 6.0f) {
            e->state92 = 4;
        }
        if (e->value10E8 == 0) {
            e->state92 = 4;
        }
        fn_800FE808(e, dt * 20.0f, e->transform.rotation.y);
        e->value7EC = dt * 1.8f;
        break;
    }
}
