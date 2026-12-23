#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define VECAT(p, o) (*(GameVec3 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer;
    u8 pad9E[0xA4 - 0x9E];
    f32 heightA4;
    u8 padA8[0xD8 - 0xA8];
    GameEntity *obj;
} Ctl4BC4;

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
s32 fn_8012A4FC(s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s32, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
s32 fn_800D7A54(void *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8012A1C0(s32 index);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
s32 fn_8012A200(int a);
void fn_8012A368(s32);
void fn_8012A5D0(s32 index, f32);
s32 fn_8011825C(s32);
void fn_800D8464(void *, s32 *);
void fn_8012A0E4(s32, s32);
f32 fn_8019D704(void);
s32 fn_80005378(s32, s32, f32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8012A548(s32, s32);
s32 fn_8012A584(s32, s32);
void fn_8019C7CC(void *);
void fn_8018AB50(void *o, f32 x, f32 y, int a, f32 z);
void fn_8018A744(void *e, int a);
void fn_8019CF9C(void *);
void fn_8018A220(s32, s32, s32, f32, f32, f32);

void fn_80164BC4(Ctl4BC4 *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj = e->obj;
    GameRecord2C *record = lbl_803381B0->records18;
    u8 state;

    fn_8018ADAC(e, 0);
    state = e->state;
    switch ((u8)state) {
    case 0:
        if (U32AT(lbl_803381B0, 0x12C) & 0x20000000) {
            fn_8012A4FC(0, 0);
            fn_8019CF9C(e);
            return;
        }
        U32AT(lbl_803381B0, 0x12C) |= 0x20000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x26, 4, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2097.0f, 450.0f, 735.0f, 0.57f, 6.18f, 680.0f);
        F32AT(player, 0x2D4) = -250.0f;
        F32AT(player, 0x1B8) = -250.0f;
        F32AT(player, 0x188) = -250.0f;
        record->value18 = -1.5f;
        obj = (GameEntity *)fn_800F47C8(-1, 0x47, 0x26, 0, 0xFF, 0.0f, 2099.0f, 5.0f, 699.0f, 0x1000202, 0);
        e->obj = obj;
        if (obj != NULL) {
            VECAT(obj, 0x7AC) = VECAT(obj, 0x60);
        }
        e->state++;
    case 1:
        if (fn_800D7A54(e) != 0) {
            fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
            fn_8012A1C0(0);
            fn_8012A478();
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if (fn_8012A4B0() == 0) {
            return;
        }
        if (fn_8012A200(0) != 0) {
            fn_8012A368(0x18);
            fn_8012A5D0(0x18, 4.89f);
            fn_800D8464(player, (s32 *)fn_8011825C(8));
            fn_8012A0E4(0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (e->timer++ > 30) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 4:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(2097.0f, 90.0f, 735.0f, -0.52f, 6.3f, 380.0f);
        {
            u8 *game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1C00) = F32AT(game, 0x1BFC) = 1.0f;
        }
        F32AT(obj, 0x68) = fn_8019D704() * 8.0f + F32AT(obj, 0x7B4);
        F32AT(obj, 0x60) = fn_8019D704() * 8.0f + F32AT(obj, 0x7AC);
        if (e->timer++ > 90) {
            Game *game = lbl_803381B0;
            F32AT(obj, 0x7AC) = (game->position19E8.x + 15.0f - F32AT(obj, 0x60)) / 30.0f;
            F32AT(obj, 0x7B0) = (game->position19E8.y + 80.0f - F32AT(obj, 0x64)) / 30.0f;
            F32AT(obj, 0x7B4) = (game->position19E8.z - 50.0f - F32AT(obj, 0x68)) / 30.0f;
            fn_80005378(2, 5, 20.0f);
            fn_800F93A4(player, 0x30, 0, 1, 0);
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        F32AT(player, 0x188) += 30.0f;
        if (F32AT(player, 0x188) > 50.0f) {
            F32AT(player, 0x7EC) = 40.0f;
            e->state++;
        }
        break;
    case 0x15:
        if (F32AT(player, 0x7EC) < 0.0f) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8(2097.0f, 1382.0f, 735.0f, 0.53f, 5.31f, 180.0f);
            fn_800F93A4(player, 0x102, 0, 0, 8);
            e->heightA4 = F32AT(player, 0x64);
            e->timer = 0;
            e->state++;
        }
        F32AT(player, 0x7EC) += 1.2f;
        break;
    case 0x16:
        {
            u8 *game = (u8 *)lbl_803381B0;
            U32AT(game, 0xA98) |= 0x100;
        }
        F32AT(player, 0x7EC) = 1.8f;
        if (e->timer++ > 9) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x17:
        F32AT(player, 0x7EC) = 1.8f;
        if (!(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 0x104, 0, 0, 8);
            U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x18:
        F32AT(player, 0x7EC) = 1.8f;
        if (!(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 9, 0, 0, 8);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x19:
        if (e->timer++ > 8) {
            fn_800F93A4(player, 0, 0, 0, 8);
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A548(0, 0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A584(0, 0) == 0) {
            return;
        }
        if (fn_8018AF60(e, 4) != 0) {
            return;
        }
        obj = e->obj;
        fn_8019C7CC(obj);
        fn_8012A4FC(0, 0);
        fn_8018AB50(player, 1290.0f, 3166.0f, 1, 0.0f);
        fn_8018A744(e, 4);
        e->state++;
        break;
    case 0x66:
        if (fn_8012A4B0() == 0) {
            return;
        }
        fn_8019CF9C(e);
        return;
    }
    if (e->state >= 0x14 && e->state < 0x64) {
        u8 *game;

        obj->transform.rotation.z -= 0.436332315f;
        obj->transform.position.x += obj->value7AC;
        obj->transform.position.y += obj->angle7B0;
        obj->transform.position.z += obj->value7B4;
        game = (u8 *)lbl_803381B0;
        F32AT(game, 0x1C00) = F32AT(game, 0x1BFC) = 0.1f;
        F32AT(game, 0x1AF4) = F32AT(player, 0x19C);
        F32AT(game, 0x1AF8) = F32AT(player, 0x1A0) + 80.0f;
        F32AT(game, 0x1AFC) = F32AT(player, 0x1A4);
    }
}

void fn_801652F0(void) {
    fn_8018A220(4, 1, 0, 0.0f, 0.0f, 0.0f);
}
