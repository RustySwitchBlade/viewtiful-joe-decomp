#include "game.h"
extern s32 fn_800DDBAC(s32, void *, void **, s16 *);
extern void PSMTXMultVec(void *, void *, void *);
void fn_800DD4F4(s32 type, void *object) {
    void *base;
    volatile s16 count;
    u8 *entry;
    fn_800DDBAC(type, object, &base, (s16 *)&count);
    entry = (u8 *)base;
    while (entry < (u8 *)base + count * 0x60) {
        if (*(u32 *)entry & 1)
            PSMTXMultVec(*(void **)(entry + 0x2C), entry + 4, entry + 0x40);
        entry += 0x60;
    }
}
