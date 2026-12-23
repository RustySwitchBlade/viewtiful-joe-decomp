#include "game.h"

void fn_800A3F44(void *, s32);
void fn_80129E1C(void *, s32, s32);
void fn_800FE8C0(void *, s32, s32);
struct __attribute__((packed)) FrameTable { s32 pair0; s32 pair1; s16 last; };
extern const struct FrameTable lbl_801FEB58;

void fn_8009F020(void *arg0) {
    u8 *e = (u8 *)arg0;
    struct FrameTable table;
    s32 index;
    u32 next;
    s32 nextSigned;
    table = lbl_801FEB58;
    if ((*(u32 *)(e + 0x7A8) & 0x10) == 0) {
        e[0x830] = 0;
        fn_800A3F44(arg0, 1);
        if ((*(u32 *)((u8 *)lbl_803381B0 + 0xA70) & 0x08000000) == 0) {
            index = *(s16 *)(e + 0xA2);
            fn_80129E1C(arg0, *(u16 *)((u8 *)&table + index * 2), 0);
            next = *(u16 *)(e + 0xA2);
            next++;
            nextSigned = (s16)next;
            *(u16 *)(e + 0xA2) = next;
            if (nextSigned > 4) {
                *(s16 *)(e + 0xA2) = 5;
                fn_800FE8C0(arg0, 1, 1);
                return;
            }
        }
        fn_800FE8C0(arg0, 1, 0);
    }
}
