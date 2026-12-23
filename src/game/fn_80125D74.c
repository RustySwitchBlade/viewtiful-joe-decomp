#include "game.h"

void fn_80125AD4(u8 *obj);
void fn_80125B94(u8 *obj);
void MIXSetInput(s32 voice, s32 value);
void MIXSetPan(s32 voice, s8 value);
void MIXSetSPan(s32 voice, s8 value);

void fn_80125D74(u8 *obj) {
    s32 voice = *(s32 *)(obj + 0xC8);
    if (voice != 0) {
        if (obj[0xB] & 1) {
            if (!(obj[0xB] & 4)) {
                { register u8 *a __asm__("r3"); __asm__ volatile("" ::: "r3"); a = obj; __asm__ volatile(""); fn_80125AD4(a); }
            }
            MIXSetInput(*(s32 *)(obj + 0xC8), *(s32 *)(obj + 0x34));
            if (*(s32 *)(obj + 0x1C) & 1) {
                MIXSetInput(*(s32 *)(obj + 0xCC), *(s32 *)(obj + 0x34));
            }
        }
        if (obj[0xB] & 2) {
            fn_80125B94(obj);
            if (*(s32 *)(obj + 0x1C) & 1) {
                MIXSetPan(*(s32 *)(obj + 0xC8), 0);
                MIXSetPan(*(s32 *)(obj + 0xCC), 0x7F);
                MIXSetSPan(*(s32 *)(obj + 0xC8), (s8)obj[0x41]);
                MIXSetSPan(*(s32 *)(obj + 0xCC), (s8)obj[0x41]);
            } else {
                MIXSetPan(*(s32 *)(obj + 0xC8), (s8)obj[0x28]);
                MIXSetSPan(*(s32 *)(obj + 0xC8), (s8)obj[0x41]);
            }
        }
        voice = 0;
    }
    obj[0xB] = voice;
}
