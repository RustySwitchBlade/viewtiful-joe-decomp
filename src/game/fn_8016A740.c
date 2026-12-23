#include "game.h"

#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 phase;
    u8 step93;
    u8 pad94[0x9C - 0x94];
    s16 timer;
    u8 pad9E[0xA4 - 0x9E];
    f32 valueA4;
    u8 padA8[0xD0 - 0xA8];
    s32 handleD0;
    s32 valueD4;
    GameEntity *objD8;
    GameEntity *objDC;
    u8 padE0[0x198 - 0xE0];
    s32 fade;
    u8 pad19C[0x1A0 - 0x19C];
    s16 value1A0;
    s16 value1A2;
} CtlA740;

/* Entries of the arrays at Game+4 (0x1270 bytes, count at +0x38), Game+8 (0xA88 bytes,
 * count at +0x3C) and Game+0xC (0x7C8 bytes, count at +0x40). */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0x1270 - 0x95];
} Actor1270;

typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x8C - 0x78];
    u32 flags8C;
    u8 kind90;
    u8 pad91[0x94 - 0x91];
    u8 state94;
    u8 pad95[0xA88 - 0x95];
} ActorA88;

typedef struct {
    u8 pad0[0x84];
    s32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0x7B8 - 0x90];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Actor7C8;

typedef struct {
    u8 pad0[0x40];
    f32 value40;
    u8 pad44[0x78 - 0x44];
    f32 value78;
    u8 pad7C[0x98 - 0x7C];
    f32 value98;
    u8 pad9C[0xD0 - 0x9C];
    u32 flagsD0;
    s16 valueD4;
} EffectA740;

typedef struct {
    f32 gain;
    u8 pad4[0x44 - 4];
} Channel44;

s32 fn_80005378(s32, s32, f32);
EffectA740 *fn_800C503C(s32, s32, s32, s32);
s32 fn_8012A0C4(s32, s32);
s32 fn_80129D10(s32, s32);
extern GameEntity lbl_802C6280;

void fn_8018A344(s32, s32);
/* Returns a value: with a void prototype the arguments of the call before it (fn_8018A344 in
 * fn_8016AB00) are loaded in the other order. */
