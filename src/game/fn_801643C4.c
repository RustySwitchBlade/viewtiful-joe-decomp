#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 pad90[0x98 - 0x90];
    f32 value98;
    f32 value9C;
    u8 padA0[0xA8 - 0xA0];
    f32 valueA8;
    u8 padAC[0xB0 - 0xAC];
    f32 timerB0;
    u8 padB4[0x104 - 0xB4];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x1B4 - 0x19C];
    GameVec3 position1B4;
    u8 pad1C0[0x228 - 0x1C0];
    f32 value228;
    u8 pad22C[0x794 - 0x22C];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    GameVec3 position7AC;
    u8 pad7B8[0x7C4 - 0x7B8];
    GameVec3 target7C4;
    u8 pad7D0[0x7EC - 0x7D0];
    f32 value7EC;
    u8 pad7F0[0x908 - 0x7F0];
    void *effect908;
    u8 pad90C[0x9DC - 0x90C];
    f32 value9DC;
} Ent43C4;

typedef struct {
    u8 pad0[0x91];
    u8 state;
    u8 pad92[0x9C - 0x92];
    s16 count;
    u8 pad9E[0xA4 - 0x9E];
    f32 timer;
    f32 angle;
    f32 spark;
    u8 padB0[0xD8 - 0xB0];
    Ent43C4 *obj;
    u8 padDC[0x158 - 0xDC];
    Ent43C4 *effect;
    u8 pad15C[0x198 - 0x15C];
    s32 fade;
} Ctl43C4;


s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8009FEC0(s32, s32, s32);
f32 fn_800E9F74(f32 value, int mode);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void *fn_800C513C(s32, s32, GameVec3 *);
void fn_8019CAC0(void *);
void fn_800F93A4(Ent43C4 *, s32, s32, s32, s32);
void fn_8018B500(s32, s32, s32);
void fn_8009E47C(Ent43C4 *);
void fn_800FE8C0(Ent43C4 *, s32, s32);
void fn_801649FC(Ctl43C4 *);
f32 fn_8019D704(void);
f32 fn_8019D6A4(void);
void fn_8019BF80(s32);
u32 fn_8019D630(void);

/* The original divides 1.0 by 40.0 at run time, so the division was not a
 * literal expression; an inline helper reproduces that. */
static inline f32 recip(f32 frames) { return 1.0f / frames; }

