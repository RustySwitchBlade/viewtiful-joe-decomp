#include "game.h"

/* The entity fields this file uses; game_entity.h does not name all of them. */
typedef struct {
    u8 pad0[0x84];
    u8 *node84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x174 - 0x90];
    u32 flags174;
    u32 flags178;
    u8 pad17C[0x18C - 0x17C];
    f32 value18C;
    u8 pad190[0x19C - 0x190];
    GameVec3 position19C;
    u8 pad1A8[0x1BC - 0x1A8];
    f32 value1BC;
    GameVec3 position1C0;
    u8 pad1CC[0x2F0 - 0x1CC];
    f32 value2F0;
    f32 value2F4;
    u8 pad2F8[0x974 - 0x2F8];
    f32 timer974;
    f32 timer978;
    f32 timer97C;
} Entity18E65C;

#define HEIGHT_52424 (*(f32 *)((u8 *)lbl_803381B0 + 0x52424))

s32 fn_8018A114(void *object, s32 index);
f32 fn_800DFDBC(s32 index);
void fn_8018F08C(s32 kind, GameVec3 *position, s32 color, f32 size);
void fn_8018F10C(s32 kind, GameVec3 *position, s32 color, s32 count, s32 flags, f32 size, f32 speed);
void fn_8018F408(s32 kind, GameVec3 *position, f32 size, s32 color, u32 flags);
void fn_8018F4B8(s32 kind, void *position, s32 color, f32 size, f32 speed, f32);
s32 fn_80129D10(s32, s32);

/* Raises the height at 0x2F4 to the area's (or Game's) and spawns effects and a sound when 0x2F4 or 0x2F0 lies
   between the y of the positions at 0x19C and 0x1C0. At or below 0x2F4 it also runs the repeating effect
   timers at 0x974-0x97C. */
void fn_8018E65C(Entity18E65C *e, s32 type, s32 area, s32 flags)
{
    GameVec3 pos;
    s16 effects[4][3] = {
        { 0x8236, 0x8237, 0x8238 },
        { 0x82E5, 0x82E6, 0x82E7 },
        { 0x8255, 0x8254, 0 },
        { 0x8250, 0x8246, 0 },
    };
    u16 sounds[4][3] = {
        { 0x6D, 0x6B, 0x6A },
        { 0x6D, 0x6B, 0x6A },
        { 0x6D, 0x6B, 0x6A },
        { 0x6D, 0x6C, 0x53 },
    };
    f32 height;
    s32 crossed;

    if (lbl_803381B0->flagsA70 & 0x8000000) return;
    if (!(e->flags178 & 0x40000)) return;

    height = -30000.0f;
    if (area != -1) {
        if (fn_8018A114(&e->position19C, area)) {
            height = fn_800DFDBC(area);
        }
    } else {
        height = HEIGHT_52424;
    }
    if (e->value2F4 <= height) {
        e->value2F4 = height;
    }
    if (flags & 4) {
        HEIGHT_52424 = e->value2F4;
    }

    crossed = 0;
    pos.x = e->position19C.x;
    pos.y = e->value2F4;
    pos.z = e->position19C.z;
    if (e->position19C.y != e->position1C0.y) {
        if (e->value2F4 >= e->position19C.y && e->value2F4 <= e->position1C0.y
            && (area == -1 || fn_8018A114(&e->position19C, area))) {
            crossed = 1;
            pos.x = e->position19C.x;
            pos.y = e->value2F4;
            pos.z = e->position19C.z;
        }
        if (e->value2F0 <= e->position19C.y && e->value2F0 >= e->position1C0.y
            && (area == -1 || fn_8018A114(&e->position1C0, area))) {
            crossed = 2;
            pos.x = e->position19C.x;
            pos.y = e->value2F0;
            pos.z = e->position19C.z;
        }
        if (crossed != 0) {
            if (e->flags8C & 0x100000) {
                fn_8018F10C(effects[type][1], &pos, 0xB0, 2, 0xF, 0.8f, 1.0f);
            } else {
                fn_8018F08C(effects[type][0], &pos, 0xB0, 1.0f);
                fn_8018F10C(effects[type][1], &pos, 0xB0, 4, 0xF, 0.8f, 1.0f);
                if (!(flags & 1)) {
                    fn_8018F408(effects[type][2], &pos, 0.09f, 0xB0, 0);
                    fn_8018F408(effects[type][2], &pos, 0.2f, 0xB0, 0);
                }
            }
            if (crossed == 1) {
                fn_80129D10(0, sounds[type][0]);
            } else {
                fn_80129D10(0, sounds[type][1]);
            }
            e->timer978 = 0.0f;
            e->timer974 = 0.0f;
        }
    }

    if (e->position19C.y > e->value2F4) return;
    e->flags174 |= 0x40;
    if (e->flags8C & 0x100000) return;
    if (e->position19C.y <= e->value2F4 - 100.0f) {
        if (flags & 2) {
            e->timer974 -= lbl_803381B0->value52478;
            if (e->timer974 <= 0.0f) {
                e->timer974 = 30.0f;
                fn_8018F10C(effects[type][1], &pos, 0xB0, 4, 0xF, 0.6f, 1.0f);
                if (!(flags & 1)) {
                    fn_8018F408(effects[type][2], &pos, 0.2f, 0xB0, 0);
                }
                fn_80129D10(0, sounds[type][2]);
            }
        } else if (!(e->flags178 & 0x100000) && type != 3) {
            e->timer97C -= lbl_803381B0->value52478;
            if (e->timer97C <= 0.0f) {
                e->timer97C = 120.0f;
                fn_8018F4B8(0, e->node84 + 0xA0, 0xF8, 2.0f, 0.02f, e->value2F4);
            }
        }
        e->flags174 |= 0x80;
    } else {
        if (e->value18C != e->value1BC || e->flags174 & 0x20) {
            e->timer974 -= lbl_803381B0->value52478;
            if (e->timer974 <= 0.0f) {
                e->timer974 = 30.0f;
                fn_8018F10C(effects[type][1], &pos, 0xB0, 4, 0xF, 0.6f, 1.0f);
                if (!(flags & 1)) {
                    fn_8018F408(effects[type][2], &pos, 0.2f, 0xB0, 0);
                }
                fn_80129D10(0, sounds[type][2]);
            }
        } else {
            e->timer974 = 0.0f;
        }
        e->timer978 -= lbl_803381B0->value52478;
        if (e->timer978 <= 0.0f) {
            e->timer978 = 50.0f;
            fn_8018F408(effects[type][2], &pos, 0.05f, 0xB0, 0);
        }
    }
}
