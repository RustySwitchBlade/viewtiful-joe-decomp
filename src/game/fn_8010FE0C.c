#include "game.h"

typedef struct EffectDef {
    u16 id;
    u16 param;
    u8 pad4[0xC];
} EffectDef;

typedef struct Owner {
    u8 pad0[0x84];
    s32 value84;
    u8 pad88[0x1044 - 0x88];
    GameEntity *effect1044;
    u8 pad1048[0x1070 - 0x1048];
    GameEntity *effect1070;
    u8 pad1074[0x10D4 - 0x1074];
    u16 flags10D4;
    u8 pad10D6[0x10E4 - 0x10D6];
    u8 value10E4;
    u8 pad10E5[0x110C - 0x10E5];
    s32 value110C;
} Owner;

typedef struct GameView {
    u8 pad0[0xAA4];
    u32 flagsAA4;
    u8 padAA8[0x52452 - 0xAA8];
    u8 value52452;
} GameView;

s32 fn_800C3358(GameEntity *, s32);
GameEntity *fn_800C503C(s32, s32, s32, s32);
void fn_8010FC98(Owner *, s32, GameEntity *);
void fn_80129D10(s32, s32);
void fn_8019CAC0(GameEntity *);
extern EffectDef lbl_80227440[];

void fn_8010FE0C(Owner *o, s32 base) {
    GameEntity *fx;
    s32 index;
    EffectDef *def;

    if ((((GameView *)lbl_803381B0)->flagsAA4 & 0x40000000) ||
        (o->value10E4 != 0 && (o->flags10D4 & 3) == 3)) {
        fx = o->effect1070;
        index = base + 9;
        if (fx != NULL && *(s32 *)((u8 *)fx + 0xD0) < 0 && fn_800C3358(fx, 0x163) != 0) {
            fn_8019CAC0(fx);
        }
        def = &lbl_80227440[index];
        fx = fn_800C503C(def->id, 0x2D, o->value84, def->param);
        fn_8010FC98(o, index, fx);
        o->effect1070 = fx;
    }
    if (o->value110C != 0) {
        fn_80129D10(0, 0x43);
        index = base;
        fx = o->effect1044;
        if (fx != NULL && *(s32 *)((u8 *)fx + 0xD0) < 0) {
            fn_8019CAC0(fx);
        }
        if (((GameView *)lbl_803381B0)->value52452 > 1) {
            index = base + 0x12;
        }
        def = &lbl_80227440[index];
        fx = fn_800C503C(def->id, 1, o->value84, def->param);
        fn_8010FC98(o, index, fx);
        o->effect1044 = fx;
    }
}
