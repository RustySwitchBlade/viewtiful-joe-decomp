#include "game.h"

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91;
    u8 step;
    u8 pad93[0xA4 - 0x93];
    f32 timerA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *parts[3];
} Ctl580BC;

/* A field of the main work area that game.h does not name yet. */
typedef struct {
    u8 pad0[0x144];
    u32 flags144;
} GameFlags;

void fn_8018A344(s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8018B6EC(GameEntity *, s32);
s32 fn_8012A0C4(s32, s32);
s32 fn_80129D10(s32, s32);
void fn_80129E1C(void *, s32, s32);
void fn_800FE8C0(GameEntity *, s32, s32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_8018A744(void *e, int a);
void fn_8019CF9C(void *);

/* State 0 waits for two flags of the main work area. State 1 creates three objects one after the other, waiting each
 * time until bit 0x10 of the object's flags790 is clear. State 2 calls fn_800FE8C0(object, 1, 1) on each of them and
 * then ends with fn_8018A744 and fn_8019CF9C. */
void fn_801580BC(Ctl580BC *e) {
    f32 depths[3] = {13600.0f, 13800.0f, 13976.0f};
    GameEntity *obj;
    s16 i;

    switch (e->state) {
    case 0:
        if ((((GameFlags *)lbl_803381B0)->flags144 & 0x08000000) && (lbl_803381B0->flagsAB0 & 0x08000000)) {
            fn_8018A344(3, 0);
            e->state++;
        }
        break;
    case 1:
        switch (e->step) {
        case 0:
            fn_800050EC(0, 0, 1);
            fn_80004FF8(1725.0f, 970.0f, 9272.0f, 0.46f, 4.47f, 200.0f);
            e->timerA4 += 1.0f;
            if (e->timerA4 > 60.0f) {
                e->step++;
            }
            break;
        case 1:
            obj = fn_8009F3C4(-1, 0x6B707, 8, 0, 6, 3.1415927f, 0.0f, 900.0f, depths[0], 0x100211, 0, 0);
            e->parts[0] = obj;
            if (obj != NULL) {
                fn_8018B6EC(obj, 0);
                e->step++;
            }
            /* fall through */
        case 2:
            obj = e->parts[0];
            if (!fn_8012A0C4(0, 0x3A)) {
                fn_80129D10(0, 0x3A);
            }
            if (!(obj->flags790 & 0x10)) {
                obj->angle194 = 0.0f;
                fn_800FE8C0(obj, 6, 0);
                fn_800E348C(obj, 8, 0, 1, 5);
                fn_80129D10(0, 0x5A);
                e->step++;
            }
            break;
        case 3:
            obj = fn_8009F3C4(-1, 0x6B707, 8, 0, 6, 3.1415927f, 0.0f, 900.0f, depths[1], 0x100211, 0, 0);
            e->parts[1] = obj;
            if (obj != NULL) {
                fn_8018B6EC(obj, 0);
                e->step++;
            }
            break;
        case 4:
            obj = e->parts[1];
            if (!fn_8012A0C4(0, 0x3A)) {
                fn_80129D10(0, 0x3A);
            }
            if (!(obj->flags790 & 0x10)) {
                obj->angle194 = 0.0f;
                fn_800FE8C0(obj, 6, 0);
                fn_800E348C(obj, 8, 0, 1, 5);
                fn_80129D10(0, 0x5A);
                e->step++;
            }
            break;
        case 5:
            obj = fn_8009F3C4(-1, 0x6B707, 8, 0, 6, 3.1415927f, 0.0f, 900.0f, depths[2], 0x100211, 0, 0);
            e->parts[2] = obj;
            if (obj != NULL) {
                fn_8018B6EC(obj, 0);
                e->step++;
            }
            break;
        case 6:
            obj = e->parts[2];
            if (!fn_8012A0C4(0, 0x3A)) {
                fn_80129D10(0, 0x3A);
            }
            if (!(obj->flags790 & 0x10)) {
                obj->angle194 = 0.0f;
                fn_800FE8C0(obj, 6, 0);
                fn_800E348C(obj, 8, 0, 1, 5);
                e->timerA4 = 0.0f;
                fn_80129D10(0, 0x5A);
                fn_80129E1C(obj, 0x19, 0);
                e->step++;
            }
            break;
        case 7:
            e->timerA4 += 1.0f;
            if (e->timerA4 > 60.0f) {
                e->state++;
            }
            break;
        }
        break;
    case 2:
        for (i = 0; i < 3; i++) {
            obj = e->parts[i];
            if (obj != NULL) {
                fn_800FE8C0(obj, 1, 1);
            }
        }
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}