s32 fn_80120964(void);
void fn_8009FEC0(s32, s32, s32);
void fn_800D75D4(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_8012A368(s32);
void fn_8018B2E8(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void *fn_8009F844(s32);
void fn_80005490(s32);
extern void (*lbl_8024555C[])(CtlA740 *);

GameEntity *fn_800F4A14(s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_800050EC(s32, s32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_8018A744(void *e, int a);
void fn_800E2A5C(s32);
void fn_8012A0E4(s32, s32);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8018D1FC(void *, s32, void *, void *, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
int fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_8019CF9C(void *);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_80006D98(f32, f32, f32);
void fn_8018B180(s32, s32);
extern void (*lbl_8024557C[])(CtlA740 *);
extern void (*lbl_80245588[])(CtlA740 *);
extern void (*lbl_80245E74[])(CtlA740 *);
extern u8 lbl_80245DA0[];
extern u8 lbl_80245E68[];
extern u8 lbl_80245D20[];
extern u8 lbl_80245DA8[];
extern u8 lbl_80245D40[];
extern u8 lbl_80245DD8[];
#define S8AT(p, o) (*(s8 *)((u8 *)(p) + (o)))
/* Flag words inside Game.resetArea. */
typedef struct {
    u8 pad0[0x12C];
    u32 flags12C;
    u8 pad130[0x144 - 0x130];
    u32 flags144;
} GameFlags;
#define GAME_FLAGS ((GameFlags *)lbl_803381B0)

static inline void setGain(s32 handle, f32 gain) {
    Channel44 *channels = (Channel44 *)((u8 *)lbl_803381B0 + 0x1CF0);

    channels[handle].gain = gain * 2.0f;
}

void fn_8016A740(CtlA740 *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    Actor7C8 *prop;
    EffectA740 *fx;
    s16 i;

    switch (e->state) {
    case 0:
        e->handleD0 = fn_80005378(2, -1, 2.0f);
        for (prop = *(Actor7C8 **)((u8 *)lbl_803381B0 + 0xC);
             prop < *(Actor7C8 **)((u8 *)lbl_803381B0 + 0xC) + U32AT(lbl_803381B0, 0x40); prop++) {
            if ((prop->flags8C & 3) == 3 && prop->kind7B8 == 2) {
                fx = fn_800C503C(0x11C, 4, prop->value84, 0);
                if (fx != NULL) {
                    fx->flagsD0 |= 0x80;
                    fx->value78 += 1.57079637f;
                    fx->value98 = 3.3f;
                    fx->value40 += 10.0f;
                    fx->valueD4 = -1;
                }
            }
        }
        lbl_803381B0->value1E34 = 35;
        e->state++;
        break;
    case 1:
        e->timer++;
        if (e->timer > 120) {
            e->timer = 0;
        }
        setGain(e->handleD0, 1.0f);
        if (e->timer == 30 || e->timer == 60) {
            fn_80005378(2, 10, 10.0f);
        }
        for (i = 0; (u32)i < U32AT(lbl_803381B0, 0x3C); i++) {
            ActorA88 *actor = &(*(ActorA88 **)((u8 *)lbl_803381B0 + 8))[i];

            if ((actor->flags8C & 3) == 3 && actor->state94 == 0x5F) {
                actor->position.z -= (f32)(lbl_803381B0->value1E34 * 3) * step;
                if (player->vector19C.z - 2500.0f > actor->position.z) {
                    actor->position.z += 5000.0f;
                }
            }
        }
        for (i = 0; (u32)i < U32AT(lbl_803381B0, 0x38); i++) {
            Actor1270 *actor = &(*(Actor1270 **)((u8 *)lbl_803381B0 + 4))[i];

            if ((actor->flags8C & 3) == 3 && actor->state94 == 0x4B) {
                actor->position.z -= (f32)(lbl_803381B0->value1E34 * 3) * step;
                if (player->vector19C.z - 2500.0f > actor->position.z) {
                    actor->position.z += 5000.0f;
                }
            }
        }
        if (!(lbl_803381B0->flagsA70 & 0x8004000)) {
            if (fn_8012A0C4(1, 2) == 0) {
                fn_80129D10(1, 2);
            }
        }
        break;
    }
}

void fn_8016AAC0(CtlA740 *e) {
}

void fn_8016AAC4(CtlA740 *e) {
}

void fn_8016AAC8(CtlA740 *e) {
    lbl_8024555C[e->sub](e);
}

void fn_8016AB00(CtlA740 *e) {
    GameEntity *player = &lbl_802C6280;

    switch (e->phase) {
    case 0:
        fn_8018A344(1, 3);
        fn_80120964();
        fn_8009FEC0(0x81, 3, 4);
        fn_8009FEC0(0xF, 3, 4);
        fn_8009FEC0(0x37, 3, 6);
        fn_8009FEC0(0x4B, 3, 6);
        fn_8009FEC0(0x63, 4, 6);
        fn_8009FEC0(0x5F, 4, 6);
        fn_800D75D4(13);
        fn_8012A478();
        fn_800F93A4(player, 0x74, 0, 0, 6);
        e->phase++;
        break;
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(0x11);
            fn_8018B2E8(0x42F, 0x180);
            e->timer = 0;
            e->phase++;
        }
        break;
    case 2:
        e->timer++;
        if (player->flags174 & 0x10000) {
            fn_800F93A4(player, 0, 0, 1, 6);
        }
        if (e->timer == 400) {
            fn_8018B2E8(0x430, 0x85);
        }
        if ((f32)e->timer >= 413.0f) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 360, 0);
            e->phase++;
        }
        break;
    case 3:
        if (fn_800E2A20(e->fade) != 0) {
            U8AT(lbl_803381B0, 0xC97) = 1;
            U8AT(lbl_803381B0, 0x158) = 4;
            U8AT(lbl_803381B0, 0x159) = 2;
        }
        break;
    }
}

void fn_8016AD10(GameEntity *e) {
    GameEntity *obj = fn_8009F844(0x37);
    f32 step = lbl_803381B0->value52484;

    if ((lbl_803381B0->flagsA90 & 0x80000000) && obj->transform.position.y <= 225.0f) {
        if (e->state91 == 0) {
            fn_80129D10(1, 9);
            e->state91 = 1;
        }
        e->transform.rotation.x -= step * 0.04f;
        if (e->transform.rotation.x <= -2.13f) {
            e->transform.rotation.x = -2.13f;
            if (fn_8012A0C4(1, 10) == 0) {
                fn_80129D10(1, 10);
            }
            if (e->index9C <= 0 && e->state95 == 0) {
                e->index9C = fn_80005378(2, -1, 30.0f);
            }
        }
    } else {
        e->state91 = 0;
        if (e->index9C != 0) {
            fn_80005490(e->index9C);
            e->index9C = 0;
        }
        e->transform.rotation.x += step * 0.04f;
        if (e->transform.rotation.x > 0.0f) {
            e->transform.rotation.x = 0.0f;
        }
    }
}

void fn_8016AE64(CtlA740 *e) {
    GameEntity *left = e->objD8;
    GameEntity *right = e->objDC;
    GameEntity *obj = fn_8009F844(0x37);
    f32 step = lbl_803381B0->value52484;

    switch (e->phase) {
    case 0:
        e->objD8 = fn_800F4A14(0x63, 0);
        e->objDC = fn_800F4A14(0x63, 1);
        e->valueA4 = lbl_803381B0->value1E34;
        e->phase++;
        break;
    case 1:
        if (lbl_803381B0->flagsA90 & 0x80000000) {
            if (obj->transform.position.y > 225.0f) {
                obj->transform.position.y -= step;
            }
        } else {
            if (obj->transform.position.y < 250.0f) {
                obj->transform.position.y += step;
            }
        }
        fn_8016AD10(left);
        fn_8016AD10(right);
        if (left->index9C > 0) {
            e->valueA4 -= step * 0.0625f;
            ((Channel44 *)((u8 *)lbl_803381B0 + 0x1CF0))[left->index9C].gain = e->valueA4 - 5.0f;
        } else {
            e->valueA4 += step * 0.625f;
        }
        lbl_803381B0->value1E34 = e->valueA4;
        if (lbl_803381B0->value1E34 > 35.0f) {
            lbl_803381B0->value1E34 = 35;
            e->valueA4 = 35.0f;
        }
        if (lbl_803381B0->value1E34 < 5.0f) {
            lbl_803381B0->value1E34 = 5;
            e->valueA4 = 5.0f;
            fn_800FE8C0(e, e->state, ++e->sub);
        }
        break;
    }
}

void fn_8016B090(CtlA740 *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj;
    ActorA88 *actor;
    GameWorldObject *fx;
    GameVec3 pos;

    switch (e->phase) {
    case 0:
        if (lbl_803381B0->flagsA90 & 0x80000000) {
            fn_8018A344(1, 3);
            fn_800F93A4(player, 0, 0, 1, 5);
            fn_8009FEC0(0x81, 3, 4);
            fn_8009FEC0(0xF, 3, 4);
            fn_8009FEC0(0x37, 3, 6);
            fn_8009FEC0(0x4B, 3, 6);
            fn_8009FEC0(0x63, 4, 6);
            fn_8009FEC0(0x5F, 4, 6);
            e->phase++;
        }
        break;
    case 1:
        obj = fn_8009F844(0x37);
        obj->transform.position.y -= 1.0f;
        if (obj->transform.position.y <= 225.0f) {
            fn_80129D10(1, 8);
            obj->transform.position.y = 225.0f;
            fn_80005378(2, 10, 40.0f);
            e->timer = 0;
            e->phase++;
        }
        break;
    case 2:
        e->timer++;
        if (e->timer > 30) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-305.0f, 260.0f, -11500.0f, 0.22f, 3.84f, 670.0f);
            e->valueA4 = 0.0f;
            fn_80129D10(1, 9);
            e->phase++;
        }
        break;
    case 3:
        e->valueA4 -= 0.04f;
        if (e->valueA4 <= -2.13f) {
            e->timer = 0;
            e->handleD0 = fn_80005378(2, -1, 40.0f);
            e->phase++;
        } else {
            for (actor = *(ActorA88 **)((u8 *)lbl_803381B0 + 8);
                 actor < *(ActorA88 **)((u8 *)lbl_803381B0 + 8) + U32AT(lbl_803381B0, 0x3C); actor++) {
                if ((actor->flags8C & 3) == 3 && actor->state94 == 0x63) {
                    actor->rotation.x = e->valueA4;
                }
            }
        }
        break;
    case 4:
        if ((e->timer & 7) == 0) {
            for (actor = *(ActorA88 **)((u8 *)lbl_803381B0 + 8);
                 actor < *(ActorA88 **)((u8 *)lbl_803381B0 + 8) + U32AT(lbl_803381B0, 0x3C); actor++) {
                if ((actor->flags8C & 3) == 3 && actor->state94 == 0x63) {
                    pos.x = -274.0f;
                    pos.y = 0.0f;
                    pos.z = -11413.0f;
                    fx = fn_800C513C(0x264, 0, &pos);
                    if (fx != NULL) {
                        fn_800C52FC(fx, 0x8000, 0xF8, 0x10, 0, 1.0f, 2.0f, 0.0f, 0.0f);
                        fx->flags10C = 0x2000007;
                        fx->valueB4 = 128.0f;
                    }
                    pos.x = 166.0f;
                    pos.y = 0.0f;
                    pos.z = -11413.0f;
                    fx = fn_800C513C(0x264, 0, &pos);
                    if (fx != NULL) {
                        fn_800C52FC(fx, 0x8000, 0xF8, 0x10, 0, 1.0f, 2.0f, 0.0f, 0.0f);
                        fx->flags10C = 0x2000007;
                        fx->valueB4 = 128.0f;
                    }
                }
            }
        }
        if (fn_8012A0C4(1, 10) == 0) {
            fn_80129D10(1, 10);
        }
        e->timer++;
        if ((f32)e->timer > 120.0f) {
            fn_80005490((s16)e->handleD0);
            fn_8018A744(e, 0);
            fn_800FE8C0(e, e->state, ++e->sub);
        }
        break;
    }
}

