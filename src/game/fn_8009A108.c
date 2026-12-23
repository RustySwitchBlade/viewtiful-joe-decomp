#include "game.h"

void fn_800A270C(void *, s32);
void fn_8009AE8C(void *);
void *fn_800A2080(void *, s32);
void fn_80129D10(s32, s32);

void fn_8009A108(void *arg0) {
    u8 *e = (u8 *)arg0;
    u8 *work = e + 0x5E8;
    u8 state;
    u8 eventState;
    void *object;

    state = e[0x90];
    if (state == 3 || *(s16 *)(work + 0x102) == 0)
        return;

    eventState = e[0x95];
    if (eventState == 1) {
        if ((*(u32 *)(*(u8 **)(work + 0xC0) + 0x38) & 0x02000000) != 0)
            *(s16 *)(e + 0xFAC) = 0;
        else
            fn_800A270C(arg0, 0x32);

        if (*(s16 *)(e + 0xFAC) <= 0) {
            e[0x796] = 0;
            *(u32 *)(e + 0x7A8) |= 0x10;
            *(u32 *)(e + 0x7A8) |= 0x80000000;
            fn_8009AE8C(arg0);
            return;
        }

        e[0x90] = e[0xFA8];
        e[0x91] = e[0xFA9];
        e[0x92] = e[0xFAA];
        e[0x93] = e[0xFAB];
        return;
    }

    if (eventState == 3) {
        fn_800A2080(arg0, 0);
        fn_80129D10(0, 0x70);
        *(u32 *)(e + 0x7A8) |= 0x80000000;
        return;
    }
    object = fn_800A2080(arg0, 0);
    if (object != 0) {
        *(GameVec3 *)((u8 *)object + 0x40) = *(GameVec3 *)(e + 0x60);
        *((u8 *)object + 0x24C) = 0xFF;
    }
    fn_80129D10(0, 0x70);
    *(u32 *)(e + 0x7A8) |= 0x80000000;
}
