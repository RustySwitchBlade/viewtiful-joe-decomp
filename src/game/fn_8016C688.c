#include "game.h"

void fn_8018A220(s32, s32, s32, f32, f32, f32);

void fn_8016C688(void) {
    fn_8018A220(5, 0, 0, 0.0f, 0.0f, 0.0f);
}


void fn_8018D1FC(void *, s32, void *, void *, s32);
extern u8 lbl_80245E84[];
extern u8 lbl_80245E8C[];

void fn_8016C6C4(void *arg0) {
    fn_8018D1FC(arg0, 1, lbl_80245E8C, lbl_80245E84, 0);
}


extern u8 lbl_80245E98[];
extern u8 lbl_80245EA0[];

void fn_8016C6FC(void *arg0) {
    fn_8018D1FC(arg0, 1, lbl_80245EA0, lbl_80245E98, 1);
}

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer, index;
    u8 padA0[4];
    f32 phase;
    u8 padA8[0xB4 - 0xA8];
    GameVec3 vectorB4;
    u8 padC0[0xD8 - 0xC0];
    GameEntity *actor;
    void *effect;
    u8 padE0[0x198 - 0xE0];
    s32 fade;
} C734Controller;

typedef union { s32 w[9]; s16 angles[3][3][2]; } Table16;
typedef union { s32 w[6]; s16 angles[3][2][2]; } Table42;
typedef union { s32 w[18]; s16 angles[3][6][2]; } Table44;

/* Controller and adjacent callbacks share the recovered constant pool.
 * The countdown index is explicitly supplied by all ten original call sites,
 * although the current countdown implementation ignores it. Helper return
 * declarations preserve observed caller scheduling; their results are unused. */