void fn_8018A220(s32, s32, s32, f32, f32, f32);
void fn_8018D1FC(void *, s32, void *, void *, s32);
extern u8 lbl_80245568[];
extern u8 lbl_80245570[];

void fn_8016B53C(CtlA740 *e) {
    fn_8018A220(4, 2, 0, 0.0f, 0.0f, 0.0f);
}

void fn_8016B578(CtlA740 *e) {
    fn_8018D1FC(e, 1, lbl_80245570, lbl_80245568, 1);
}

void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_800FE8D8(GameEntity *, s32, s32, s32, s32);
int fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_8019CF9C(void *);

typedef struct {
    u32 flags;
    GameVec3 position;
} OverlayDF20;

void fn_8016B5B0(CtlA740 *e) {
    GameRecord2C *record = lbl_803381B0->records18;
    OverlayDF20 *overlay = (OverlayDF20 *)((u8 *)lbl_803381B0 + 0xDF20);
    GameEntity *player = &lbl_802C6280;
    GameEntity *obj;
    GameVec3 point;

    switch (e->sub) {
    case 0:
        fn_8018A344(1, 0);
        record->value18 = -2.34f;
        lbl_803381B0->flagsA80 |= 0x800000;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-418.0f, 520.0f, -10392.0f, 0.46f, 3.84f, 270.0f);
        e->objD8 = fn_8009F3C4(-1, 0x6B707, 0x81, 0, 0xFF, 3.14159274f, -300.0f, 550.0f, 2980.0f, 0x100211, 0xFF, 0);
        e->objDC = fn_8009F3C4(-1, 0x6B707, 0x81, 0, 0xFF, 3.14159274f, -300.0f, 710.0f, 3160.0f, 0x100211, 0xFF, 0);
        fn_8009FEC0(0x81, 3, 6);
        fn_8009FEC0(0x4B, 3, 6);
        fn_8009FEC0(0x5F, 4, 6);
        if (player->referenceY != player->position184.y) {
            fn_800F93A4(player, 5, 0, 0, 10);
        } else {
            fn_800F93A4(player, 0, 0, 1, 15);
        }
        e->sub++;
        fn_8012A478();
        break;
    case 1:
        player->value7EC += 0.8f;
        if (player->referenceY == player->position184.y && fn_8012A4B0() != 0) {
            fn_8012A368(0x12);
            fn_800F93A4(player, 0, 0, 1, 5);
            e->sub++;
        }
        break;
    case 2:
        e->valueA4 += 1.0f;
        if (e->valueA4 > 30.0f) {
            lbl_803381B0->flagsA80 &= ~0x800000;
            e->sub++;
        }
        break;
    case 3:
        obj = e->objD8;
        if (obj->value7EC < 0.0f) {
            overlay->flags |= 1;
            point.x = 256.0f;
            point.y = 224.0f;
            point.z = 0.0f;
            overlay->position = point;
            lbl_803381B0->flagsA98 |= 0x100;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-294.0f, 760.0f, -9965.0f, 0.46f, 3.84f, 300.0f);
        }
        if (obj->position184.y == obj->referenceY) {
            obj = e->objD8;
            U8AT(obj, 0x105E) = 0;
            fn_800FE8D8(obj, 6, 0, 0, 0);
            fn_800E348C(obj, 0x44, 0, 1, 10);
            F32AT(obj, 0x194) = 3.14159274f;
            obj = e->objDC;
            U8AT(obj, 0x105E) = 0;
            fn_800FE8D8(obj, 6, 0, 0, 0);
            fn_800E348C(obj, 0x44, 0, 1, 10);
            F32AT(obj, 0x194) = 3.14159274f;
            e->valueA4 = 0.0f;
            e->sub++;
        }
        break;
    case 5:
        fn_800FE8C0(e->objD8, 1, 0);
        fn_800FE8C0(e->objDC, 1, 0);
        e->valueA4 = 0.0f;
        lbl_803381B0->flagsA98 &= ~0x100;
        e->sub++;
        break;
    case 4:
        e->valueA4 += 1.0f;
        if (e->valueA4 > 60.0f) {
            e->sub++;
        }
        break;
    case 6:
        U32AT(lbl_803381B0, 0xC5C) |= 0x4000000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_8016BA3C(CtlA740 *e) {
    if (U32AT(lbl_803381B0, 0x12C) & 0x8000) {
        e->state = 2;
    }
    lbl_8024557C[e->state](e);
}

