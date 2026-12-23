#include "game.h"

typedef struct {
    u8 pad0[0x7C];
    f32 value7C;
    u8 pad80[0x92 - 0x80];
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 index9C;
    u8 pad9E[0xA0 - 0x9E];
    s16 countA0;
    s16 kindA2;
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x2AC - 0x190];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[0xA14 - 0x2C0];
    u32 flagsA14;
} Entity9661C;

typedef struct {
    s32 value0;
    s32 value4;
    GameVec3 vector8;
    GameVec3 vector14;
    f32 value20;
    s16 value24;
    s16 value26;
} Entry8021C588;

extern Entry8021C588 lbl_8021C588[];

void fn_8005D5F4(Entity9661C *entity);
s32 fn_8009681C(Entity9661C *e, s32 phase, u16 kind);
void fn_800975D8(Entity9661C *e, GameVec3 *pos, f32 rot, f32 speed, f32 speed2);
void fn_800A0DB0(GameVec3 *vec, s32 n, s32 flag, f32 value);
void fn_800F947C(s32 a, GameVec3 *position, u8 group);
void fn_80097028(Entity9661C *e);
void fn_800FE8C0(Entity9661C *e, int a, int b);
int fn_80129E1C(Entity9661C *entity, int sound, int b);
void fn_8018D608(Entity9661C *entity, GameVec3 *position);
void fn_8018D690(Entity9661C *entity, s32 value0, s32 value4, GameVec3 *position, GameVec3 *vector8,
                 GameVec3 *vector14, f32 value20, s16 value24, s16 value26);

/* State 0 calls fn_80129E1C for the kind, state 1 counts valueA4 past 60 and then runs phase 0 of
   fn_8009681C, state 2 runs its phase 1 until it returns 1. */
void fn_8009661C(Entity9661C *e) {
    switch (e->state92) {
    case 0:
        switch (e->kindA2) {
        case 0:
        case 9:
            fn_80129E1C(e, 3, 0);
            /* falls through */
        case 10:
        case 11:
        case 12:
            fn_80129E1C(e, 7, 0);
            break;
        default:
            fn_80129E1C(e, 4, 0);
            break;
        }
        e->valueA4 = 0.0f;
        e->state92++;
        break;
    case 1:
        if (e->kindA2 == 0 || e->kindA2 == 9) {
            e->flagsA14 |= 0x08000000;
        }
        if ((s32)e->valueA4 % 10 <= 4) {
            e->value2BF = 1;
            e->value2AC = 1;
            e->value2B4 = 2;
        } else {
            e->value2BF = 0;
        }
        if (e->valueA4++ > 60.0f) {
            e->flagsA14 &= ~0x08000000;
            e->value2BF = 0;
            fn_8009681C(e, 0, e->kindA2);
            e->index9C = 0;
            e->valueA4 = 0.0f;
            e->state92++;
        }
        break;
    case 2:
        if (fn_8009681C(e, 1, e->kindA2)) {
            if (!(e->flagsA14 & 0x10000000)) {
                fn_80097028(e);
                fn_800FE8C0(e, 1, 4);
            } else {
                fn_800FE8C0(e, 1, 0);
            }
        }
        break;
    }
}

/* Phase 0 makes one set of calls for the kind. Phase 1 adds 1 to valueA4 per call and returns 1 when the
   kind is finished. */
s32 fn_8009681C(Entity9661C *e, s32 phase, u16 kind) {
    GameVec3 pos;

    pos.x = e->position184.x;
    pos.y = e->value7C * 200.0f + e->position184.y;
    pos.z = e->position184.z;
    switch (phase) {
    case 0:
        switch (kind) {
        case 7:
            switch (e->countA0) {
            case -1:
                fn_8018D608(e, &pos);
                e->flagsA14 |= 0x02000000;
                break;
            case -2:
                if (e->flagsA14 & 0x20000000) {
                    fn_800F947C(0, &pos, 2);
                } else {
                    fn_800F947C(0, &pos, 0);
                }
                break;
            case -3:
                fn_800F947C(0, &pos, 0x51);
                break;
            default: {
                Entry8021C588 *entry = &lbl_8021C588[e->countA0];

                fn_8018D690(e, entry->value0, entry->value4, &pos, &entry->vector8, &entry->vector14,
                            entry->value20, entry->value24, entry->value26);
                break;
            }
            }
            break;
        case 8:
            fn_800F947C(0, &pos, 0);
            break;
        case 11:
            break;
        case 12:
            fn_8005D5F4(e);
            break;
        }
        break;
    case 1:
        switch (kind) {
        case 6:
            if (e->valueA4 <= 30.0f && (u32)e->valueA4 % 10 == 0) {
                fn_80129E1C(e, 6, 0);
                fn_800A0DB0(&pos, (e->flagsA14 & 0x20000000) ? 500 : 1250, 1, 3.1415927f);
            }
            if (e->valueA4 > 60.0f) {
                return 1;
            }
            break;
        case 10:
            if ((u32)e->valueA4 % 10 == 0) {
                if (e->index9C == 0) {
                    fn_800975D8(e, &pos, 0.0f, 26.0f, 5.0f);
                }
                if (e->index9C == 1) {
                    fn_800975D8(e, &pos, 3.1415927f, 28.0f, 1.0f);
                }
                if (e->index9C == 2) {
                    fn_800975D8(e, &pos, 0.0f, 24.0f, 2.0f);
                }
                if (e->index9C == 3) {
                    fn_800975D8(e, &pos, 3.1415927f, 26.0f, 5.0f);
                }
                if (e->index9C == 4) {
                    fn_800975D8(e, &pos, 0.0f, 24.0f, 2.0f);
                }
                if (e->index9C == 5) {
                    fn_800975D8(e, &pos, 3.1415927f, 28.0f, 4.0f);
                }
                if (e->index9C == 6) {
                    return 1;
                }
                e->index9C++;
            }
            break;
        default:
            if (e->valueA4 > 60.0f) {
                return 1;
            }
            break;
        }
        e->valueA4 += 1.0f;
        break;
    case 2:
        break;
    }
    return 0;
}
