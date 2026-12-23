#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U16AT(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub91, sub92, sub93;
    u8 pad94[0x9C - 0x94];
    s16 timer, index;
    u8 padA0[4];
    f32 speedA4;
    u8 padA8[4];
    f32 cameraAC, cameraB0;
    u8 padB4[0xD0 - 0xB4];
    s32 handleD0;
    u8 padD4[0xE0 - 0xD4];
    GameEntity *objE0;
    GameEntity *objE4;
    u8 padE8[0x158 - 0xE8];
    void *object158;
    u8 pad15C[0x198 - 0x15C];
    s32 fade;
} A58Controller;

s32 fn_80192AA0(s32);
void *fn_8009F844(s32);
s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
s32 fn_8009F7C4(s32);
void fn_8018A344(s32, s32);
void fn_800D75D4(s32);
void fn_800A011C(s32, s32);
void fn_800A0094(s32, s32);
s32 fn_80190B90(void *, s32, s32);
s32 fn_80190FA4(void *, s32, s32);
void fn_80191B7C(void *, f32, f32, f32, f32);
s32 fn_801911D0(void *, s32);
s32 fn_80191DDC(void *, f32, f32, f32, f32, f32, f32, f32);
void fn_8009FEC0(s16, s16, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8018A634(void *, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
int fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_8018A6A0(s32, s32, f32, f32, f32, f32, f32);
GameEntity *fn_8019D610(u32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_8012A5D0(s32 index, f32);
void fn_801920D0(s32, s32, s32);
s32 fn_8011825C(s32);
void fn_8000365C(s32);
void fn_800D8464(void *, s32 *);
s32 fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_8012A650(void);
s32 fn_8012A200(int a);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_80005378(s32, s32, f32);
void fn_8019D768(GameVec3, GameVec3 *);
GameEntity *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_80005490(s32);
s32 fn_801915AC(void *, s32);
void fn_8019CAC0(void *);
void fn_8012A1C0(s32 index);
s32 fn_80191928(void *, s32, s32);
void *fn_800F49B4(s32);
void fn_800FE8C0(GameEntity *, s32, s32);
void fn_800E0744(int index);
void fn_800EA618(void *, GameEntity *, int);

extern const u8 lbl_80246640[];
extern const u8 lbl_8024664C[];
extern const u8 lbl_80246658[];
extern const u8 lbl_80246670[];
extern const u8 lbl_8024667C[];
extern const u8 lbl_80246694[];
extern const u8 lbl_802466A0[];

#define FADE_CHANNELS(o) \
    if (U8AT(o, 0x274) > 0x10) { \
        U8AT(o, 0x274)--; \
    } \
    if (U8AT(o, 0x274) <= 0x10) { \
        U8AT(o, 0x274) = 0; \
        U32AT(o, 0x8C) &= ~4; \
    } \
    if (U8AT(o, 0x274) > 0x10) { \
        U8AT(o, 0x275)--; \
    } \
    if (U8AT(o, 0x275) <= 0x10) { \
        U8AT(o, 0x275) = 0; \
        U32AT(o, 0x8C) &= ~4; \
    } \
    if (U8AT(o, 0x274) > 0x10) { \
        U8AT(o, 0x276)--; \
    } \
    if (U8AT(o, 0x276) <= 0x10) { \
        U8AT(o, 0x276) = 0; \
        U32AT(o, 0x8C) &= ~4; \
    }

void fn_80174A58(A58Controller *e) {
    GameEntity *player = &lbl_802C6280;
    void *partner = PTRAT(player, 0xB28);
    GameEntity *boss;
    GameEntity *objE0;
    GameRecord2C *record;
    GameEntity *objE4;
    u8 *ov;
    GameVec3 vec;
    ModelNode *model;
    u8 state;

    boss = fn_8009F844(fn_80192AA0(0));
    objE0 = e->objE0;
    record = lbl_803381B0->records18;
    objE4 = e->objE4;
    ov = (u8 *)lbl_803381B0 + 0xDF20;
    fn_8018ADAC(e, 0);
    state = e->state;
    switch ((u8)state) {
    case 0:
        if (fn_8009F7C4(5) != 0) {
            fn_8018A344(3, 3);
            fn_800D75D4(0xB);
            {
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(game, 0xA98) &= ~0x40000000;
                U32AT(game, 0xA8C) |= 0x400;
            }
            fn_800A011C(0x91, 1);
            fn_800A011C(0x96, 1);
            e->timer = 0;
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 1:
        if (fn_80190B90(e, 5, 0) != 0) {
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 2:
        if (fn_80190FA4(e, 5, 3) != 0) {
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 3:
        fn_80191B7C(e, -778.0f, 550.0f, 0.0f, 1.57f);
        if (fn_801911D0(e, 0) != 0) {
            e->timer = 0;
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 4:
        if (fn_80191DDC(e, -770.0f, 614.0f, -14.0f, 0.14f, 231.0f, 0.10646508634090424f, 1.11f) != 0) {
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        if (e->timer++ > 0x8B) {
            objE0 = (GameEntity *)fn_800F47C8(0.0f, -1, 7, 8, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0);
            e->objE0 = objE0;
            objE4 = fn_8009F3C4(-1, 0x747, 0x20, 0, 0xFF, 0.0f, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
            e->objE4 = objE4;
            fn_8018A344(1, 3);
            fn_8009FEC0(5, 3, 6);
            fn_8009FEC0(0x84, 3, 6);
            fn_8009FEC0(0xDE, 3, 6);
            fn_8009FEC0(0xDF, 3, 6);
            fn_8009FEC0(0x20, 3, 6);
            fn_8009FEC0(8, 4, 6);
            fn_8009FEC0(0x6D, 4, 6);
            fn_8009FEC0(0x6E, 4, 6);
            fn_8009FEC0(0x6F, 4, 6);
            fn_8009FEC0(0x70, 4, 6);
            fn_8009FEC0(0x71, 4, 6);
            fn_8009FEC0(0x72, 4, 6);
            fn_8009FEC0(0x78, 4, 6);
            fn_8009FEC0(0x79, 4, 6);
            fn_800A0094(0x295, 6);
            if (PTRAT(player, 0xB28) != NULL) {
                F32AT(PTRAT(player, 0xB28), 0x104) = 0.1f;
            }
            U32AT(player, 0x178) |= 0x2000000;
            {
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(game, 0xA70) |= 0x2000;
                U32AT(game, 0xA80) &= ~0x02000000;
            }
            fn_800F93A4(player, 0, 0, 1, 0x3C);
            fn_8018A634(player, 1);
            U32AT(player, 0x8C) |= 0xB000;
            U32AT(player, 0x7A8) &= ~0x20;
            S16AT(player, 0x2C8) = -1;
            F32AT(player, 0x7EC) = 0.0f;
            {
                u8 *game = (u8 *)lbl_803381B0;
                S16AT(PTRAT(game, 0), 0x2C8) = -1;
                S32AT(player, 0x2C4) = 0;
                S32AT(PTRAT(game, 0), 0x2C4) = 0;
                {
                    u32 flags = U32AT(game, 0xA8C);
                    flags &= ~0x02000000u;
                    flags &= ~0x10000u;
                    U32AT(game, 0xA8C) = flags;
                }
            }
            fn_8018A6A0((s32)player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_800F93A4(player, 0xF8, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x3A));
            U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            fn_8018A6A0((s32)boss, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            fn_800E348C((s32)boss, 2, 0, 0x80, 0);
            U32AT(boss, 0x17C) = ((U32AT(boss, 0x17C) & ~0x4000000) | 0x9000000) & ~0x800000;
            fn_8018A6A0((s32)objE0, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
            U32AT(objE0, 0x8C) &= ~4;
            fn_8018A6A0((s32)objE4, 1, 0.0f, 0.0f, 0.0f, 4.71238899f, 1.0f);
            U32AT(objE4, 0x17C) = (U32AT(objE4, 0x17C) | 0xC0000000) & ~0x20000000;
            U32AT(objE4, 0x8C) &= ~4;
            fn_8012A5D0(0x16, 3.854f);
            fn_801920D0(1, (s32)lbl_80246640, 0);
            fn_800D8464(player, (s32 *)fn_8011825C(0xA));
            record->value18 = 3.14f;
            e->cameraB0 = 2.48f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x15:
        if (++e->timer > 0xEF && fn_8012A650() != 0) {
            fn_800E348C((s32)boss, 0xE, 0, 0, 0);
            fn_8000365C(fn_8011825C(0x3C));
            U32AT(boss, 0x7A8) |= 0x20;
            e->speedA4 = 4.0f;
            record->value18 = 5.2f;
            fn_8012A5D0(0x17, 3.695f);
            fn_801920D0(1, (s32)lbl_8024664C, 0);
            fn_800D8464(boss, (s32 *)fn_8011825C(0x14));
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x16:
        if (++e->timer > 0xEF && fn_8012A650() != 0) {
            fn_8000365C(fn_8011825C(0x3E));
            fn_800F93A4(player, 0xF9, 0, 0, 0);
            fn_800E348C((s32)boss, 0xF, 0, 0, 0);
            record->value18 = 3.8f;
            if (partner != NULL) {
                u8 *link = PTRAT(partner, 0x770);
                F32AT(link, 0x1C) = F32AT(player, 0x60) - F32AT(player, 0x25C);
                F32AT(link, 0x20) = F32AT(player, 0x64) - F32AT(player, 0x260);
                F32AT(link, 0x24) = F32AT(player, 0x68) - F32AT(player, 0x264);
            }
            U32AT(ov, 0) |= 1;
            F32AT(ov, 4) = 256.0f;
            F32AT(ov, 8) = 224.0f;
            U32AT(lbl_803381B0, 0xA98) |= 0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x17:
        if (++e->timer > 0x3B) {
            e->fade = fn_800E28FC(0x4000000, 0, -1, 0x78, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x18:
        if (fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x4000000, -1, 0, 0x3C, 0);
            {
                u8 *game = (u8 *)lbl_803381B0;
                {
                    u32 flags = U32AT(game, 0xA80);
                    flags |= 0x20F0000;
                    flags |= 0x8400;
                    U32AT(game, 0xA80) = flags;
                }
                U32AT(game, 0xA98) &= ~0x100;
            }
            if (PTRAT(player, 0xB28) != NULL) {
                F32AT(PTRAT(player, 0xB28), 0x104) = 1.0f;
            }
            e->timer = 0;
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
            e->sub93 = 0;
        }
        break;
    case 0x19:
        if (fn_801915AC(e, 2) != 0) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x1A:
        if (fn_800E2A20(e->fade) != 0 && fn_8012A650() != 0) {
            fn_8019CAC0(e->object158);
            fn_8012A1C0(0);
            e->timer = 0;
            e->state = 0x28;
        }
        break;
    case 0x28:
        if (e->timer++ > 0x3B && fn_8012A200(0) != 0) {
            void *other;
            U32AT(lbl_803381B0, 0xA80) &= ~0x20F8440;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 470.0f, 0.0f, -0.51f, 2.83f, 361.0f);
            F32AT(player, 0x60) = -46.0f;
            F32AT(player, 0x64) = 400.0f;
            F32AT(player, 0x68) = 0.0f;
            F32AT(player, 0x70) = 1.57079637f;
            fn_800F93A4(player, 0x38, 0, 0, 0);
            U16AT(player, 0xD8) |= 0x100;
            fn_800E2A5C(e->fade);
            fn_800E28FC(0x14000000, 0xFF, 0, 0x78, 0);
            other = fn_800F49B4(0x79);
            U32AT(other, 0x8C) &= ~4;
            other = fn_800F49B4(0x79);
            {
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(other, 0x8C) &= ~4;
                U32AT(game, 0xA98) &= ~0x100;
            }
            fn_80005378(2, 0x3C, 20.0f);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x29:
        if (e->timer++ > 0x77) {
            fn_800F93A4(player, 0x39, 0, 0, 0xA);
            U16AT(player, 0xD8) |= 0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2A:
        if (e->timer++ > 0x3B) {
            fn_800F93A4(player, 0x76, 0, 0, 0xA);
            U16AT(player, 0xD8) |= 0x100;
            fn_8012A5D0(0xF, 2.64f);
            fn_800D8464(boss, (s32 *)fn_8011825C(0x16));
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2B:
        if (fn_8012A650() != 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-33.82f, 600.0f, -64.0f, 1.34f, 4.79f, 281.0f);
            fn_800F93A4(player, 0x77, 0, 1, 0xA);
            U16AT(player, 0xD8) |= 0x100;
            fn_8012A5D0(0x13, 3.046f);
            fn_801920D0(1, (s32)lbl_80246694, 0);
            fn_800D8464(boss, (s32 *)fn_8011825C(0x18));
            U32AT(objE4, 0x8C) |= 0x14;
            fn_800F93A4(objE4, 0x70, 0, 0, 0);
            F32AT(objE4, 0x60) = 120.0f;
            F32AT(objE4, 0x64) = 1600.0f;
            F32AT(objE4, 0x68) = -390.0f;
            F32AT(objE4, 0x70) = 1.92f;
            S16AT(objE4, 0x2CA) = 0x1E;
            record->value4 = -45.0f;
            record->value8 = -120.0f;
            record->valueC = 118.0f;
            record->value18 = 5.23f;
            fn_800E348C((s32)boss, 0xD, 0, 1, 0);
            fn_800EA618((u8 *)boss + 0x250, objE4, 2);
            U32AT(boss, 0x8C) |= 0x10;
            F32AT(boss, 0x60) = -150.0f;
            F32AT(boss, 0x64) = 0.0f;
            F32AT(boss, 0x68) = 0.0f;
            F32AT(boss, 0x6C) = -1.57f;
            F32AT(boss, 0x70) = 0.0f;
            F32AT(boss, 0x74) = 3.14f;
            U32AT(lbl_803381B0, 0xA80) |= 0x8000;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2C:
        FADE_CHANNELS(objE4)
        FADE_CHANNELS(boss)
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0x14, 2.435f);
            fn_801920D0(1, (s32)lbl_802466A0, 0);
            fn_800D8464(player, (s32 *)fn_8011825C(0xE));
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2D:
        FADE_CHANNELS(objE4)
        FADE_CHANNELS(boss)
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0x10, 8.615f);
            fn_801920D0(2, (s32)lbl_80246658, 0);
            U32AT(boss, 0x8C) &= ~4;
            U32AT(objE4, 0x8C) &= ~4;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2E:
        if (fn_8012A650() != 0) {
            e->cameraB0 = 151.0f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-48.2f, 500.0f, -0.65f, -0.55f, 2.24f, e->cameraB0);
            fn_800E0744(0);
            record->value18 = 3.14f;
            U32AT(lbl_803381B0, 0xA80) &= ~0x8000;
            fn_8012A5D0(0x11, 2.587f);
            fn_801920D0(1, (s32)lbl_80246670, 0);
            fn_800D8464(player, (s32 *)fn_8011825C(0xC));
            fn_800F93A4(player, 0x95, 0, 0, 0);
            F32AT(player, 0x70) = 2.97f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2F:
        if (!(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 0x77, 0, 1, 0x1E);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x30:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(0x12, 12.636f);
            fn_801920D0(2, (s32)lbl_8024667C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x31:
        e->cameraB0 += 1.0f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-48.2f, 500.0f, -0.65f, -0.55f, 2.24f, e->cameraB0);
        if (e->cameraB0 >= 321.0f && fn_8012A650() != 0) {
            fn_800F93A4(player, 0x74, 0, 1, 0xA);
            e->handleD0 = fn_80005378(2, -1, 5.0f);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x32:
        if (e->timer++ > 0x3B) {
            e->cameraB0 = 3.04f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-48.2f, 500.0f, -0.65f, 0.29f, e->cameraB0, 231.0f);
            fn_800F93A4(player, 0x74, 0, 1, 0);
            U16AT(player, 0xD8) |= 0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x33:
        e->cameraB0 += 0.02f;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-48.2f, 500.0f, -0.65f, 0.29f, e->cameraB0, 231.0f);
        F32AT(lbl_803381B0, 0x1E18) += 15.0f;
        if (e->timer++ > 0xEF) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-11.88f, 530.0f, 41.31f, 1.2f, 5.17f, 210.0f);
            record->value18 = 0.0f;
            fn_800F93A4(player, 0x77, 0, 1, 0xA);
            F32AT(player, 0x70) = 1.38f;
            fn_80005490((s16)e->handleD0);
            e->handleD0 = fn_80005378(2, -1, 2.0f);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x34:
        F32AT(lbl_803381B0, 0x1E18) += 15.0f;
        if (e->timer++ > 0xEF) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-35.51f, 490.0f, 10.03f, -0.1f, 6.53f, 200.0f);
            U32AT(player, 0x7A8) |= 0x20;
            F32AT(player, 0x60) = -46.0f;
            F32AT(player, 0x64) = 400.0f;
            F32AT(player, 0x68) = 0.0f;
            F32AT(player, 0x70) = 1.57079637f;
            fn_800F93A4(player, 0x2C, 0, 0, 0xA);
            fn_8012A5D0(0x15, 1.387f);
            fn_800D8464(player, (s32 *)fn_8011825C(0x10));
            U32AT(player, 0x17C) = ((U32AT(player, 0x17C) & ~0x1800000) | 0x600000) & ~0x180000;
            U32AT(boss, 0x8C) &= ~4;
            fn_80005490((s16)e->handleD0);
            F32AT(lbl_803381B0, 0x1E18) = 3000.0f;
            e->timer = 0;
            e->state = 0x3C;
        }
        break;
    case 0x3C:
        if (fn_8012A650() != 0) {
            U32AT(ov, 0) |= 1;
            model = (ModelNode *)fn_8019D610(U32AT(player, 0x84), 4);
            fn_8019D768(model->position, (GameVec3 *)(ov + 4));
            U32AT(lbl_803381B0, 0xA98) |= 0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x3D:
        if (e->timer++ > 0x3B) {
            GameEntity *obj;
            e->cameraAC = 0.67f;
            e->cameraB0 = 10.33f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(108.05f, 570.0f, 43.37f, e->cameraAC, e->cameraB0, 310.0f);
            record->value18 = 3.14f;
            U32AT(lbl_803381B0, 0xA98) &= ~0x100;
            vec.x = 900.0f;
            vec.y = 1400.0f;
            vec.z = 0.0f;
            obj = fn_800C513C(0x22C, 0, &vec);
            if (obj != NULL) {
                fn_800C52FC((GameWorldObject *)obj, 0x8000, 0xF0, 0x10, 0, 0.96f, 10.0f, 0.0f, 0.0f);
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x3E:
        if (e->timer++ > 0x3B) {
            fn_800FE8C0(objE0, 0, 0);
            F32AT(objE0, 0x60) = 900.0f;
            F32AT(objE0, 0x64) = 1400.0f;
            F32AT(objE0, 0x68) = 0.0f;
            F32AT(objE0, 0x70) = -1.57079637f;
            U32AT(objE0, 0x8C) |= 0x16;
            U8AT(objE0, 0x277) = 0;
            U32AT(ov, 0) |= 1;
            fn_8019D768(*(GameVec3 *)((u8 *)objE0 + 0x60), (GameVec3 *)(ov + 4));
            U32AT(lbl_803381B0, 0xA98) |= 0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x3F:
        if (U8AT(objE0, 0x277) < 0xF0) {
            U8AT(objE0, 0x277) += 8;
            if (U8AT(objE0, 0x277) > 0xF0) {
                U8AT(objE0, 0x277) = 0xFF;
                U32AT(objE0, 0x8C) &= ~0x10;
            }
        }
        F32AT(objE0, 0x60) -= 20.0f;
        F32AT(objE0, 0x64) -= 18.0f;
        F32AT(objE0, 0x68) += 0.0f;
        if (e->timer++ > 0x27) {
            U32AT(lbl_803381B0, 0xA98) &= ~0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x40:
        e->cameraAC -= 0.01f;
        e->cameraB0 -= 0.02f;
        fn_800050EC(0, 0, 0);
        fn_80004FF8(108.05f, 570.0f, 43.37f, e->cameraAC, e->cameraB0, 310.0f);
        F32AT(objE0, 0x60) -= 20.0f;
        F32AT(objE0, 0x64) -= 18.0f;
        F32AT(objE0, 0x68) += 0.0f;
        if (e->timer++ > 0x59) {
            fn_800050EC(0, 0, 1);
            {
                u8 *node = PTRAT(player, 0x84);
                u8 *game = (u8 *)lbl_803381B0;
                fn_80005078(F32AT(node, 0xA0), F32AT(node, 0xA4), F32AT(node, 0xA8), F32AT(game, 0x19E8), F32AT(game, 0x19EC), F32AT(game, 0x19F0));
            }
            fn_800F93A4(player, 6, 0, 0, 0);
            e->speedA4 = 10.0f;
            U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x41:
        fn_800050EC(0, 0, 1);
        {
            u8 *node = PTRAT(player, 0x84);
            u8 *game = (u8 *)lbl_803381B0;
            fn_80005078(F32AT(node, 0xA0), F32AT(node, 0xA4), F32AT(node, 0xA8), F32AT(game, 0x19E8), F32AT(game, 0x19EC), F32AT(game, 0x19F0));
        }
        e->speedA4 -= 0.05f;
        F32AT(player, 0x64) += e->speedA4;
        if (e->timer == 0x14) {
            fn_800F93A4(player, 6, 0, 0, 0);
        }
        if (e->timer++ > 0x3B) {
            F32AT(objE0, 0x60) = -500.0f;
            F32AT(objE0, 0x64) = 1000.0f;
            F32AT(objE0, 0x68) = 0.0f;
            F32AT(objE0, 0x70) = 1.57079637f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x42:
        fn_800050EC(0, 0, 1);
        {
            u8 *node = PTRAT(player, 0x84);
            u8 *game = (u8 *)lbl_803381B0;
            fn_80005078(F32AT(node, 0xA0), F32AT(node, 0xA4), F32AT(node, 0xA8), F32AT(game, 0x19E8), F32AT(game, 0x19EC), F32AT(game, 0x19F0));
        }
        F32AT(objE0, 0x60) += 20.0f;
        e->speedA4 -= 0.05f;
        F32AT(player, 0x64) += e->speedA4;
        if (e->timer++ > 0x1D) {
            U32AT(lbl_803381B0, 0xA80) |= 0xC0000;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x43:
        F32AT(objE0, 0x60) += 5.0f;
        F32AT(objE0, 0x64) += 20.0f;
        if (e->timer++ > 0x27 && U8AT(objE0, 0x277) > 0x10) {
            U8AT(objE0, 0x277) -= 2;
            U8AT(objE0, 0x274) -= 2;
            U8AT(objE0, 0x275) -= 2;
            U8AT(objE0, 0x276) -= 2;
            U32AT(objE0, 0x8C) |= 0x10;
            if (U8AT(objE0, 0x277) < 0x10) {
                U8AT(objE0, 0x274) = 0;
                U8AT(objE0, 0x275) = 0;
                U8AT(objE0, 0x276) = 0;
                U8AT(objE0, 0x277) = 0;
            }
        }
        fn_800050EC(0, 0, 1);
        {
            u8 *node = PTRAT(objE0, 0x84);
            u8 *game = (u8 *)lbl_803381B0;
            fn_80005078(F32AT(node, 0xA0), F32AT(node, 0xA4), F32AT(node, 0xA8), F32AT(game, 0x19E8), F32AT(game, 0x19EC), F32AT(game, 0x19F0));
        }
        if (e->timer++ > 0x77) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x78, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x44:
        if (U8AT(objE0, 0x277) > 0x10) {
            U8AT(objE0, 0x277) -= 2;
            U32AT(objE0, 0x8C) |= 0x10;
            if (U8AT(objE0, 0x277) < 0x10) {
                U8AT(objE0, 0x277) = 0;
            }
        }
        if (fn_800E2A20(e->fade) != 0) {
            e->timer = 0;
            e->state = 0x50;
        }
        break;
    case 0x50:
        if (fn_8018AF60(e, 0) != 0) {
            return;
        }
        {
            u32 flags = U32AT(lbl_803381B0, 0xA80);
            flags |= 0x20F0000;
            flags |= 0x8400;
            U32AT(lbl_803381B0, 0xA80) = flags;
        }
        if (PTRAT(player, 0xB28) != NULL) {
            F32AT(PTRAT(player, 0xB28), 0x104) = 1.0f;
        }
        e->timer = 0;
        e->state = 0x64;
        e->sub91 = 0;
        e->sub92 = 0;
        break;
    case 0x64:
        if (fn_8018AF60(e, 4) != 0) {
            return;
        }
        e->state++;
    case 0x65:
        fn_80191928(e, 6, 0);
        break;
    }
    if (e->state > 0x3B) {
        F32AT(lbl_803381B0, 0x1E18) += 10.0f;
    }
}
