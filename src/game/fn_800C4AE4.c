#include "game.h"

typedef struct Animation {
    u16 width0;
    u16 height2;
    s16 value4;
    s16 value6;
    u16 count8;
    u8 padA;
    u8 flagsB;
    u8 valueC;
    u8 padD[3];
    u8 durations10[1];
} Animation;

typedef struct Effect {
    u8 pad0[0xC9];
    s8 valueC9;
    u8 padCA[0xD0 - 0xCA];
    u32 flagsD0;
    s16 valueD4;
    u8 columnsD6;
    u8 frameD7;
    u32 countD8;
    Animation *animationDC;
    f32 valueE0;
    f32 valueE4;
    u8 padE8[0xEC - 0xE8];
    f32 widthEC;
    f32 heightF0;
    u8 padF4[0xF8 - 0xF4];
    f32 valueF8;
    f32 valueFC;
    u8 pad100[0x104 - 0x100];
    f32 time104;
    u16 time108;
    u8 row10A;
    u8 step10B;
    u8 pad10C[0x222 - 0x10C];
    u16 value222;
} Effect;

typedef struct Tables {
    u8 pad0[0x4C308];
    Animation *animations[0x500];
    u16 slots[0x500];
} Tables;

s32 fn_800C4A34(s32 id);
s32 fn_800C4C4C(Effect *);
void fn_8019CAC0(Effect *);
void OSReport(const char *, ...);

/*
 * Gives the effect the animation with this id and copies its cell size, offsets, count and flags. Without offsets, and
 * unless flag 0x20 is set, half the cell size is used. Returns 1 if there is no such animation, else fn_800C4C4C's
 * result for the first update.
 */
s32 fn_800C4AE4(Effect *e, s32 id, u8 row)
{
    Tables *tables = (Tables *)lbl_803381B0;
    Animation *animation = tables->animations[tables->slots[id]];
    s32 result = fn_800C4A34(id);

    if (result != 0) {
        return result;
    }
    e->animationDC = animation;
    e->widthEC = animation->width0;
    e->heightF0 = animation->height2;
    e->valueF8 = animation->value4;
    e->valueFC = animation->value6;
    e->countD8 = animation->count8;
    e->columnsD6 = 0x400 / animation->width0;
    e->flagsD0 |= animation->flagsB << 8;
    e->row10A = row;
    if (!(e->flagsD0 & 0x20) && animation->value4 == 0 && animation->value6 == 0) {
        e->valueF8 = e->widthEC * 0.5f;
        e->valueFC = e->heightF0 * 0.5f;
    }
    return fn_800C4C4C(e);
}

/*
 * Updates the cell offsets for the current frame and advances the frame, backwards when flag 0x800 is set.
 * Returns 4 without animation data, 1, 2 or 3 when the end was passed (by the mode in flagsD0), else 0.
 */
s32 fn_800C4C4C(Effect *e)
{
    s32 result = 0;
    u8 duration;

    if (e->animationDC == NULL) {
        fn_8019CAC0(e);
        OSReport("NO ANM DATA ==> ESP ID [%x] ANM ID[%x]\n", e->valueC9, e->value222);
        return 4;
    }
    e->valueE0 = (u8)(e->frameD7 % e->columnsD6) * e->widthEC;
    e->valueE4 = (e->frameD7 / e->columnsD6) * e->heightF0;
    if (e->flagsD0 & 0x800) {
        if (e->animationDC->valueC == 0) {
            duration = 1;
        } else {
            duration = e->animationDC->durations10[e->row10A * e->countD8 + e->frameD7];
        }
        if (!(e->flagsD0 & 8)) {
            e->time104 += (u32)e->step10B * lbl_803381B0->value52478;
        } else {
            e->time104 += (u32)e->step10B;
        }
        e->time108 = e->time104;
        while ((e->time108 >> 4) > duration) {
            e->time108 += duration << 4;
            e->time104 = e->time108;
            if (e->frameD7 == 0) {
                switch ((e->flagsD0 >> 8) & 3) {
                case 0:
                    e->frameD7 = 0;
                    result = 1;
                    break;
                case 1:
                    e->frameD7 = e->countD8 - 1;
                    result = 3;
                    break;
                case 2:
                    e->frameD7 = 0;
                    result = 2;
                    break;
                }
            } else {
                e->frameD7--;
            }
        }
    } else {
        if (e->animationDC->valueC == 0) {
            duration = 1;
        } else {
            duration = e->animationDC->durations10[e->row10A * e->countD8 + e->frameD7];
        }
        if (!(e->flagsD0 & 8)) {
            e->time104 += (u32)e->step10B * lbl_803381B0->value52478;
        } else {
            e->time104 += (u32)e->step10B;
        }
        e->time108 = e->time104;
        while ((e->time108 >> 4) > duration) {
            e->frameD7++;
            e->time108 -= duration << 4;
            e->time104 = e->time108;
            if (e->frameD7 >= e->countD8) {
                switch ((e->flagsD0 >> 8) & 3) {
                case 0:
                    result = 1;
                    break;
                case 1:
                    e->frameD7 -= e->countD8;
                    result = 3;
                    break;
                case 2:
                    e->frameD7 = e->countD8 - 1;
                    result = 2;
                    break;
                }
            }
        }
    }
    return result;
}