void fn_8016BA8C(CtlA740 *e) {
    GameEntity *player = &lbl_802C6280;

    switch (e->sub) {
    case 0:
        fn_8012A478();
        e->sub++;
        /* fall through */
    case 1:
        if (fn_8012A4B0() != 0) {
            fn_8012A368(0x10);
            fn_8018A344(1, 1);
            fn_8009FEC0(0x64, 4, 6);
            fn_8009FEC0(0, 3, 4);
            fn_8009FEC0(0x81, 3, 4);
            fn_8009FEC0(0xF, 3, 4);
            fn_8009FEC0(0x37, 3, 6);
            fn_8009FEC0(0x4B, 3, 6);
            fn_8009FEC0(0x63, 4, 6);
            fn_8009FEC0(0x5F, 4, 6);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-155.0f, 620.0f, 1860.0f, -0.13f, 5.62f, 650.0f);
            player->angle2EC = 0.0f;
            F32AT(player, 0x194) = 0.0f;
            fn_800FE8C0(e, 1, 0);
        }
        break;
    }
}

void fn_8016BBE8(CtlA740 *e) {
    switch (e->sub) {
    case 0:
        if (e->fade != 0) {
            fn_800E2A5C(e->fade);
        }
        if (!(U32AT(lbl_803381B0, 0x12C) & 0x8000)) {
            fn_8018A744(e, 0);
        }
        lbl_803381B0->flagsC5C |= 0xC0000000;
        GAME_FLAGS->flags12C |= 0x8000;
        if (e->value1A2 == 0) {
            fn_8012A1C0(0);
        }
        e->sub++;
        break;
    case 1:
        if (e->value1A2 == 0) {
            if (fn_8012A200(0) != 0) {
                fn_8012A0E4(0, 5);
                fn_8019CF9C(e);
            }
        } else {
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_8016BCD0(CtlA740 *e) {
    if (fn_8018AC50(e, NULL, NULL) != 0) {
        fn_800FE8C0(e, 2, 0);
    } else {
        lbl_80245588[e->sub](e);
    }
}

void fn_8016BD40(CtlA740 *e) {
    GameEntity *player = &lbl_802C6280;

    switch (e->phase) {
    case 0:
        lbl_803381B0->flagsA8C |= 0x2000000;
        fn_800F93A4(player, 1, 0, 1, 6);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-16.0f, 910.0f, -23.0f, -0.06f, 3.7f, 320.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 3.0f;
        lbl_803381B0->flagsA78 |= 0x8000000;
        e->phase++;
        break;
    case 1:
        if (e->timer == 110) {
            fn_80004FF8(-16.0f, 910.0f, -23.0f, -0.06f, 3.7f, 320.0f);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.8f;
        }
        e->timer++;
        if (e->timer > 260) {
            e->value1A0 = 1;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(269.0f, 620.0f, -721.0f, 0.18f, 5.59f, 480.0f);
            e->phase++;
        }
        break;
    case 2:
        fn_8018B2E8(0x42D, 0x100);
        e->timer = 0;
        e->phase++;
        break;
    case 3:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(164.0f, 620.0f, -1745.0f, 0.01f, 5.31f, 370.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 6.0f;
        if (e->timer == 253) {
            fn_8018B2E8(0x42E, 0x210);
        }
        e->timer++;
        if (e->timer > 528) {
            fn_8012A0E4(0, 5);
            e->value1A2 = 1;
            e->sub++;
        }
        break;
    }
    if (e->value1A0 != 0) {
        switch (e->step93) {
        case 0:
            e->fade = fn_800E28FC(0x4000000, 0, 0x40000080, 20, 0);
            e->step93++;
            break;
        case 1:
            if (fn_800E2A20(e->fade) != 0) {
                fn_800E2A5C(e->fade);
                e->fade = fn_800E28FC(0x4000000, 0x40000080, 0, 40, 0);
                e->step93++;
            }
            break;
        case 2:
            if (fn_800E2A20(e->fade) != 0) {
                fn_800E2A5C(e->fade);
                e->fade = fn_800E28FC(0x4000000, 0, 0x40000080, 40, 0);
                e->step93 = 1;
            }
            break;
        }
    }
}

void fn_8016C08C(CtlA740 *e) {
    s16 i;

    fn_80006D98(4916.0f, 250.0f, -0.9f);
    if (U32AT(lbl_803381B0, 0xC58) & 0x10000000) {
        fn_8018B180(1, 1);
    }
    if (U32AT(lbl_803381B0, 0xC58) & 0x8000000) {
        fn_8018B180(2, 1);
    }
    if (U32AT(lbl_803381B0, 0xC58) & 0x4000000) {
        fn_8018B180(4, 1);
    }
    switch (e->state) {
    case 0:
        fn_8018D1FC(e, 1, lbl_80245E68, lbl_80245DA0, 0);
        e->state++;
        break;
    case 1:
        for (i = 0; i < 4; i++) {
            lbl_80245E74[i](e);
        }
        break;
    }
}

void fn_8016C19C(CtlA740 *e) {
    s32 clear;
    void *first;
    void *second;

    switch (e->sub) {
    case 0:
        if (U32AT(lbl_803381B0, 0xC58) & 0x20000000) {
            e->valueD4 = 0;
            e->sub++;
        }
        break;
    case 1:
        fn_8018D1FC(e, 4, lbl_80245DA8, lbl_80245D20, 0);
        if (e->value1A0 > 5) {
            e->sub++;
        }
        break;
    case 2:
        clear = 0;
        if (S8AT(lbl_803381B0, 0xF1) <= 1) {
            if (fn_8009F844(0) == NULL) {
                clear = 1;
            }
        } else {
            first = fn_8009F844(0);
            second = fn_8009F844(0x4C);
            if (first == NULL && second == NULL) {
                clear = 1;
            }
        }
        if (clear) {
            if (S8AT(lbl_803381B0, 0xF1) > 1) {
                fn_8009F3C4(-1, 0x6B707, 0xD, 3, 0xFF, 3.14159274f, -300.0f, 150.0f, 11230.0f, 0x102211, 0xFF, 0);
            } else {
                fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0, 3.14159274f, -300.0f, 150.0f, 10920.0f, 0x100211, 0xFF, 0);
                fn_8009F3C4(-1, 0x6B707, 0xC, 0, 0xFF, 3.14159274f, -300.0f, 150.0f, 11230.0f, 0x102211, 0xFF, 0);
            }
            e->valueD4 = 0;
            e->sub++;
        }
        break;
    }
}

void fn_8016C3A4(CtlA740 *e) {
    fn_8018D1FC(e, 12, lbl_80245DD8, lbl_80245D40, 0);
}

void fn_8016C3DC(CtlA740 *e) {
}

void fn_8016C3E0(CtlA740 *e) {
}