void fn_801643C4(Ctl43C4 *e) {
    GameVec3 rot = {2.09f, 0.23f, 1.54f};
    GameVec3 offset;
    f32 step = lbl_803381B0->value52484;
    GameVec3 from = {90.0f, 230.0f, 4800.0f};
    GameVec3 to = {-1647.0f, 1007.0f, 4942.0f};
    Ent43C4 *player = (Ent43C4 *)&lbl_802C6280;
    Ent43C4 *obj = e->obj;
    Ent43C4 *fx;

    switch (e->state) {
    case 0:
        e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x14, 0);
        lbl_803381B0->flagsA80 |= 0x2000000;
        e->state++;
        break;
    case 1:
        if (fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(750.0f, 150.0f, 2910.0f, -0.83f, 5.09f, 480.0f);
            obj = fn_8009F3C4(-1, 0x6B747, 0x79, 0, 0xFF, 0.0f, 100.0f, 8.0f, 4900.0f, 0x202, 0xFF, 0);
            if (obj != NULL) {
                obj->rotation190 = rot;
                obj->flags8C |= 0x800000;
                e->obj = obj;
                obj->position7AC = obj->position184;
            }
            fn_800F47C8(-1, 0x47, 0x6B, 0, 0xFF, 0.0f, 0.0f, 0.0f, 3000.0f, 0x202, 0);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
            fn_8009FEC0(0x79, 3, 6);
            fn_8009FEC0(0x6B, 4, 6);
            e->timer = 10.0f;
            e->state++;
        }
        break;
    case 2:
        e->timer -= 1.0f;
        if (e->timer < 0.0f) {
            u8 *game;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(-807.0f, 950.0f, 2870.0f, -0.38f, 5.19f, 530.0f);
            game = (u8 *)lbl_803381B0;
            F32AT(game, 0x1C00) = F32AT(game, 0x1BFC) = 2.0f;
            U32AT(game, 0xA78) |= 0x8000000;
            e->state++;
        }
        break;
    case 3:
        e->angle += 1.0f;
        if (e->angle > 180.0f) {
            e->angle = 180.0f;
            e->state++;
        }
        fn_801649FC(e);
        break;
    case 4:
        obj->timerB0 = fn_800E9F74(obj->timerB0 - step, 2);
        if (obj->timerB0 <= 0.0f) {
            offset.x = -150.0f;
            offset.y = 0.0f;
            offset.z = 0.0f;
            fn_800067D0(obj->group794, obj->flags8C & 0x80000, &obj->position, &obj->rotation, &offset, &offset, NULL, 0);
            fx = fn_800C513C(e->count + 0x141, 0, &offset);
            if (fx != NULL) {
                e->count++;
                fx->value98 = 12.0f;
                fn_8019CAC0(e->effect);
                e->effect = fx;
                obj->timerB0 = 3.0f;
                if (e->count > 12) {
                    f32 rate = recip(40.0f);

                    fx->value228 = 3.0f;
                    player->valueA8 = rate;
                    player->timerB0 = 0.0f;
                    player->position184 = from;
                    player->position7AC = from;
                    player->target7C4 = to;
                    player->value9DC = 1000.0f;
                    lbl_803381B0->flagsA80 &= ~0x2000000;
                    fn_800F93A4(player, 6, 0, 0, 0);
                    player->rotation190.y = 0.0f;
                    player->value104 = 0.5f;
                    fn_8018B500(0x9D, 3, 1);
                    lbl_803381B0->flagsA70 |= 0x40;
                    player->value104 = 1.0f;
                    lbl_803381B0->value52478 = 0.2f;
                    e->state++;
                }
            }
        }
        fn_801649FC(e);
        obj->position184.y = obj->position7AC.y = obj->position184.y - 3.0f;
        break;
    case 5:
        fn_801649FC(e);
        obj->position184.y = obj->position7AC.y = obj->position184.y - 3.0f;
        player->position184.x += (player->target7C4.x - player->position7AC.x) / 40.0f * step;
        fn_8009E47C(player);
        if (player->timerB0 >= 1.0f) {
            player->value104 = 1.0f;
            fn_800FE8C0(player, 1, 0xF);
            player->flags7A8 &= ~1;
            e->state = 0xFF;
        }
        break;
    case 0xFF:
        player->position184 = player->position1B4;
        if (player->value7EC < 0.0f) {
            player->value7EC += step * 1.8f;
        }
        break;
    }
}

void fn_801649FC(Ctl43C4 *e) {
    Ent43C4 *obj = e->obj;
    GameVec3 offset;
    Ent43C4 *fx;

    e->spark = fn_800E9F74(e->spark - lbl_803381B0->value52484, 2);
    if (e->spark <= 0.0f) {
        offset.x = -150.0f;
        offset.y = fn_8019D704() * 100.0f * 4.0f;
        offset.z = fn_8019D6A4() * 100.0f;
        fn_800067D0(obj->group794, obj->flags8C & 0x80000, &obj->position, &obj->rotation, &offset, &offset, NULL, 0);
        fx = fn_800C513C(0x126, 1, &offset);
        if (fx != NULL) {
            obj->effect908 = fx;
            fx->value9C = 0.2f;
        }
        e->spark = 10.0f;
        fn_8019BF80(0xC);
    }
    if (fn_8019D630() & 1) {
        obj->position184.x = fn_8019D704() * (e->angle / 180.0f * 10.0f) + obj->position7AC.x;
    }
    if (fn_8019D630() & 1) {
        obj->position184.y = fn_8019D704() * (e->angle / 180.0f * 10.0f) + obj->position7AC.y;
    }
    if (fn_8019D630() & 1) {
        obj->position184.z = fn_8019D704() * (e->angle / 180.0f * 10.0f) + obj->position7AC.z;
    }
}