s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
s32 fn_8019C7CC(void *o);
void fn_8018AB50(void *o, f32 x, f32 y, f32 z, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
void fn_8018B500(s32, s32, s32);
void fn_8012A1C0(s32 index);
s32 fn_8012A200(int a);
void fn_8012A0E4(s32 index, s32 id);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
f64 fn_801B5398(f32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_80192A6C(void);
s32 fn_8019D630(void);
int fn_800F47C8(f32 x, int a, int b, int c, int d, int e, f32 y, f32 z, f32 w, int f, u8 group);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_801894D8(int a);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8012A368(s32);
s32 fn_8011825C(s32);
void fn_800D8464(void *, s32 *);
void fn_8018A6A0(s32, s32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_80005C8C(void);
void fn_8018996C(void *object, u32 index);
GameEntity *fn_800C513C(s32, s32, void *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
s32 fn_801710E8(void *, s32, f32, f32);
GameEntity *fn_800B1444(void *, void *, f32);
s32 fn_800A42C4(GameEntity *, s32, s32, s32, s32);
void fn_8019D768(GameVec3, GameVec3 *);
void fn_8018B3E4(s32, s32, s32, s32);
GameEntity *fn_8019D610(u32, s32);
void fn_8012A5D0(s32 index, f32);
s32 fn_8012A650(void);
void fn_801920D0(s32, s32, s32);
void fn_800EA618(void *, GameEntity *, int);

extern void *lbl_80338248;
extern const u8 lbl_80245EAC[];
extern const u8 lbl_80245EC4[];
extern const u8 lbl_80245ED0[];
extern const u8 lbl_80245EDC[];
extern const u8 lbl_80245F00[];
extern const u8 lbl_80245F0C[];
extern const u8 lbl_80245F48[];
extern const u8 lbl_80245F54[];
extern const u8 lbl_80245F78[];
extern const u8 lbl_80245F84[];

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
void fn_8016C734(C734Controller *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;
    void *effect;
    GameRecord2C *record = lbl_803381B0->records18;
    f32 vec[3];
    GameVec3 tmp;
    u32 effTable[4] = {228, 228, 240, 239};
    u8 state;
    f32 actorY;

    effect = e->effect;
    if (actor != NULL) {
        e->phase += (4.0f);
        if (e->phase >= (360.0f)) {
            e->phase -= (360.0f);
        }
        actorY = actor->transform.position.y;
        actor->transform.position.y = (f32)(fn_801B5398(e->phase * (3.14159274f) / (180.0f)) * (0.30000001192092896) + actorY);
    }
    fn_8018ADAC(e, 0);
    state = e->state;
    switch ((u8)state) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6B707, 0xA9, 0, 0xFF, (3.14159274f), (0.0f), (300.0f), (4160.0f), 0x300201, 0xFF, 0);
        e->actor = actor;
        effect = (void *)fn_800F47C8((0.0f), -1, 7, effTable[fn_80192A6C()], 0, 0xFF, (0.0f), (0.0f), (0.0f), 0x202, 0);
        e->effect = effect;
        if (*(u32 *)((u8 *)lbl_803381B0 + 0x130) & 0x40000000) {
            fn_800E28FC(0x14000000, 0xFF, 0, 0x14, 0);
            fn_801894D8(1);
            e->state = 110;
            return;
        }
        *(u32 *)((u8 *)lbl_803381B0 + 0x130) |= 0x40000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(0xA9, 3, 6);
        fn_8009FEC0(0x6C, 4, 6);
        fn_8009FEC0(0xE4, 4, 6);
        fn_8009FEC0(0xEF, 4, 6);
        fn_8009FEC0(0xF0, 4, 6);
        *(u32 *)((u8 *)lbl_803381B0 + 0xA70) |= 0x2000;
        *(f32 *)((u8 *)player + 0x188) = (400.0f);
        *(f32 *)((u8 *)player + 0x18C) = (1965.0f);
        *(f32 *)((u8 *)player + 0x194) = (1.57079637f);
        *(u32 *)((u8 *)player + 0x7A8) &= ~1;
        *(f32 *)((u8 *)player + 0x184) = (0.0f);
        fn_800F93A4(player, 1, 0, 1, 0);
        *(u32 *)((u8 *)player + 0x8C) &= ~0x4;
        fn_8018A6A0((s32)actor, 1, (580.0f), (20700.0f), (0.0f), (3.14159274f), (1.0f));
        *(u32 *)((u8 *)actor + 0x8C) &= ~0x6;
        *(s16 *)((u8 *)actor + 0x9D2) = 1;
        *(u8 *)((u8 *)effect + 0x277) = 0;
        *(u32 *)((u8 *)effect + 0x8C) = (*(u32 *)((u8 *)effect + 0x8C) & ~0x4) | 0x10;
        fn_800050EC(0, 0, 0);
        fn_80004FF8((-714.419983f), (308.559998f), (-6.03999996f), (0.529999971f), (7.30000019f), (880.0f));
        record->value18 = (0.839999974f);
        fn_8012A368(0x19);
        fn_800D8464(actor, (s32 *)fn_8011825C(8));
        fn_800D8464(player, (s32 *)fn_8011825C(0xA));
        e->timer = 0;
        e->phase = (0.0f);
        e->state++;
        break;
    case 1:
        if (e->timer++ > 60) {
            fn_800F93A4(player, 2, 0, 1, 6);
            *(u32 *)((u8 *)player + 0x8C) |= 4;
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        *(f32 *)((u8 *)player + 0x184) += (5.0f);
        if (*(f32 *)((u8 *)player + 0x184) >= (140.0f)) {
            *(f32 *)((u8 *)player + 0x184) = (140.0f);
            fn_800F93A4(player, 0x74, 0, 1, 0x1E);
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (e->timer++ > 120) {
            fn_800050EC(0, 0, 0);
            fn_80005078((1714.31995f), (88.5599976f), (-1300.0f), (-558.97998f), (556.580017f), (0.0f));
            fn_800F93A4(player, 0, 0, 1, 0x1E);
            {
                u8 *overlay = (u8 *)lbl_80338248;
                u8 *game = (u8 *)lbl_803381B0;
                *(s16 *)(overlay + 0x10A) = 0xA0;
                *(u32 *)(game + 0xA98) |= 0x40000000;
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 4: {
        u8 *game;
        fn_800050EC(0, 0, 1);
        game = (u8 *)lbl_803381B0;
        *(f32 *)(game + 0x1AFC) += (10.0f);
        if (*(f32 *)(game + 0x1AFC) > (1300.0f)) {
            *(f32 *)(game + 0x1AFC) = (1300.0f);
            e->timer = 0;
            e->state++;
        }
        break;
    }
    case 5:
        if (e->timer++ > 60) {
            fn_800050EC(0, 0, 1);
            fn_80005078((1714.31995f), (88.5599976f), (0.0f), (-558.97998f), (556.580017f), (0.0f));
            e->timer = 0;
            e->state++;
        }
        break;
    case 6:
        if (e->timer++ > 30) {
            fn_800050EC(0, 0, 1);
            fn_80005C8C();
            fn_80004FF8((1714.31995f), (88.5599976f), (0.0f), *(f32 *)((u8 *)lbl_803381B0 + 0x1B4C), (-1.57079637f), (800.0f));
            e->timer = 0;
            e->state++;
        }
        break;
    case 7:
        if (e->timer > 30) {
            u8 *overlay = (u8 *)lbl_80338248;
            u8 *game = (u8 *)lbl_803381B0;
            *(u32 *)overlay |= 1;
            *(f32 *)(overlay + 4) = (f32)(f64)(u32)(*(u32 *)(game + 0xAC) >> 1);
            *(f32 *)(overlay + 8) = (f32)(f64)(u32)(*(u32 *)(game + 0xB0) >> 1);
            *(u32 *)(game + 0xA98) |= 0x100;
        }
        if (e->timer++ > 120) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8((-571.190002f), (460.700012f), (39.0800018f), (0.569999993f), (7.26000023f), (250.0f));
            {
                u32 flags = *(u32 *)((u8 *)lbl_803381B0 + 0xA98);
                flags &= ~0x100u;
                flags &= ~0x40000000u;
                *(u32 *)((u8 *)lbl_803381B0 + 0xA98) = flags;
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 8:
        fn_8018996C(player, 0);
        if (e->timer++ > 60) {
            u8 *model;
            fn_800050EC(0, 0, 1);
            model = *(u8 **)((u8 *)player + 0x84);
            fn_80005078(*(f32 *)(model + 0xA0), *(f32 *)(model + 0xA4), *(f32 *)(model + 0xA8), (161.899994f), (109.949997f), (533.570007f));
            e->timer = 0;
            e->state++;
        }
        break;
    case 9:
        if (e->timer++ > 30) {
            fn_800F93A4(player, 6, 0, 0, 6);
            *(f32 *)((u8 *)player + 0x7EC) = (17.0f);
            fn_8018996C(player, 0xB);
            e->timer = 0;
            e->state++;
        }
        break;
    case 10:
        if (*(f32 *)((u8 *)player + 0x7EC) > 0.0f)
            *(f32 *)((u8 *)player + 0x7EC) += (1.39999998f);
        else
            *(f32 *)((u8 *)player + 0x7EC) += (0.699999988f);
        *(f32 *)((u8 *)player + 0x184) += (5.0f);
        fn_800050EC(0, 0, 1);
        {
            void *cameraNode = *(void **)((u8 *)player + 0x84);
        fn_80005078(*(f32 *)((u8 *)cameraNode + 0xA0), *(f32 *)((u8 *)cameraNode + 0xA4), *(f32 *)((u8 *)cameraNode + 0xA8), (161.899994f), (109.949997f), (533.570007f));
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            *(f32 *)(game + 0x1BFC) = (0.300000012f);
            *(f32 *)(game + 0x1C00) = (0.300000012f);
        }
        if (player->transform.position.y <= 0.0f) {
            player->transform.position.y = 0.0f;
            fn_800F93A4(player, 1, 0, 0, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 11:
        if (e->timer++ > 30) {
            fn_800F93A4(player, 2, 0, 1, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 12:
        *(f32 *)((u8 *)player + 0x184) += (5.0f);
        fn_800050EC(0, 0, 1);
        {
            void *cameraNode = *(void **)((u8 *)player + 0x84);
        fn_80005078(*(f32 *)((u8 *)cameraNode + 0xA0), *(f32 *)((u8 *)cameraNode + 0xA4) + (200.0f), *(f32 *)((u8 *)cameraNode + 0xA8), (-306.5f), 0.0f, (277.640015f));
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            *(f32 *)(game + 0x1BFC) = (1.0f);
            *(f32 *)(game + 0x1C00) = (1.0f);
        }
        if (*(f32 *)((u8 *)player + 0x184) >= (900.0f)) {
            *(f32 *)((u8 *)player + 0x184) = (900.0f);
            vec[0] = (384.0f);
            vec[1] = (600.0f);
            vec[2] = 0.0f;
            effect = fn_800C513C(0x2B7, 0, vec);
            if (effect != NULL) {
                f32 randomScale = (f32)(fn_8019D630() & 1) + (4.0f);
                fn_800C52FC((GameWorldObject *)effect, 0x8000, 0xFE, 8, 0, (0.959999979f),
                            randomScale, 0.0f, 0.0f);
                if (fn_8019D630() & 1) {
                    *(u32 *)((u8 *)effect + 0xD0) |= 4;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) |= 0x80000000;
            fn_801710E8(vec, 0x1E, (0.69813174f), (0.0f));
            fn_801710E8(vec, 0x1E, (0.959931076f), (2.09439516f));
            fn_801710E8(vec, 0x1E, (0.52359879f), (4.18879032f));
            e->timer = 0;
            e->state++;
        }
        break;
    case 13:
        if (e->timer++ > 5) {
            fn_800F93A4(player, 0x79, 0, 0, 0);
            *(u32 *)((u8 *)player + 0x17C) = ((((*(u32 *)((u8 *)player + 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            e->timer = 0;
            e->index = 0;
            e->state++;
        }
        break;
    case 14:
        if (e->timer++ > 80) {
            *(f32 *)((u8 *)player + 0x184) = (600.0f);
            *(f32 *)((u8 *)player + 0x188) = 0.0f;
            fn_800F93A4(player, 0x77, 0, 1, 0x1E);
            fn_800050EC(0, 0, 0);
            fn_80004FF8((-113.050003f), (102.43f), (19.4200001f), (0.289999992f), (6.94999981f), (180.0f));
            record->value18 = (0.930000007f);
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) &= ~0x80000000u;
            e->timer = 0;
            e->index = 0;
            e->state++;
        }
        break;
    case 15:
        fn_8018996C(player, 0xC);
        if (e->timer++ > 60) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8((-120.709999f), (160.0f), (25.8500004f), (1.01999998f), (5.48000002f), (330.0f));
            fn_800F93A4(player, 0x74, 0, 1, 0x1E);
            e->timer = 0x3C;
            e->index = 0;
            e->state++;
        }
        break;
    case 16:
        if (e->timer++ > 30) {
            static const Table16 volley16 = {{3276800, 2621520, 1310760, 3932320, 1966270, 1966220, 1310960, 3932460, 4587780}};
            Table16 table = volley16;

            vec[0] = (384.0f);
            vec[1] = (600.0f);
            vec[2] = 0.0f;
            effect = fn_800C513C(0x2B7, 0, vec);
            if (effect != NULL) {
                f32 randomScale = (f32)(fn_8019D630() & 1) + (6.0f);
                fn_800C52FC((GameWorldObject *)effect, 0x8000, 0xFE, 8, 0, (0.959999979f),
                            randomScale, 0.0f, 0.0f);
                if (fn_8019D630() & 1) {
                    *(u32 *)((u8 *)effect + 0xD0) |= 4;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0xA, 0);
            fn_801710E8(vec, 0x28, (f32)(f64)table.angles[0][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[0][e->index][1] * (3.14159274f) / (180.0f));
            fn_801710E8(vec, 0x28, (f32)(f64)table.angles[1][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[1][e->index][1] * (3.14159274f) / (180.0f));
            fn_801710E8(vec, 0x28, (f32)(f64)table.angles[2][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[2][e->index][1] * (3.14159274f) / (180.0f));
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) |= 0x80000000;
            e->timer = 0;
            if (++e->index > 2) {
                *(u16 *)((u8 *)player + 0xD8) &= ~1;
                e->timer = 0;
                e->state++;
            }
        }
        break;
    case 17:
        if (e->timer++ > 90) {
            fn_800F93A4(player, 0x77, 0, 1, 0x14);
            e->timer = 0;
            e->state++;
        }
        break;
    case 18:
        fn_8018996C(player, 0xC);
        if (e->timer++ > 20) {
            vec[0] = (384.0f);
            vec[1] = (600.0f);
            vec[2] = 0.0f;
            effect = fn_800C513C(0x2B7, 0, vec);
            if (effect != NULL) {
                f32 randomScale = (f32)(fn_8019D630() & 1) + (4.0f);
                fn_800C52FC((GameWorldObject *)effect, 0x8000, 0xFE, 8, 0, (0.959999979f),
                            randomScale, 0.0f, 0.0f);
                if (fn_8019D630() & 1) {
                    *(u32 *)((u8 *)effect + 0xD0) |= 4;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            tmp = *(GameVec3 *)((u8 *)player + 0x19C);
            fn_800B1444(vec, &tmp, (35.0f));
            tmp = *(GameVec3 *)((u8 *)player + 0x19C);
            tmp.x = tmp.x - (200.0f);
            tmp.z = tmp.z + (400.0f);
            fn_800B1444(vec, &tmp, (40.0f));
            tmp = *(GameVec3 *)((u8 *)player + 0x19C);
            tmp.x = tmp.x - (100.0f);
            tmp.z = tmp.z - (60.0f);
            fn_800B1444(vec, &tmp, (30.0f));
            tmp = *(GameVec3 *)((u8 *)player + 0x19C);
            tmp.x = tmp.x - (260.0f);
            tmp.z = tmp.z - (300.0f);
            fn_800B1444(vec, &tmp, (40.0f));
            tmp = *(GameVec3 *)((u8 *)player + 0x19C);
            tmp.x = tmp.x - (200.0f);
            tmp.z = tmp.z + (200.0f);
            fn_800B1444(vec, &tmp, (30.0f));
            e->timer = 0;
            e->state++;
        }
        break;
    case 19:
        if (e->timer++ > 10) {
            fn_800F93A4(player, 6, 0, 0, 6);
            *(f32 *)((u8 *)player + 0x7EC) = (17.0f);
            *(u32 *)((u8 *)player + 0x8C) &= ~0x1000;
            fn_800050EC(0, 0, 1);
            {
                void *cameraNode = *(void **)((u8 *)player + 0x84);
            fn_80005078(*(f32 *)((u8 *)cameraNode + 0xA0), *(f32 *)((u8 *)cameraNode + 0xA4), *(f32 *)((u8 *)cameraNode + 0xA8), (45.5800018f), (38.6300011f), (247.509995f));
            }
            {
                u8 *game = (u8 *)lbl_803381B0;
            *(f32 *)(game + 0x1BFC) = (0.200000003f);
            *(f32 *)(game + 0x1C00) = (0.200000003f);
            }
            *(u32 *)((u8 *)player + 0x8C) &= ~0x40000;
            *(f32 *)((u8 *)player + 0x60) = (-113.0f);
            *(f32 *)((u8 *)player + 0x64) = 0.0f;
            *(f32 *)((u8 *)player + 0x68) = (-5.5f);
            e->timer = 0;
            e->state++;
        }
        break;
    case 20:
        if (*(f32 *)((u8 *)player + 0x7EC) > 0.0f)
            *(f32 *)((u8 *)player + 0x7EC) += (1.39999998f);
        else
            *(f32 *)((u8 *)player + 0x7EC) += (0.699999988f);
        *(f32 *)((u8 *)player + 0x60) -= (5.0f);
        *(f32 *)((u8 *)player + 0x68) += (5.5999999f);
        {
            void *cameraNode = *(void **)((u8 *)player + 0x84);
        fn_80005078(*(f32 *)((u8 *)cameraNode + 0xA0), *(f32 *)((u8 *)cameraNode + 0xA4), *(f32 *)((u8 *)cameraNode + 0xA8), (45.5800018f), (38.6300011f), (247.509995f));
        }
        {
            u8 *game = (u8 *)lbl_803381B0;
            *(f32 *)(game + 0x1BFC) = (0.300000012f);
            *(f32 *)(game + 0x1C00) = (0.300000012f);
        }
        if (player->transform.position.y <= 0.0f) {
            player->transform.position.y = 0.0f;
            fn_800F93A4(player, 1, 0, 0, 6);
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) &= ~0x80000000u;
            e->timer = 0;
            e->state = 40;
        }
        break;
    case 40:
        if (e->timer++ > 70) {
            fn_800F93A4(player, 0x77, 0, 1, 0x3C);
            *(u32 *)((u8 *)player + 0x8C) = (*(u32 *)((u8 *)player + 0x8C) | 0x40000) | 0x1000;
            *(f32 *)((u8 *)player + 0x184) = 0.0f;
            *(f32 *)((u8 *)player + 0x188) = 0.0f;
            *(f32 *)((u8 *)player + 0x18C) = (3000.0f);
            *(f32 *)((u8 *)player + 0x194) = (1.57079637f);
            fn_800050EC(0, 0, 0);
            fn_80004FF8((-79.3099976f), (90.0f), (727.299988f), (0.219999999f), (7.82000017f), (150.0f));
            record->value18 = (2.31999993f);
            e->timer = 0;
            e->state++;
        }
        break;
    case 41:
        if (e->timer++ > 100) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8((145.039993f), (320.0f), (541.349976f), (0.639999986f), (5.71999979f), (560.0f));
            record->value18 = (-0.170000002f);
            e->timer = 0x3C;
            e->index = 0;
            e->state++;
        }
        break;
    case 42:
        if (e->timer++ > 30) {
            static const Table42 volley42 = {{-1310720, 2621520, 655520, 655550, 3277040, -2621140}};
            Table42 table = volley42;

            vec[0] = (580.0f);
            vec[1] = (730.0f);
            vec[2] = 0.0f;
            effect = fn_800C513C(0x2B7, 0, vec);
            if (effect != NULL) {
                f32 randomScale = (f32)(fn_8019D630() & 3) + (6.0f);
                fn_800C52FC((GameWorldObject *)effect, 0x8000, 0xFE, 8, 0, (0.959999979f),
                            randomScale, 0.0f, 0.0f);
                if (fn_8019D630() & 1) {
                    *(u32 *)((u8 *)effect + 0xD0) |= 4;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0xA, 0);
            fn_801710E8(vec, 0x14, (f32)(f64)table.angles[0][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[0][e->index][1] * (3.14159274f) / (180.0f));
            fn_801710E8(vec, 0x14, (f32)(f64)table.angles[1][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[1][e->index][1] * (3.14159274f) / (180.0f));
            fn_801710E8(vec, 0x14, (f32)(f64)table.angles[2][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[2][e->index][1] * (3.14159274f) / (180.0f));
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) |= 0x80000000;
            e->timer = 0;
            if (++e->index > 1) {
                e->state++;
            }
        }
        break;
    case 43:
        if (e->timer++ > 60) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 44:
        if (e->timer++ > 15) {
            static const Table44 volley44 = {{-1310720, 2621520, 2621480, -1310720, 2621520, 2621480, 655520, 655550, -655240, 655520, 655550, -655240, 3277040, -2621140, -1310400, 3277040, -2621140, -1310400}};
            Table44 table = volley44;

            vec[0] = (580.0f);
            vec[1] = (730.0f);
            vec[2] = 0.0f;
            effect = fn_800C513C(0x2B7, 0, vec);
            if (effect != NULL) {
                f32 randomScale = (f32)(fn_8019D630() & 3) + (6.0f);
                fn_800C52FC((GameWorldObject *)effect, 0x8000, 0xFE, 8, 0, (0.959999979f),
                            randomScale, 0.0f, 0.0f);
                if (fn_8019D630() & 1) {
                    *(u32 *)((u8 *)effect + 0xD0) |= 4;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
            fn_801710E8(vec, 0x14, (f32)(f64)table.angles[0][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[0][e->index][1] * (3.14159274f) / (180.0f));
            fn_801710E8(vec, 0x14, (f32)(f64)table.angles[1][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[1][e->index][1] * (3.14159274f) / (180.0f));
            fn_801710E8(vec, 0x14, (f32)(f64)table.angles[2][e->index][0] * (3.14159274f) / (180.0f),
                                (f32)(f64)table.angles[2][e->index][1] * (3.14159274f) / (180.0f));
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) |= 0x80000000;
            e->timer = 0;
            if (++e->index > 5) {
                e->state++;
            }
        }
        break;
    case 45:
        if (e->timer++ > 15) {
            fn_800050EC(0, 0, 1);
            fn_80004FF8((580.0f), (780.0f), (0.0f), (0.569999993f), (-0.660000026f), (140.0f));
            {
                u8 *game = (u8 *)lbl_803381B0;
                *(f32 *)(game + 0x1BFC) = (0.300000012f);
                *(f32 *)(game + 0x1C00) = (0.300000012f);
            }
            vec[0] = (580.0f);
            vec[1] = (730.0f);
            vec[2] = 0.0f;
            effect = fn_800C513C(0x2B7, 0, vec);
            if (effect != NULL) {
                fn_800C52FC((GameWorldObject *)effect, 0x8000, 0xFE, 4, 0, (0.959999979f), (10.0f), 0.0f, 0.0f);
                if (fn_8019D630() & 1) {
                    *(u32 *)((u8 *)effect + 0xD0) |= 4;
                }
            }
            fn_800E28FC(0x14000000, -1, 0, 0xD2, 0);
            fn_801710E8(vec, 0x3C, (-1.04719758f), (1.57079637f));
            fn_801710E8(vec, 0x50, (-0.69813174f), (3.14159274f));
            fn_801710E8(vec, 0x28, (-0.34906587f), (3.8397243f));
            fn_801710E8(vec, 0x32, (0.34906587f), (0.0f));
            fn_801710E8(vec, 0x3C, (0.87266463f), (3.14159274f));
            fn_801710E8(vec, 0x28, (0.174532935f), (5.23598814f));
            {
                f32 height = 670.0f;
            *(u32 *)((u8 *)actor + 0x8C) = (*(u32 *)((u8 *)actor + 0x8C) | 0x6) & ~0x40000;
            *(f32 *)((u8 *)actor + 0x60) = (580.0f);
            *(f32 *)((u8 *)actor + 0x68) = 0.0f;
            *(f32 *)((u8 *)actor + 0x70) = (-1.0f);
            *(f32 *)((u8 *)actor + 0x64) = height;
            *(f32 *)((u8 *)actor + 0x2D4) = height;
            }
            fn_800A42C4(actor, 0x8000000A, 0, 2, 0);
            *(u32 *)((u8 *)actor + 0x17C) = (((((*(u32 *)((u8 *)actor + 0x17C) & ~0x400000) | 0x200000) & ~0x180000) | 0x40000) & ~0x20000);
            fn_8018996C(actor, 0x11);
            e->timer = 0;
            e->state++;
        }
        break;
    case 46:
        if (e->timer++ > 1) {
            GameEntity *model = fn_8019D610((u32) *(void **)((u8 *)actor + 0x84), 4);
            u8 *overlay = (u8 *)lbl_80338248;
            *(u32 *)overlay |= 1;
            fn_8019D768(*(GameVec3 *)((u8 *)model + 0xA0), (GameVec3 *)(overlay + 4));
            *(u32 *)((u8 *)lbl_803381B0 + 0xA98) |= 0x100;
            e->timer = 0;
            e->state++;
        }
        break;
    case 47:
        if (e->timer++ > 94) {
            *(f32 *)((u8 *)actor + 0x70) += (0.0166666675f);
            if (*(f32 *)((u8 *)actor + 0x70) > 0.0f) {
                *(f32 *)((u8 *)actor + 0x70) = 0.0f;
            }
        }
        if (!(*(u32 *)((u8 *)actor + 0x174) & 0x20000)) {
            fn_800A42C4(actor, 0x80000001, 0, 2, 0x1E);
            e->timer = 0;
            e->state++;
        }
        break;
    case 48:
        *(f32 *)((u8 *)actor + 0x70) += (0.0166666675f);
        if (*(f32 *)((u8 *)actor + 0x70) > 0.0f) {
            *(f32 *)((u8 *)actor + 0x70) = 0.0f;
        }
        if (e->timer++ > 30) {
            fn_8018B3E4(0x484, 0x78, 0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 49:
        if (e->timer++ > 120) {
            u8 *game = (u8 *)lbl_803381B0;
            *(f32 *)((u8 *)actor + 0x70) = 0.0f;
            {
                u32 flags = *(u32 *)(game + 0xA98);
                flags &= ~0x100u;
                flags &= ~0x80000000u;
                *(u32 *)(game + 0xA98) = flags;
            }
            *(f32 *)((u8 *)actor + 0x70) = 0.0f;
            e->timer = 0;
            e->state = 60;
        }
        break;
    case 60:
        fn_800050EC(0, 0, 1);
        fn_80004FF8((570.039978f), (780.0f), (-4.07999992f), (0.74000001f), (-0.419999987f), (140.0f));
        {
            u8 *game = (u8 *)lbl_803381B0;
            *(f32 *)(game + 0x1BFC) = (2.0f);
            *(f32 *)(game + 0x1C00) = (2.0f);
        }
        e->timer = 0;
        e->state++;
        break;
    case 61:
        if (e->timer++ > 60) {
            fn_800A42C4(actor, 0x8000000F, 0, 0, 0x1E);
            *(u32 *)((u8 *)actor + 0x17C) = (((((*(u32 *)((u8 *)actor + 0x17C) & ~0x400000) | 0x200000) & ~0x180000) | 0x40000) & ~0x20000);
            fn_8012A5D0(0, (6.52199984f));
            fn_801920D0(2, (s32)lbl_80245EAC, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 62:
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((-75.3099976f), (100.0f), (733.320007f), (0.150000006f), (7.88999987f), (130.0f));
        record->value18 = (2.61999989f);
        fn_800F93A4(player, 0x95, 0, 0, 0);
        fn_8012A5D0(1, (1.37f));
        fn_801920D0(1, (s32)lbl_80245EC4, 0);
        e->timer = 0;
        e->state++;
        break;
    case 63:
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((570.039978f), (780.0f), (-4.07999992f), (0.74000001f), (-0.419999987f), (140.0f));
        record->value18 = (-0.170000002f);
        fn_800A42C4(actor, 0x80000010, 0, 0, 0);
        fn_8012A5D0(2, (4.12699986f));
        fn_801920D0(1, (s32)lbl_80245ED0, 0);
        e->timer = 0;
        e->state++;
        break;
    case 64:
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((-75.3099976f), (100.0f), (733.320007f), (0.150000006f), (7.88999987f), (130.0f));
        record->value18 = (2.61999989f);
        fn_800F93A4(player, 0x96, 0, 0, 0);
        fn_8012A5D0(3, (7.43100023f));
        fn_801920D0(3, (s32)lbl_80245EDC, 0);
        e->timer = 0;
        e->state++;
        break;
    case 65:
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((570.039978f), (780.0f), (-4.07999992f), (0.74000001f), (-0.419999987f), (140.0f));
        record->value18 = (-0.170000002f);
        fn_800A42C4(actor, 0x80000011, 0, 0, 0);
        fn_8012A5D0(4, (6.52400017f));
        fn_801920D0(1, (s32)lbl_80245F00, 0);
        e->timer = 0;
        e->state++;
        break;
    case 66:
        if (*(u32 *)((u8 *)actor + 0x174) & 0x20000) {
            break;
        }
        fn_800A42C4(actor, 0x80000012, 0, 0, 6);
        *(u32 *)((u8 *)actor + 0x17C) = (((((*(u32 *)((u8 *)actor + 0x17C) & ~0x400000) | 0x200000) & ~0x100000) | 0x80000) & ~0x60000);
        e->timer = 0;
        e->state = 80;
        break;
    case 80:
        e->timer++;
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((570.039978f), (780.0f), (-4.07999992f), (0.74000001f), (-0.419999987f), (140.0f));
        record->value18 = (-0.170000002f);
        fn_800A42C4(actor, 0x80000013, 0, 1, 0x1E);
        *(u32 *)((u8 *)actor + 0x17C) = (((((*(u32 *)((u8 *)actor + 0x17C) & ~0x400000) | 0x200000) & ~0x180000) | 0x40000) & ~0x20000);
        fn_8012A5D0(5, (21.7810001f));
        fn_801920D0(5, (s32)lbl_80245F0C, 0);
        e->timer = 0;
        e->state++;
        break;
    case 81:
        {
            s32 alpha;
            u8 *game;
            *(u32 *)((u8 *)effect + 0x8C) |= 4;
            fn_800EA618((u8 *)effect + 0x250, actor, 7);
            alpha = *(u8 *)((u8 *)effect + 0x277) + 0x10;
            if (alpha > 0xFE) {
                alpha = 0xFF;
            }
            *(u8 *)((u8 *)effect + 0x277) = alpha;
            game = (u8 *)lbl_803381B0;
            *(f32 *)(game + 0x1B0C) -= (0.00100000005f);
            *(f32 *)(game + 0x1B10) -= (0.00240000011f);
            if (*(f32 *)(game + 0x1B0C) <= (-1.22173059f)) {
                *(f32 *)(game + 0x1B0C) = (-1.22173059f);
            }
            record->value18 -= (0.00200000009f);
            if (fn_8012A650() == 0) {
                break;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8((-75.3099976f), (100.0f), (733.320007f), (0.150000006f), (7.88999987f), (130.0f));
            record->value18 = (2.61999989f);
            fn_800F93A4(player, 0x97, 0, 0, 0);
            fn_8012A5D0(6, (4.22700024f));
            fn_801920D0(1, (s32)lbl_80245F48, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 82:
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((265.670013f), (440.0f), (372.940002f), (-0.579999983f), (8.13000011f), (1060.0f));
        record->value18 = (2.61999989f);
        fn_800A42C4(actor, 0x80000013, 0, 1, 0);
        fn_8012A5D0(7, (11.224f));
        fn_801920D0(3, (s32)lbl_80245F54, 0);
        e->timer = 0;
        e->state++;
        break;
    case 83: {
        u8 *game = (u8 *)lbl_803381B0;
        *(f32 *)(game + 0x1B10) += (0.00120000006f);
        if (*(f32 *)(game + 0x1B10) > (9.14999962f)) {
            *(f32 *)(game + 0x1B10) = (9.14999962f);
        }
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((-75.3099976f), (100.0f), (733.320007f), (0.150000006f), (7.88999987f), (130.0f));
        record->value18 = (2.61999989f);
        fn_800F93A4(player, 0x98, 0, 0, 0);
        fn_8012A5D0(8, (3.3440001f));
        fn_801920D0(1, (s32)lbl_80245F78, 0);
        e->timer = 0;
        e->state++;
        break;
    }
    case 84:
        if (fn_8012A650() == 0) {
            break;
        }
        fn_800050EC(0, 0, 0);
        fn_80004FF8((570.039978f), (780.0f), (-4.07999992f), (0.74000001f), (-0.419999987f), (140.0f));
        record->value18 = (-0.170000002f);
        fn_800A42C4(actor, 0x80000014, 0, 0, 0);
        *(u32 *)((u8 *)actor + 0x17C) = (((((*(u32 *)((u8 *)actor + 0x17C) & ~0x400000) | 0x200000) & ~0x180000) | 0x40000) & ~0x20000);
        fn_8012A5D0(9, (15.9530001f));
        fn_801920D0(4, (s32)lbl_80245F84, 0);
        e->timer = 0;
        e->state++;
        break;
    case 85:
        if (++e->timer == 160) {
            *(u32 *)((u8 *)effect + 0x8C) &= ~0x4;
        }
        if (*(u32 *)((u8 *)actor + 0x174) & 0x20000) {
            break;
        }
        fn_800A42C4(actor, 0x80000015, 0, 0, 6);
        *(u32 *)((u8 *)actor + 0x17C) = (((((*(u32 *)((u8 *)actor + 0x17C) & ~0x400000) | 0x200000) & ~0x100000) | 0x80000) & ~0x60000);
        e->timer = 0;
        e->state++;
        break;
    case 86:
        if (fn_8012A650() == 0) {
            break;
        }
        e->timer = 0;
        e->state = 100;
        break;
    case 100:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 101:
        if (fn_8012A200(0) != 0 && fn_8018AF60(e, 0) == 0) {
            fn_8018B500(0xB9, 3, 1);
            e->state = 110;
            /* fallthrough to the 110 cleanup on the same frame */
        } else {
            break;
        }
    case 110:
        fn_8019C7CC(effect);
        *(u32 *)((u8 *)actor + 0x17C) = ((*(u32 *)((u8 *)actor + 0x17C) & ~0x300000) | 0x480000) & ~0x60000;
        fn_8012A0E4(0, 2);
        fn_8018AB50(player, (0.0f), (3000.0f), (0.0f), 1);
        fn_8018AB50(actor, (300.0f), (4176.0f), (3.14159274f), 1);
        *(u32 *)((u8 *)lbl_803381B0 + 0xC5C) |= 0x80000000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}
#pragma GCC diagnostic pop

s32 fn_80188E78(void *e, int a);

void fn_8016F14C(u8 *e) {
    GameEntity *player = &lbl_802C6280;
    int state;
    fn_8018ADAC(e, 0);
    state = e[0x90];
    switch ((u8)state) {
    case 0:
        e[0x90] = state + 1;
    case 1:
        if (fn_80188E78(e, 4) != 0) {
            e[0x90] = 0x64;
        }
        break;
    case 0x64:
        e[0x90] = state + 1;
        break;
    case 0x65:
        if (fn_8018AF60(e, 4) != 0) {
            break;
        }
        e[0x90] = 0x6E;
    case 0x6E:
        fn_8019C7CC(*(void **)(e + 0xD8));
        fn_8019C7CC(*(void **)(e + 0xDC));
        fn_801894D8(1);
        fn_8018AB50(player, 0.0f, 3000.0f, 0.0f, 1);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        __asm__ volatile("" ::: "memory");
        break;
    }
}


#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub91, sub92;
    u8 pad93[0x9C - 0x93];
    s16 timer, index;
    u8 padA0[0xD0 - 0xA0];
    s32 handleD0;
    u8 padD4[4];
    GameEntity *actor;
    u8 padDC[0x158 - 0xDC];
    void *object158;
    u8 pad15C[0x198 - 0x15C];
    s32 fade;
} F25CController;

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018A744(void *e, int a);
s32 fn_8009F7C4(s32);
void fn_8018A344(s32, s32);
void fn_800D75D4(s32);
s32 fn_80190B90(void *, s32, s32);
s32 fn_80190FA4(void *, s32, s32);
void fn_80191B7C(void *, f32, f32, f32, f32);
s32 fn_801911D0(void *, s32);
s32 fn_80191DDC(void *, f32, f32, f32, f32, f32, f32, f32);
void fn_8009FEC0(s16, s16, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_8018A634(void *, s32);
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8018A6A0(s32, s32, f32, f32, f32, f32, f32);
s32 fn_800A42C4(GameEntity *, s32, s32, s32, s32);
GameEntity *fn_8019D610(u32, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8012A5D0(s32 index, f32);
void fn_801920D0(s32, s32, s32);
s32 fn_8011825C(s32);
void fn_800D8464(void *, s32 *);
void fn_800D8528(void *, s32);
s32 fn_800E348C(s32, s32, s32, s32, s32);
s32 fn_8012A650(void);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_8018996C(void *object, u32 index);
s32 fn_80005378(s32, s32, f32);
void *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
void fn_80005490(s32);
s32 fn_801711C8(void *, s32, s32);
s32 fn_8012A4B0(void);
s32 fn_801915AC(void *, s32);
void fn_8012A478(void);
s32 fn_80192A6C(void);
void fn_8019CAC0(void *);
void fn_8012A368(s32);
void fn_8012A0E4(s32 index, s32 id);
s32 fn_8012A4FC(s32, s32);
void fn_8012A1C0(s32 index);
s32 fn_80191928(void *, s32, s32);

extern const u8 lbl_80245FB4[];
extern const u8 lbl_80245FC0[];
extern const u8 lbl_80245FCC[];
extern const u8 lbl_80245FD8[];
extern const u8 lbl_80245FE4[];
extern const u8 lbl_80245FF0[];
extern const u8 lbl_80246008[];
extern const u8 lbl_80246020[];

void fn_8016F25C(F25CController *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;
    GameRecord2C *record = lbl_803381B0->records18;
    u8 *ov = (u8 *)lbl_803381B0 + 0xDF20;
    GameVec3 vec;
    ModelNode *model;
    u8 state;

    fn_8018ADAC(e, 0);
    state = e->state;
    switch ((u8)state) {
    case 0:
        if (fn_8009F7C4(0xA9) != 0) {
            fn_8018A344(3, 3);
            fn_800D75D4(0xB);
            U32AT(lbl_803381B0, 0xA98) &= ~0x40000000;
            e->timer = 0;
            e->sub91 = 0;
            e->state++;
            e->sub92 = 0;
        }
        break;
    case 1:
        if (fn_80190B90(e, 0xA9, 0) != 0) {
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 2:
        if (fn_80190FA4(e, 0xA9, 1) != 0) {
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 3:
        fn_80191B7C(e, 418.0f, 32.0f, -32.0f, -1.57079637f);
        if (fn_801911D0(e, 0) != 0) {
            e->timer = 0;
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 4:
        if (fn_80191DDC(e, 416.0f, 96.0f, -29.0f, 0.15f, 208.0f, 0.10646508634090424f, 4.33f) != 0) {
            e->timer = 0;
            e->state = 10;
        }
        break;
    case 10:
        if (e->timer++ > 140) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xA9, 3, 6);
            fn_8009FEC0(0x6C, 4, 6);
            fn_8009FEC0(0xE4, 4, 6);
            fn_8009FEC0(0xEF, 4, 6);
            fn_8009FEC0(0xF0, 4, 6);
            U32AT(lbl_803381B0, 0xA80) &= ~0x02000000;
            fn_800F93A4(player, 0, 0, 1, 10);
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
            actor = fn_8009F3C4(-1, 0x2B707, 0xA9, 0, 0xFF, 2.78f, -47.0f, 0.0f, 43.0f, 0x100201, 0xFF, 0);
            e->actor = actor;
            fn_8018A6A0((s32)actor, 1, -47.0f, 0.0f, 43.0f, 2.78f, 1.0f);
            fn_800A42C4(actor, 0x80000016, 0, 1, 0);
            U32AT(actor, 0x17C) = ((((U32AT(actor, 0x17C) & ~0x400000) | 0x200000) & ~0x180000) | 0x40000) & ~0x20000;
            S16AT(actor, 0x9D2) = 1;
            model = (ModelNode *)fn_8019D610(U32AT(actor, 0x84), 4);
            {
                u8 *game = (u8 *)lbl_803381B0;
                PTRAT(actor, 0x2CC) = &model->position;
                U32AT(game, 0xA70) |= 0x2000;
            }
            fn_800050EC(0, 0, 1);
            fn_80004FF8(25.05f, 52.87f, -20.96f, 0.25f, 4.61f, 160.0f);
            {
                u8 *game = (u8 *)lbl_803381B0;
                F32AT(game, 0x1BFC) = 1.0f;
                F32AT(game, 0x1C00) = 1.0f;
            }
            fn_8012A5D0(10, 4.615f);
            fn_801920D0(1, (s32)lbl_80245FB4, 0);
            fn_800D8464(player, (s32 *)fn_8011825C(0xE));
            fn_800D8464(actor, (s32 *)fn_8011825C(0xC));
            fn_800D8528(player, 0x300);
            fn_800D8528(actor, 0x300);
            e->timer = 0;
            e->state++;
        }
        break;
    case 11:
        if (PTRAT(actor, 0x1074) != NULL) {
            fn_800E348C(S32AT(actor, 0x1074), 1, 0, 1, 0);
        }
        if (PTRAT(actor, 0x1078) != NULL) {
            fn_800E348C(S32AT(actor, 0x1078), 1, 0, 1, 0);
        }
        e->timer = 0;
        e->state++;
        break;
    case 12:
        record->value18 -= 0.1f;
        if (record->value18 < -2.16) {
            record->value18 = -2.16f;
        }
        if (fn_8012A650() != 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-18.23f, 52.87f, -9.71f, 0.22f, 2.93f, 120.0f);
            record->value18 = -2.79f;
            fn_8012A5D0(0x12, 3.994f);
            fn_801920D0(1, (s32)lbl_80245FC0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 13:
        if (fn_8012A650() != 0) {
            u8 *game;
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 10, 0);
            game = (u8 *)lbl_803381B0;
            U32AT(game, 0xA70) |= 0x20;
            U32AT(game, 0xA98) |= 0xC0;
            ov[0xD6] = 2;
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        if (fn_800E2A20(e->fade) != 0) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA80);
                flags |= 0x8000;
                flags |= 0xF0000;
                U32AT(lbl_803381B0, 0xA80) = flags;
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x15:
        if (e->timer++ > 10) {
            fn_800E2A5C(e->fade);
            {
                u32 flags = U32AT(lbl_803381B0, 0xA80);
                flags |= 0x8000;
                flags &= ~0xC0000;
                flags |= 0x30000;
                U32AT(lbl_803381B0, 0xA80) = flags;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-9.33f, 75.0f, 14.3f, 0.18f, 6.24f, 100.0f);
            record->value18 = 0.0f;
            F32AT(player, 0x60) = 0.0f;
            F32AT(player, 0x64) = 0.0f;
            F32AT(player, 0x68) = 0.0f;
            U32AT(player, 0x8C) &= ~0x40000;
            F32AT(player, 0x70) = 0.0f;
            F32AT(player, 0x2D4) = 0.0f;
            fn_800F93A4(player, 0xC, 0, 0, 0);
            F32AT(player, 0x104) = 0.1f;
            fn_8018996C(player, 9);
            F32AT(actor, 0x60) = 0.0f;
            F32AT(actor, 0x64) = 0.0f;
            U32AT(actor, 0x8C) &= ~0x40000;
            F32AT(actor, 0x68) = 1000.0f;
            F32AT(actor, 0x70) = 0.0f;
            F32AT(actor, 0x2D4) = 0.0f;
            fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
            U32AT(ov, 0) |= 1;
            F32AT(ov, 4) = 256.0f;
            F32AT(ov, 8) = 224.0f;
            {
                u8 *game = (u8 *)lbl_803381B0;
                U32AT(game, 0xA98) = (U32AT(game, 0xA98) | 0x500) & ~0xC0;
                U32AT(game, 0xA70) &= ~0x20;
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x16:
        if ((f32)e->timer == 50.0f) {
            void *obj;
            fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
            fn_80005378(2, 0x14, 10.0f);
            model = (ModelNode *)fn_8019D610(U32AT(player, 0x84), 0xB);
            fn_8019D768(model->position, &vec);
            obj = fn_800C5228(0x107, 0, &vec, 0x16);
            if (obj != NULL) {
                fn_800C52FC(obj, 0x8000, 0xFE, 5, 0, 1.0f, 10.0f, 0.0f, 0.0f);
            }
            U32AT(ov, 0) |= 1;
            *(GameVec3 *)(ov + 4) = vec;
        }
        if ((f32)e->timer++ > 110.0f) {
            fn_800F93A4(player, 0xD, 0, 0, 1);
            F32AT(player, 0x104) = 0.1f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x17:
        if ((f32)e->timer == 60.0f) {
            void *obj;
            fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
            fn_80005378(2, 0x14, 10.0f);
            model = (ModelNode *)fn_8019D610(U32AT(player, 0x84), 7);
            fn_8019D768(model->position, &vec);
            obj = fn_800C5228(0x107, 0, &vec, 0x16);
            if (obj != NULL) {
                fn_800C52FC(obj, 0x8000, 0xFE, 5, 0, 1.0f, 10.0f, 0.0f, 0.0f);
            }
            U32AT(ov, 0) |= 1;
            *(GameVec3 *)(ov + 4) = vec;
        }
        if ((f32)e->timer++ > 120.0f) {
            fn_800F93A4(player, 0x1B, 0, 0, 1);
            fn_8018996C(player, 0xD);
            F32AT(player, 0x104) = 0.1f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x18:
        if ((f32)e->timer == 120.0f) {
            void *obj;
            fn_800E28FC(0x14000000, -1, 0, 0x14, 0);
            fn_80005378(2, 0x14, 10.0f);
            vec.x = 384.0f;
            vec.y = 112.0f;
            obj = fn_800C5228(0x107, 0, &vec, 0x16);
            if (obj != NULL) {
                fn_800C52FC(obj, 0x8000, 0xFE, 5, 0, 1.0f, 10.0f, 0.0f, 0.0f);
            }
            U32AT(ov, 0) |= 1;
            *(GameVec3 *)(ov + 4) = vec;
        }
        if ((f32)e->timer++ > 180.0f) {
            fn_800F93A4(player, 0xF, 1, 0, 1);
            F32AT(player, 0x104) = 0.1f;
            F32AT(player, 0x70) = -0.17453293f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x19:
        if ((f32)e->timer == 50.0f) {
            void *obj;
            fn_800E28FC(0x14000000, -1, 0, 0x28, 0);
            fn_80005378(2, 0x28, 20.0f);
            model = (ModelNode *)fn_8019D610(U32AT(player, 0x84), 7);
            fn_8019D768(model->position, &vec);
            obj = fn_800C5228(0x107, 0, &vec, 0x16);
            if (obj != NULL) {
                fn_800C52FC(obj, 0x8000, 0xFE, 3, 0, 1.0f, 10.0f, 0.0f, 0.0f);
            }
            U32AT(ov, 0) |= 1;
            *(GameVec3 *)(ov + 4) = vec;
        }
        if ((f32)e->timer++ > 150.0f) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA80);
                flags |= 0x8000;
                flags |= 0xD0000;
                flags &= ~0x20000;
                U32AT(lbl_803381B0, 0xA80) = flags;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(10.16f, 92.87f, -22.99f, 0.49f, 3.24f, 100.0f);
            record->value18 = -3.84f;
            fn_8018996C(player, 0xB);
            F32AT(player, 0x60) = 0.0f;
            F32AT(player, 0x64) = 0.0f;
            F32AT(player, 0x68) = 1000.0f;
            U32AT(player, 0x8C) &= ~0x40000;
            F32AT(player, 0x70) = 0.0f;
            F32AT(actor, 0x60) = 0.0f;
            F32AT(actor, 0x64) = 0.0f;
            F32AT(actor, 0x68) = 0.0f;
            U32AT(actor, 0x8C) &= ~0x40000;
            F32AT(actor, 0x70) = 3.14159274f;
            F32AT(actor, 0x2D4) = 0.0f;
            fn_800F93A4(actor, 0xB, 0xA, 0, 0);
            F32AT(actor, 0x104) = 0.1f;
            fn_8012A5D0(0x13, 2.185f);
            fn_801920D0(1, (s32)lbl_80245FCC, 0);
            U32AT(ov, 0) |= 1;
            F32AT(ov, 4) = 256.0f;
            F32AT(ov, 8) = 224.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x1A:
        if (e->timer++ > 0x30) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x78, 0);
            e->handleD0 = fn_80005378(2, -1, 10.0f);
            e->timer = 0;
            e->state = 0x1E;
        }
        break;
    case 0x1E:
        if (fn_800E2A20(e->fade) != 0 && fn_8012A650() != 0) {
            fn_800E2A5C(e->fade);
            fn_80005490((s16)e->handleD0);
            {
                u8 *game = (u8 *)lbl_803381B0;
                {
                    u32 flags = U32AT(game, 0xA98);
                    flags &= ~0x400u;
                    flags &= ~0x100u;
                    U32AT(game, 0xA98) = flags;
                }
                U32AT(game, 0xA80) &= ~0xF8000;
            }
            fn_800050EC(0, 0, 0);
            fn_80004FF8(223.54f, 52.87f, -67.16f, 0.04f, 3.29f, 500.0f);
            record->value18 = -3.49f;
            U32AT(player, 0x8C) |= 0x40000;
            F32AT(player, 0x184) = 1133.0f;
            F32AT(player, 0x188) = 27.62f;
            F32AT(player, 0x18C) = 1945.0f;
            F32AT(player, 0x194) = -1.57079637f;
            fn_800F93A4(player, 0, 0, 1, 0x3C);
            F32AT(player, 0x104) = 1.0f;
            U32AT(actor, 0x8C) |= 0x40000;
            F32AT(actor, 0x184) = 760.0f;
            F32AT(actor, 0x188) = 0.0f;
            F32AT(actor, 0x18C) = 2046.0f;
            F32AT(actor, 0x194) = 1.57079637f;
            F32AT(actor, 0x2D4) = 0.0f;
            fn_800A42C4(actor, 0x80000017, 0, 0, 0);
            F32AT(actor, 0x104) = 1.0f;
            fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
            fn_8012A5D0(0x14, 3.961f);
            fn_801920D0(1, (s32)lbl_80245FD8, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x1F:
        if (!(U32AT(actor, 0x174) & 0x20000)) {
            fn_800A42C4(actor, 0x80000018, 0, 1, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x20:
        if (fn_8012A650() != 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(412.31f, 92.87f, -34.48f, 0.11f, 4.4f, 170.0f);
            record->value18 = -2.0943952f;
            fn_800F93A4(player, 0x99, 0, 0, 0);
            U32AT(player, 0x17C) = ((((U32AT(player, 0x17C) & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
            fn_8012A5D0(0xB, 4.067f);
            fn_801920D0(1, (s32)lbl_80245FE4, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x21:
        if (fn_8012A650() != 0 && !(U32AT(player, 0x174) & 0x20000)) {
            fn_800F93A4(player, 0x2D, 0, 0, 0xA);
            F32AT(player, 0x104) = 0.7f;
            fn_8012A5D0(0x15, 3.736f);
            fn_801920D0(2, (s32)lbl_80245FF0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x22:
        if (e->timer++ > 0x28) {
            F32AT(player, 0x104) = 1.0f;
            U32AT(lbl_803381B0, 0xA98) = (U32AT(lbl_803381B0, 0xA98) | 0x100000) | 0x500;
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x23:
        if (e->timer++ > 0x48) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA98);
                flags &= ~0x400u;
                flags &= ~0x100u;
                U32AT(lbl_803381B0, 0xA98) = flags;
            }
            fn_800F93A4(player, 0x2E, 0, 0, 0xA);
            F32AT(player, 0x104) = 0.7f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x24:
        if (e->timer++ > 0x46) {
            F32AT(player, 0x104) = 1.0f;
            U32AT(lbl_803381B0, 0xA98) = (U32AT(lbl_803381B0, 0xA98) | 0x100000) | 0x500;
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x25:
        if (fn_8012A650() != 0) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x26:
        if (e->timer++ > 0x3C) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA98);
                flags &= ~0x400u;
                flags &= ~0x100u;
                U32AT(lbl_803381B0, 0xA98) = flags;
            }
            e->timer = 0;
            e->state = 0x28;
        }
        break;
    case 0x28:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(-6.7f, 72.87f, 25.82f, -0.41f, 1.89f, 130.0f);
        record->value18 = 3.14159274f;
        U32AT(actor, 0x8C) |= 0x40000;
        F32AT(actor, 0x184) = 660.0f;
        F32AT(actor, 0x188) = 0.0f;
        F32AT(actor, 0x18C) = 2046.0f;
        F32AT(actor, 0x194) = 1.8f;
        F32AT(actor, 0x2D4) = 0.0f;
        fn_800A42C4(actor, 0x80000019, 0, 0, 0);
        if (PTRAT(actor, 0x1074) != NULL) {
            fn_800E348C(S32AT(actor, 0x1074), 2, 0, 1, 0);
        }
        if (PTRAT(actor, 0x1078) != NULL) {
            fn_800E348C(S32AT(actor, 0x1078), 2, 0, 1, 0);
        }
        F32AT(actor, 0x104) = 1.0f;
        fn_8012A5D0(0xC, 4.806f);
        fn_801920D0(2, (s32)lbl_80246008, 0);
        e->timer = 0;
        e->index = 0;
        e->state++;
        break;
    case 0x29:
        if (e->index-- <= 0) {
            e->index = (u8)((u32)fn_8019D630() % 20) + 30;
            fn_801711C8(e, e->index, 0);
        }
        if (fn_8012A650() != 0) {
            e->timer = 0;
            e->index = 0;
            e->state++;
        }
        break;
    case 0x2A:
        if (e->index-- <= 0) {
            e->index = (u8)((u32)fn_8019D630() % 10) + 20;
            fn_801711C8(e, e->index, 0);
        }
        if (e->timer++ > 0x1E) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(412.31f, 92.87f, -34.48f, 0.11f, 4.4f, 170.0f);
            record->value18 = -2.0943952f;
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            U32AT(player, 0x8C) |= 0x40000;
            F32AT(player, 0x184) = 1133.0f;
            F32AT(player, 0x188) = 27.62f;
            F32AT(player, 0x18C) = 1945.0f;
            F32AT(player, 0x194) = -1.57079637f;
            fn_800F93A4(player, 0x79, 0, 1, 0);
            F32AT(player, 0x104) = 1.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2B:
        if (e->index-- <= 0) {
            e->index = (u8)((u32)fn_8019D630() % 5) + 10;
            fn_801711C8(e, e->index, 0);
        }
        if (e->timer++ > 0x1E) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-3.4f, 52.87f, 3.7f, 0.25f, 2.41f, 160.0f);
            fn_800A42C4(actor, 0x8000001A, 0, 0, 0);
            if (PTRAT(actor, 0x1074) != NULL) {
                fn_800E348C(S32AT(actor, 0x1074), 1, 0, 1, 0);
            }
            if (PTRAT(actor, 0x1078) != NULL) {
                fn_800E348C(S32AT(actor, 0x1078), 1, 0, 1, 0);
            }
            record->value18 = 3.14159274f;
            U8AT(actor, 0x277) = 0xFF;
            U32AT(actor, 0x8C) |= 0x10;
            fn_8012A5D0(0x17, 11.76f);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2C:
        if (e->index-- <= 0) {
            e->index = (u8)((u32)fn_8019D630() % 5) + 10;
            fn_801711C8(e, e->index, 0);
        }
        if (e->timer++ > 0x1AD) {
            e->fade = fn_800E28FC(0x4000000, 0, -1, 0x78, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2D:
        if (e->index-- <= 0) {
            e->index = (u8)((u32)fn_8019D630() % 5) + 10;
            fn_801711C8(e, e->index, 0);
        }
        U8AT(actor, 0x277) -= 2;
        if (U8AT(actor, 0x277) < 0x10) {
            U8AT(actor, 0x277) = 0;
        }
        if (fn_800E2A20(e->fade) != 0) {
            U8AT(actor, 0x277) = 0;
            U32AT(actor, 0x8C) &= ~4;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x2E:
        if (fn_8012A650() != 0) {
            e->timer = 0;
            e->state = 0x32;
        }
        break;
    case 0x32:
        if (e->timer++ > 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(31.93f, 112.87f, -96.2f, -0.55f, 4.19f, 750.0f);
            fn_800E2A5C(e->fade);
            fn_800E28FC(0x14000000, -1, 0, 0x3C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x33:
        if (e->timer < 90 && e->index-- <= 0) {
            e->index = (u8)((u32)fn_8019D630() % 20) + 20;
            fn_801711C8(e, e->index, 0);
        }
        if (e->timer++ > 0xB4) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x3C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x34:
        if (fn_800E2A20(e->fade) != 0) {
            e->timer = 0;
            e->state = 0x3C;
        }
        break;
    case 0x3C:
        if (fn_8012A4B0() != 0) {
            {
                u32 flags = U32AT(lbl_803381B0, 0xA80);
                flags |= 0x20F0000;
                flags |= 0x8400;
                U32AT(lbl_803381B0, 0xA80) = flags;
            }
            e->sub91 = 0;
            e->sub92 = 0;
            e->state++;
        }
        break;
    case 0x3D:
        if (fn_801915AC(e, 0) != 0) {
            fn_8012A478();
            e->state++;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 0x3E:
        if (fn_800E2A20(e->fade) != 0 && fn_8012A4B0() != 0) {
            if (fn_80192A6C() != 0) {
                e->state = 0x64;
            } else {
                fn_8018A744(e, 0);
                fn_8018A344(1, 3);
                fn_8009FEC0(0xA9, 3, 6);
                fn_8019CAC0(e->object158);
                {
                    u32 flags = U32AT(lbl_803381B0, 0xA80);
                    flags |= 0x8000;
                    flags |= 0xC0000;
                    flags &= ~0x30000;
                    U32AT(lbl_803381B0, 0xA80) = flags;
                }
                fn_800050EC(0, 0, 0);
                fn_80004FF8(0.0f, 100.0f, 0.0f, -0.09f, -0.77f, 100.0f);
                record->value18 = 1.7453293f;
                F32AT(actor, 0x60) = 0.0f;
                F32AT(actor, 0x64) = 0.0f;
                F32AT(actor, 0x68) = 0.0f;
                U32AT(actor, 0x8C) &= ~0x40000;
                F32AT(actor, 0x70) = 0.0f;
                F32AT(actor, 0x2D4) = 0.0f;
                fn_800A42C4(actor, 0x8000001B, 0, 0, 0);
                U32AT(actor, 0x8C) = (U32AT(actor, 0x8C) & ~0x10) | 4;
                U8AT(actor, 0x277) = 0xFF;
                F32AT(actor, 0x104) = 1.0f;
                fn_800E2A5C(e->fade);
                fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
                fn_8012A5D0(0x16, 11.682f);
                fn_8012A368(0x16);
                fn_801920D0(3, (s32)lbl_80246020, 0);
                fn_800D8464(actor, (s32 *)fn_8011825C(0x10));
                e->timer = 0;
                e->state++;
            }
        }
        break;
    case 0x3F:
        F32AT(lbl_803381B0, 0x1B24) += 0.5f;
        if (e->timer++ > 0xF9) {
            fn_800E28FC(0x4000000, 0, 0xFF, 0xB4, 0);
            fn_8012A0E4(1, 0xB);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x40:
        F32AT(lbl_803381B0, 0x1B24) += 0.5f;
        if (fn_8012A650() != 0) {
            fn_800E28FC(0x4000000, 0, 0xFF, 0xB4, 0);
            e->timer = 0;
            e->state = 0x64;
            e->sub91 = 0;
            e->sub92 = 0;
        }
        break;
    case 0x64:
        if (fn_8018AF60(e, 4) != 0) {
            break;
        }
        if (fn_8012A4FC(1, 0xB) != 0) {
            fn_8012A1C0(0);
        }
        e->state++;
    case 0x65:
        fn_80191928(e, 5, 1);
        break;
    }
}

typedef f32 Mtx[3][4];
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXConcat(Mtx a, Mtx b, Mtx ab);
void PSMTXMultVec(Mtx m, GameVec3 *src, GameVec3 *dst);
void PSVECAdd(GameVec3 *a, GameVec3 *b, GameVec3 *ab);

s32 fn_801710E8(void *origin, s32 frames, f32 pitch, f32 yaw) {
    GameVec3 target;
    GameVec3 offset;
    Mtx rotX;
    Mtx rotY;
    Mtx rot;

    offset.x = 0.0f;
    offset.y = 0.0f;
    offset.z = 800.0f;
    PSMTXRotRad(rotX, 'x', pitch);
    PSMTXRotRad(rotY, 'y', yaw);
    PSMTXConcat(rotY, rotX, rot);
    PSMTXMultVec(rot, &offset, &target);
    PSVECAdd(origin, &target, &target);
    fn_800B1444(origin, &target, frames);
    return 0;
}

s32 fn_801711C8(void *arg, s32 frames, s32 mode) {
    C734Controller *e = arg;
    s16 angles[3][6][2] = {
        {{-20, 0}, {-10, 190}, {-20, 320}, {-20, 0}, {-10, 190}, {-20, 320}},
        {{-10, 160}, {-60, 300}, {-40, 40}, {-10, 160}, {-60, 300}, {-40, 40}},
        {{-50, 240}, {-40, 80}, {-10, 120}, {-50, 240}, {-40, 80}, {-10, 120}},
    };
    GameEntity *actor = e->actor;
    GameWorldObject *fx;
    s32 handle;
    u8 index;
    s32 flip;

    fx = (GameWorldObject *)fn_800C513C(0x2B7, 0, &((ModelNode *)actor->value84)->position);
    if (fx != NULL) {
        flip = fn_8019D630() & 1;
        fn_8019D630();
        fn_800C52FC(fx, 0x8000, 0xFE, 14, flip, 0.96f, 2.0f, 0.0f, 0.0f);
    }
    if (mode != 0) {
        handle = fn_800E28FC(0x4000000, -1, 0, frames, 0);
    } else {
        handle = fn_800E28FC(0x14000000, -1, 0, frames, 0);
    }
    index = (u32)fn_8019D630() % 6;
    fn_801710E8(&((ModelNode *)actor->value84)->position, 20, angles[0][index][0] * 3.14159274f / 180.0f,
                angles[0][index][1] * 3.14159274f / 180.0f);
    fn_801710E8(&((ModelNode *)actor->value84)->position, 10, angles[1][index][0] * 3.14159274f / 180.0f,
                angles[1][index][1] * 3.14159274f / 180.0f);
    fn_801710E8(&((ModelNode *)actor->value84)->position, 15, angles[2][index][0] * 3.14159274f / 180.0f,
                angles[2][index][1] * 3.14159274f / 180.0f);
    return handle;
}

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x130];
    u32 flags130;
    u8 pad134[0x1AFC - 0x134];
    f32 cameraTargetZ1AFC;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

s32 fn_800D7A54(void *);
void fn_8012A548(s32, s32);
s32 fn_8012A584(s32, s32);
extern const u8 lbl_8024606C[];
extern const u8 lbl_80246078[];

s32 fn_80129D10(s32, s32);
GameEntity *fn_8009F844(s32);
void fn_80191B0C(void *a, f32 c, void *b);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
typedef struct {
    u8 pad0[0xA4];
    f32 valueA4;
    u8 padA8[0x178 - 0xA8];
    u32 flags178;
    u8 pad17C[0x27C - 0x17C];
    f32 matrix27C[3][4];
    u8 pad2AC[0x7B8 - 0x2AC];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop7C8;

extern u8 lbl_80246044[];
extern u8 lbl_8024604C[];
extern u8 lbl_80246058[];
extern u8 lbl_80246060[];
extern u8 lbl_802460B0[];
extern u8 lbl_802460B8[];
extern u8 lbl_802460C4[];
extern u8 lbl_802460CC[];

void fn_80171460(C734Controller *e) {
    if (e->state == 0) {
        e->state++;
    }
}

void fn_80171478(C734Controller *e) {
}

void fn_8017147C(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_8024604C, lbl_80246044, 0);
}

void fn_801714B4(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_80246060, lbl_80246058, 1);
}

void fn_801714EC(C734Controller *e) {
    Prop7C8 *prop;

    switch (e->state) {
    case 0:
        e->state++;
        break;
    case 1:
        for (prop = *(Prop7C8 **)((u8 *)lbl_803381B0 + 0xC);
             prop < *(Prop7C8 **)((u8 *)lbl_803381B0 + 0xC) + U32AT(lbl_803381B0, 0x40); prop++) {
            switch (prop->kind7B8) {
            case 0x126 ... 0x12D:
                prop->flags178 |= 0x10;
                prop->valueA4 -= 0.001f;
                if (prop->valueA4 > 1.0f) {
                    prop->valueA4 = 0.0f;
                }
                PSMTXTrans(prop->matrix27C, 0.0f, prop->valueA4, 1.0f);
                break;
            }
        }
        break;
    }
}

void fn_801715E8(C734Controller *e) {
    GameEntity *player = &lbl_802C6280;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        if (GAME_WORDS->flags130 & 0x4000) {
            fn_8012A4FC(0, 0);
            lbl_803381B0->flagsA98 |= 0x1000;
            fn_8019CF9C(e);
            break;
        }
        GAME_WORDS->flags130 |= 0x4000;
        fn_8018A344(1, 3);
        fn_8009FEC0(0x66, 4, 6);
        fn_8009FEC0(0x67, 4, 6);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2911.0f, -2030.0f, 10308.0f, 0.26f, 4.33f, 514.0f);
        F32AT(player, 0x1B4) = -300.0f;
        player->referenceY = -2200.0f;
        player->value1B8 = -2200.0f;
        F32AT(player, 0x1BC) = 550.0f;
        player->position184.x = -300.0f;
        player->position184.y = -2200.0f;
        player->position184.z = 550.0f;
        player->flags7A8 |= 0x20;
        player->flags8C &= ~4;
        e->timer = 0;
        e->state++;
        /* fall through */
    case 1:
        if (fn_800D7A54(e) != 0) {
            fn_800E28FC(0x14000000, 0xFF, 0, 20, 0);
            fn_8012A1C0(0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if (fn_8012A200(0) != 0) {
            fn_8012A0E4(0, 0);
            lbl_803381B0->flagsA98 |= 0x1000;
            fn_800F93A4(player, 6, 0, 0, 6);
            player->flags7A8 &= ~0x20;
            player->value7EC = 17.0f;
            player->flags8C |= 4;
            fn_8012A368(0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (player->value7EC > 0.0f) {
            player->value7EC += 1.4f;
        } else {
            player->value7EC += 0.7f;
        }
        player->position184.x += 6.0f;
        player->position184.z += 1.0f;
        if (player->position184.x > 0.0f) {
            player->position184.x = 0.0f;
        }
        if (player->position184.y <= -2200.0f) {
            fn_800F93A4(player, 1, 0, 0, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 4:
        if (e->timer++ > 60) {
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        fn_800050EC(0, 0, 0);
        fn_80004FF8(2892.0f, -2130.0f, 10272.0f, 0.4f, 5.06f, 104.0f);
        fn_800F93A4(player, 0, 0, 1, 30);
        e->timer = 0;
        e->state++;
        break;
    case 0x15:
        if (e->timer++ > 30) {
            fn_8012A5D0(0, 2.298f);
            fn_800D8464(player, (s32 *)fn_8011825C(8));
            fn_801920D0(1, (s32)lbl_8024606C, 1);
            fn_800F93A4(player, 0, 0, 1, 60);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x16:
        if (fn_8012A650() != 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(3133.0f, -1790.0f, 10378.0f, -0.1f, 5.27f, 1250.0f);
            fn_800F93A4(player, 0x74, 0, 1, 60);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x17:
        fn_800050EC(0, 0, 1);
        GAME_WORDS->cameraTargetZ1AFC += 10.0f;
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 1.0f;
        if (GAME_WORDS->cameraTargetZ1AFC > 11170.0f) {
            GAME_WORDS->cameraTargetZ1AFC = 11170.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x18:
        if (e->timer++ > 60) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(2892.0f, -2130.0f, 10272.0f, 0.4f, 5.06f, 104.0f);
            fn_800D8464(player, (s32 *)fn_8011825C(10));
            fn_801920D0(1, (s32)lbl_80246078, 1);
            fn_800F93A4(player, 0, 0, 1, 60);
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A548(0, 0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A584(0, 0) != 0 && fn_8018AF60(e, 0) == 0) {
            fn_8012A4FC(0, 0);
            lbl_803381B0->flagsA98 |= 0x1000;
            fn_8018AB50(player, -2200.0f, 602.0f, 0.0f, 1);
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_80171C40(C734Controller *e) {
}

void fn_80171C44(C734Controller *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;

    switch (e->state) {
    case 0:
        if (U32AT(lbl_803381B0, 0x134) & 0x80000000) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->actor = fn_8009F3C4(-1, 0x6B707, 0xB2, 0, 0xFF, -1.57079637f, 55.0f, -1180.0f, 4673.0f, 0x300201, 0xFF, 0);
            e->state = 0x64;
        } else if (player->position184.z >= 4300.0f) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0x66, 4, 6);
            fn_8009FEC0(0x67, 4, 6);
            U32AT(lbl_803381B0, 0x134) |= 0x80000000;
            actor = fn_8009F3C4(-1, 0x6B707, 0xB2, 0, 0xFF, -1.57079637f, 55.0f, -1180.0f, 4673.0f, 0x300201, 0xFF, 0);
            e->actor = actor;
            actor->flags8C &= ~4;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 20, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        if (fn_8012A200(0) != 0 && fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0 && fn_8018AF60(e, 0) == 0) {
            fn_8012A0E4(0, 6);
            lbl_803381B0->flagsA98 &= ~0x1000;
            fn_8018AB50(actor, -1180.0f, 4673.0f, 3.14159274f, 1);
            lbl_803381B0->flagsC5C |= 0x80000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_80171F18(C734Controller *e) {
    GameEntity *obj;

    switch (e->state) {
    case 0:
        if (fn_8009F7C4(0xB2) != 0) {
            fn_8018A344(3, 3);
            fn_8009FEC0(0x66, 4, 6);
            fn_8009FEC0(0x67, 4, 6);
            fn_8012A1C0(0);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            obj = fn_8009F844(0xB2);
            e->vectorB4 = ((ModelNode *)obj->value84)->position;
            e->phase = 0.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        fn_80191B0C(&e->phase, 15.0f, &e->vectorB4);
        if (fn_800E2A20(e->fade) != 0) {
            fn_800D75D4(11);
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x4000000, -1, 0xFF, 20, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if ((lbl_803381B0->flagsA70 & 0x400) && fn_800E2A20(e->fade) != 0) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (e->timer++ > 29) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0) {
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
            fn_8018A220(5, 2, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_80172158(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_802460B8, lbl_802460B0, 0);
}

void fn_80172190(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_802460CC, lbl_802460C4, 1);
}

void fn_801721C8(C734Controller *e) {
    if (e->state == 0) {
        e->state++;
    }
}

void fn_801721E0(C734Controller *e) {
}

extern u8 lbl_8024620C[];
extern u8 lbl_80246214[];
extern u8 lbl_80246220[];
extern u8 lbl_80246228[];
extern u8 lbl_802462E4[];
extern u8 lbl_802462EC[];
extern u8 lbl_802462F8[];
extern u8 lbl_80246300[];

void fn_801721E4(C734Controller *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;

    switch (e->state) {
    case 0:
        if (U32AT(lbl_803381B0, 0x134) & 0x40000000) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->actor = fn_8009F3C4(-1, 0x6B707, 0xB3, 0, 0xFF, 3.14159274f, 0.0f, 9200.0f, 3500.0f, 0x300201, 0xFF, 0);
            e->state = 0x64;
        } else if (player->position184.z >= 3300.0f) {
            fn_8018A344(1, 3);
            U32AT(lbl_803381B0, 0x134) |= 0x40000000;
            actor = fn_8009F3C4(-1, 0x6B707, 0xB3, 0, 0xFF, 3.14159274f, 0.0f, 9200.0f, 3500.0f, 0x300201, 0xFF, 0);
            e->actor = actor;
            actor->flags8C &= ~4;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 20, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        if (fn_8012A200(0) != 0 && fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0 && fn_8018AF60(e, 0) == 0) {
            fn_8012A0E4(0, 7);
            fn_8018AB50(actor, 9200.0f, 3500.0f, 3.14159274f, 1);
            lbl_803381B0->flagsC5C |= 0x80000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_80172488(C734Controller *e) {
    GameEntity *obj;

    switch (e->state) {
    case 0:
        if (fn_8009F7C4(0xB3) != 0) {
            fn_8018A344(3, 3);
            fn_8012A1C0(0);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            obj = fn_8009F844(0xB3);
            e->vectorB4 = ((ModelNode *)obj->value84)->position;
            e->phase = 0.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        fn_80191B0C(&e->phase, 15.0f, &e->vectorB4);
        if (fn_800E2A20(e->fade) != 0) {
            fn_800D75D4(11);
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x4000000, -1, 0xFF, 20, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if ((lbl_803381B0->flagsA70 & 0x400) && fn_800E2A20(e->fade) != 0) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (e->timer++ > 29) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0) {
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
            fn_8018A220(5, 3, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_801726A8(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_80246214, lbl_8024620C, 0);
}

void fn_801726E0(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_80246228, lbl_80246220, 1);
}

void fn_80172718(C734Controller *e) {
    if (e->state == 0) {
        e->state++;
    }
}

void fn_80172730(C734Controller *e) {
}

void fn_80172734(C734Controller *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;

    switch (e->state) {
    case 0:
        if (U32AT(lbl_803381B0, 0x134) & 0x20000000) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->actor = fn_8009F3C4(-1, 0x6B707, 0xB4, 0, 0xFF, 3.14159274f, 0.0f, -300.0f, 3000.0f, 0x300201, 0xFF, 0);
            e->state = 0x64;
        } else if (player->position184.z <= 1230.0f) {
            fn_8018A344(1, 3);
            U32AT(lbl_803381B0, 0x134) |= 0x20000000;
            actor = fn_8009F3C4(-1, 0x6B707, 0xB4, 0, 0xFF, 3.14159274f, 0.0f, -300.0f, 3000.0f, 0x300201, 0xFF, 0);
            e->actor = actor;
            actor->flags8C &= ~4;
            fn_8012A1C0(0);
            fn_80129D10(1, 8);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 20, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        if (fn_8012A200(0) != 0 && fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0 && fn_8018AF60(e, 0) == 0) {
            fn_8012A0E4(0, 8);
            fn_8018AB50(actor, 0.0f, 1578.0f, 3.14159274f, 1);
            lbl_803381B0->flagsC5C |= 0x80000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_801729D8(C734Controller *e) {
    GameEntity *obj;

    switch (e->state) {
    case 0:
        if (fn_8009F7C4(0xB4) != 0) {
            fn_8018A344(3, 3);
            fn_8012A1C0(0);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            obj = fn_8009F844(0xB4);
            e->vectorB4 = ((ModelNode *)obj->value84)->position;
            e->phase = 0.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        fn_80191B0C(&e->phase, 15.0f, &e->vectorB4);
        if (fn_800E2A20(e->fade) != 0) {
            fn_800D75D4(11);
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x4000000, -1, 0xFF, 20, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if ((lbl_803381B0->flagsA70 & 0x400) && fn_800E2A20(e->fade) != 0) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (e->timer++ > 29) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0) {
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
            fn_8018A220(5, 4, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_80172BF8(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_802462EC, lbl_802462E4, 0);
}

void fn_80172C30(C734Controller *e) {
    fn_8018D1FC(e, 1, lbl_80246300, lbl_802462F8, 1);
}
