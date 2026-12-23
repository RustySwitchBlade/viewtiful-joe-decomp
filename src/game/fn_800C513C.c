#include "game.h"

#define AT(type, base, offset) (*(type *)((u8 *)(base) + (offset)))

typedef struct Vec3 { f32 x, y, z; } Vec3;

u8 *fn_8019C998(s32);
s32 fn_800C4A34(s32);
void fn_8019CAC0(void *);
void fn_800C37E0(void *);
void *fn_8019D610(s32, s32);
void *fn_801A5ADC(s32);
void fn_800EA618(void *, void *, s32);
void OSReport(const char *, ...);

/* Shared by the three spawners below, so it has a name. */
const char lbl_80200890[] = "NO PULL ESP ==> ID[%x] ANM[%x]\n";

u8 *fn_800C503C(s32 id, s32 tag, s32 model, s32 mode)
{
    s32 front = 0;
    u8 *effect;
    void *link;
    if (id & 0x8000) {
        front = 1;
        id &= ~0x8000;
    }
    effect = fn_8019C998(front);
    if (effect != 0) {
        if ((s16)fn_800C4A34(id) != 0) {
            fn_8019CAC0(effect);
        } else {
            if (model == 0) {
                AT(u8 *, effect, 0x8C) = (u8 *)lbl_803381B0 + 0x1988;
            } else {
                AT(void *, effect, 0x8C) = fn_8019D610(model, mode);
                AT(u32, effect, 0xD0) |= 0x10;
                link = fn_801A5ADC(model);
                if (link != 0) {
                    fn_800EA618(effect + 0x258, link, mode);
                }
            }
            effect[0xC9] = tag;
            AT(s16, effect, 0x226) = -1;
            AT(s16, effect, 0x222) = id;
            AT(s16, effect, 0x224) = id;
            return effect;
        }
    } else {
        OSReport(lbl_80200890, tag, id);
    }
    return 0;
}

u8 *fn_800C513C(s32 id, s32 tag, Vec3 *position)
{
    s32 front = 0;
    u8 *effect;
    if (id & 0x8000) {
        front = 1;
        id &= ~0x8000;
    }
    effect = fn_8019C998(front);
    if (effect != 0) {
        if (fn_800C4A34(id) != 0) {
            fn_8019CAC0(effect);
        } else {
            AT(u8 *, effect, 0x8C) = (u8 *)lbl_803381B0 + 0x1988;
            AT(f32, effect, 0x294) = AT(f32, effect, 0x4C) = AT(f32, effect, 0x264) = AT(f32, effect, 0x40) = position->x;
            AT(f32, effect, 0x298) = AT(f32, effect, 0x50) = AT(f32, effect, 0x268) = AT(f32, effect, 0x44) = position->y;
            AT(f32, effect, 0x29C) = AT(f32, effect, 0x54) = AT(f32, effect, 0x26C) = AT(f32, effect, 0x48) = position->z;
            AT(s16, effect, 0x226) = -1;
            effect[0xC9] = tag;
            AT(s16, effect, 0x222) = id;
            AT(s16, effect, 0x224) = id;
            return effect;
        }
    } else {
        OSReport(lbl_80200890, tag, id);
    }
    return 0;
}

u8 *fn_800C5228(s32 id, s32 tag, Vec3 *position, s32 parent)
{
    s32 front = 0;
    u8 *effect;
    if (id & 0x8000) {
        front = 1;
        id &= ~0x8000;
    }
    effect = fn_8019C998(front);
    if (effect != 0) {
        if (fn_800C4A34(id) != 0) {
            fn_8019CAC0(effect);
        } else {
            AT(u8 *, effect, 0x8C) = (u8 *)lbl_803381B0 + 0x1988;
            AT(f32, effect, 0x40) = position->x;
            AT(f32, effect, 0x44) = position->y;
            AT(f32, effect, 0x48) = position->z;
            AT(void *, effect, 0x110) = fn_800C37E0;
            AT(s16, effect, 0x226) = parent;
            effect[0xC9] = tag;
            AT(s16, effect, 0x222) = id;
            AT(s16, effect, 0x224) = id;
            return effect;
        }
    } else {
        OSReport(lbl_80200890, tag, id);
    }
    return 0;
}
