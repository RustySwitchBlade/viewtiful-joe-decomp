#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer, index;
    u8 padA0[4];
    f32 phase;
    f32 valueA8;
    f32 valueAC;
    u8 padB0[0xB4 - 0xB0];
    GameVec3 vectorB4;
    u8 padC0[0xD8 - 0xC0];
    GameEntity *actor;
    void *effect;
    u8 padE0[0x198 - 0xE0];
    s32 fade;
} StageCtl;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0x130];
    u32 flags130;
    u8 pad134[0x1AF8 - 0x134];
    f32 cameraTargetY1AF8;
    f32 cameraTargetZ1AFC;
    u8 pad1B00[0x1B0C - 0x1B00];
    f32 value1B0C;
    u8 pad1B10[0x1DFC - 0x1B10];
    f32 matrix1DFC[3][4];
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018AB50(void *o, f32 x, f32 y, f32 z, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
void fn_8012A1C0(s32 index);
s32 fn_8012A200(int a);
void fn_8012A0E4(s32 index, s32 id);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_8018A344(s32, s32);
void fn_8009FEC0(s16, s16, s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_8012A368(s32);
s32 fn_8011825C(s32);
void fn_800D8464(void *, s32 *);
void fn_8012A5D0(s32 index, f32);
s32 fn_8012A650(void);
void fn_801920D0(s32, s32, s32);
s32 fn_8012A4FC(s32, s32);
s32 fn_800D7A54(void *);
void fn_8012A548(s32, s32);
s32 fn_8012A584(s32, s32);
extern const u8 lbl_8024606C[];
extern const u8 lbl_80246078[];

typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} ModelNode;
void *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
s32 fn_80129D10(s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
s32 fn_8009F7C4(s32);
GameEntity *fn_8009F844(s32);
void fn_800D75D4(s32);
void fn_80191B0C(void *a, f32 c, void *b);
void fn_8018A220(s32, s32, s32, f32, f32, f32);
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

int fn_800EA708(GameEntity **entities, u32 flags, int limit);
void fn_8015E410(GameVec3 *);
s32 fn_8018A114(void *object, s32 index);
void fn_8015E5D8(GameEntity *);
void fn_8018E1F4(GameEntity *, s32);

typedef f32 Mtx[3][4];
void PSMTXRotRad(Mtx m, char axis, f32 rad);
void PSMTXMultVec(Mtx m, GameVec3 *src, GameVec3 *dst);
GameEntity *fn_800F49B4(s32);
f64 fn_801B5398(f32);
void fn_800E9730(s32 id, const GameVec3 *delta, int mode, u32 flags);
void fn_8018E65C(GameEntity *, s32, s32, s32);
void fn_8018D8C0(GameEntity *, s32);
typedef struct {
    u32 flags;
    f32 x;
    f32 y;
    u8 padC[0x10A - 0xC];
    s16 value10A;
} Overlay8248;
extern Overlay8248 *lbl_80338248;
#define S32AT(p, o) (*(s32 *)((u8 *)(p) + (o)))

void fn_8018D1FC(void *, s32, void *, void *, s32);
extern u8 lbl_80246498[];
extern u8 lbl_802464A0[];
extern u8 lbl_802464D8[];
extern u8 lbl_802464E0[];
extern u8 lbl_802464EC[];
extern u8 lbl_802464F4[];
extern u8 lbl_80246500[];
extern u8 lbl_80246508[];

void fn_8018A6A0(void *, s32, f32, f32, f32, f32, f32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_800D8528(void *, s32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
s32 fn_80005378(s32, s32, f32);
void fn_8018B3E4(s32, s32, s32, s32);
void fn_8018B500(s32, s32, s32);
s32 fn_801894D8(int a);
void fn_800A0094(s32, s32);
s32 fn_80192AA0(s32);
s32 fn_80192C20(s32);
void fn_800A4308(void *);
void fn_8000365C(s32);
void fn_800036B8(s32, f32);
void fn_800036DC(s32);
f32 fn_8018D474(s32, s32, f32, f32);
#define VOICE(n) fn_8000365C(fn_8011825C(n))
extern const u8 lbl_80246514[];
extern const u8 lbl_80246520[];
extern const u8 lbl_80246538[];
extern const u8 lbl_80246550[];
extern const u8 lbl_8024655C[];
extern const u8 lbl_80246568[];
extern const u8 lbl_8024658C[];
extern const u8 lbl_80246598[];
extern const u8 lbl_802465A4[];
extern const u8 lbl_802465E0[];
extern const u8 lbl_80246604[];
extern const u8 lbl_80246628[];

s32 fn_80188E78(void *e, int a);
s32 fn_8019C7CC(void *o);

void fn_80172C68(StageCtl *e) {
    GameVec3 pos;
    GameEntity *list[256];
    GameEntity *obj;
    GameVec3 *point;
    s32 left;
    s32 right;
    s32 count;
    s16 i;

    switch (e->state) {
    case 0:
        e->state++;
        break;
    case 1:
        if (lbl_803381B0->frameCount % (u32)(10.0f / lbl_803381B0->value52478) == 0) {
            pos.x = 600.0f;
            pos.y = -50.0f;
            pos.z = 1300.0f;
            fn_8015E410(&pos);
            pos.x = 1600.0f;
            pos.y = -50.0f;
            pos.z = 1300.0f;
            fn_8015E410(&pos);
        }
        right = 0;
        count = fn_800EA708(list, 0x20003, 0x80);
        left = 0;
        for (i = 0; i < count; i++) {
            obj = list[i];
            if (obj->state97 == 1 || obj->state97 == 3) {
                point = &obj->vector19C;
                if (fn_8018A114(point, 1) != 0) {
                    left = 1;
                }
                if (fn_8018A114(point, 2) != 0) {
                    right = 1;
                }
                if (fn_8018A114(point, 1) != 0 || fn_8018A114(point, 2) != 0) {
                    fn_8015E5D8(obj);
                    if (obj->state97 == 1) {
                        fn_8018E1F4(obj, 3);
                    }
                    if ((*(u32 *)&obj->state94 & 0xFF0000FF) == 0x04000003) {
                        fn_8018E1F4(obj, 3);
                    }
                    if ((*(u32 *)&obj->state94 & 0xFF0000FF) == 0xB5000003) {
                        fn_8018E1F4(obj, 3);
                    }
                }
            }
        }
        if (lbl_803381B0->frameCount % (u32)(3.0f / lbl_803381B0->value52478) == 0) {
            if (left) {
                pos.x = 600.0f;
                pos.y = -50.0f;
                pos.z = 1300.0f;
                fn_8015E410(&pos);
            }
            if (right) {
                pos.x = 1600.0f;
                pos.y = -50.0f;
                pos.z = 1300.0f;
                fn_8015E410(&pos);
            }
        }
        break;
    }
}

void fn_80172F5C(StageCtl *e) {
}

void fn_80172F60(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;

    switch (e->state) {
    case 0:
        if (U32AT(lbl_803381B0, 0x134) & 0x10000000) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            e->actor = fn_8009F3C4(-1, 0x6B707, 0xB5, 0, 0xFF, 3.14159274f, 0.0f, 500.0f, 1500.0f, 0x300201, 0xFF, 0);
            e->state = 0x64;
        } else if (player->position184.z <= -1362.0f || player->position184.z >= 1880.0f) {
            fn_8018A344(1, 3);
            fn_8009FEC0(0xA9, 4, 6);
            U32AT(lbl_803381B0, 0x134) |= 0x10000000;
            actor = fn_8009F3C4(-1, 0x6B707, 0xB5, 0, 0xFF, 3.14159274f, 0.0f, 500.0f, 1500.0f, 0x300201, 0xFF, 0);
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
            fn_8012A0E4(0, 9);
            fn_8018AB50(actor, 0.0f, 1900.0f, 3.14159274f, 1);
            lbl_803381B0->flagsC5C |= 0x80000000;
            fn_8018A744(e, 0);
            fn_8019CF9C(e);
        }
        break;
    }
}

void fn_80173228(StageCtl *e) {
    GameEntity *obj;
    s32 kind;

    switch (e->state) {
    case 0:
        if (fn_8009F7C4(4) != 0 || fn_8009F7C4(0xB5) != 0) {
            kind = 0xB5;
            if (fn_8009F7C4(4) != 0) {
                kind = 4;
            }
            fn_8018A344(3, 3);
            fn_8009FEC0(0xA9, 4, 6);
            fn_8012A1C0(0);
            e->fade = fn_800E28FC(0x4000000, 0, -1, 60, 0);
            fn_80129D10(1, 8);
            obj = fn_8009F844(kind);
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
            fn_8018A220(5, 5, 0, 0.0f, 0.0f, 0.0f);
        }
        break;
    }
}

void fn_80173480(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802464A0, lbl_80246498, 0);
}

void fn_801734B8(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802464E0, lbl_802464D8, 1);
}

/* The double-typed base is what reproduces the original schedule; with f32 the
 * address of delta is loaded one instruction early. */
static inline f32 bob(f32 degrees, f64 base) {
    return fn_801B5398(degrees * 3.14159274f / 180.0f) * 150.0 + base;
}

void fn_801734F0(StageCtl *e) {
    f32 step = lbl_803381B0->value52484;
    GameEntity *player = &lbl_802C6280;
    Mtx rot;
    GameVec3 delta;
    GameVec3 offsets[2] = {{0.0f, 150.0f, -600.0f}, {0.0f, 150.0f, 600.0f}};
    s32 kinds[2] = {0x71, 0x72};
    GameEntity *obj;
    f32 before;
    s16 i;

    switch (e->state) {
    case 0:
        e->state++;
        e->phase = 0.0f;
        e->valueA8 = 0.0f;
        e->valueAC = 0.0f;
        break;
    case 1:
        e->phase += step * 0.1f;
        if (e->phase >= 360.0f) {
            e->phase -= 360.0f;
        }
        PSMTXRotRad(rot, 'y', e->phase * 3.14159274f / 180.0f);
        before = e->valueA8;
        e->valueA8 += step;
        if (e->valueA8 >= 360.0f) {
            e->valueA8 -= 360.0f;
        }
        if ((lbl_803381B0->flagsA90 & 0x40000000) && before <= 180.0f && e->valueA8 > 180.0f) {
            e->valueA8 = 180.0f;
        }
        obj = fn_800F49B4(0x78);
        obj->transform.position.x = GAME_WORDS->matrix1DFC[0][3];
        obj->transform.position.y = GAME_WORDS->matrix1DFC[1][3];
        obj->transform.position.z = GAME_WORDS->matrix1DFC[2][3];
        obj->transform.rotation.y += 0.00872664619f;
        if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
            for (i = 0; i < 2; i++) {
                obj = fn_800F49B4(kinds[i]);
                PSMTXMultVec(rot, &offsets[i], &obj->transform.position);
                obj->transform.rotation.y = e->phase * 3.14159274f / 180.0f;
                obj->transform.position.y = bob(e->valueA8, e->valueAC);
                delta.x = 0.0f;
                delta.y = 0.0f;
                delta.z = 1.43719757f;
                fn_800E9730(S32AT(obj, 0x304), &delta, 1, 0);
            }
            lbl_803381B0->flagsA98 &= ~0x40000000;
            if (player->transform.position.y < 500.0f) {
                lbl_80338248->value10A = 0x40;
                lbl_803381B0->flagsA98 |= 0x40000000;
            }
            if (player->transform.position.y < 200.0f) {
                lbl_80338248->value10A = 0x80;
                lbl_803381B0->flagsA98 |= 0x40000000;
            }
            if ((lbl_803381B0->flagsAB0 & 0x80000000) || player->transform.position.y < 540.0f) {
                GAME_WORDS->cameraTargetY1AF8 = 100.0f;
                GAME_WORDS->value1B0C = -0.251646996f;
            } else {
                GAME_WORDS->cameraTargetY1AF8 = 200.0f;
                GAME_WORDS->value1B0C = 0.148352996f;
            }
        }
        break;
    }
}

void fn_80173850(StageCtl *e) {
    GameEntity *list[256];
    GameEntity *obj;
    s16 i;
    s32 count;

    if (!(lbl_803381B0->flagsA70 & 0x8000000)) {
        switch (e->state) {
        case 0:
            F32AT(lbl_803381B0, 0x52424) = 40.0f;
            e->state++;
            break;
        case 1:
            count = fn_800EA708(list, 0x22003, 0x20100080);
            for (i = 0; i < count; i++) {
                obj = list[i];
                if (obj->state97 == 1 || obj->state97 == 3) {
                    fn_8018E65C(obj, 3, -1, 1);
                    fn_8018D8C0(obj, -1);
                }
            }
            break;
        }
    }
}

void fn_80173934(StageCtl *e) {
}

void fn_80173938(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_802464F4, lbl_802464EC, 0);
}

void fn_80173970(StageCtl *e) {
    fn_8018D1FC(e, 1, lbl_80246508, lbl_80246500, 1);
}

void fn_801739A8(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *actor = e->actor;
    GameEntity *other = e->effect;
    GameRecord2C *record = lbl_803381B0->records18;
    Overlay8248 *overlay;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        actor = fn_8009F3C4(-1, 0x6B707, 5, 1, 0xFF, 3.14159274f, 0.0f, 550.0f, 2157.0f, 0x300201, 0, 0);
        e->actor = actor;
        other = fn_8009F3C4(-1, 0x747, fn_80192AA0(0), fn_80192C20(0), 0xFF, 0.0f, 18.0f, 0.0f, 30.0f, 0x202, 0xFF, 0);
        e->effect = other;
        if (U32AT(lbl_803381B0, 0x134) & 0x4000) {
            fn_800E28FC(0x14000000, 0xFF, 0, 20, 0);
            fn_801894D8(1);
            e->state = 0x6E;
            break;
        }
        U32AT(lbl_803381B0, 0x134) |= 0x4000;
        fn_8018A744(e, 0);
        fn_8018A344(1, 3);
        fn_800A0094(0x28D, 6);
        fn_8009FEC0(5, 3, 6);
        fn_8009FEC0(0x84, 3, 6);
        fn_8009FEC0(0xDE, 3, 6);
        fn_8009FEC0(0xDF, 3, 6);
        fn_8009FEC0(0x6D, 4, 6);
        fn_8009FEC0(0x6E, 4, 6);
        fn_8009FEC0(0x6F, 4, 6);
        fn_8009FEC0(0x70, 4, 6);
        fn_8009FEC0(0x71, 4, 6);
        fn_8009FEC0(0x72, 4, 6);
        fn_8009FEC0(0x78, 4, 6);
        fn_8009FEC0(0x79, 4, 6);
        lbl_803381B0->flagsA70 |= 0x2000;
        player->flags178 |= 0x2000000;
        fn_8018A6A0(player, 1, -699.75f, 2000.0f, -35.31f, 0.0f, 1.0f);
        player->flags7A8 &= ~0x20;
        fn_800F93A4(player, 6, 0, 0, 6);
        player->flags17C = ((((player->flags17C & ~0x1000000) | 0x800000) & ~0x600000) | 0x100000) & ~0x80000;
        player->value7EC = 34.0f;
        fn_8018A6A0(actor, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        actor->flags8C &= ~6;
        fn_800E348C(actor, 0x10, 0, 0x80, 0);
        fn_8018A6A0(other, 1, 18.0f, 0.0f, 30.0f, 0.0f, 1.0f);
        fn_800E348C(other, 2, 0, 0x80, 0);
        other->flags17C = ((other->flags17C & ~0x4000000) | 0x9000000) & ~0x800000;
        fn_8012A368(3);
        fn_800D8464(player, (s32 *)fn_8011825C(8));
        fn_800D8464(other, (s32 *)fn_8011825C(0x12));
        fn_800D8528(player, 5);
        fn_800D8528(other, 5);
        fn_800050EC(0, 0, 0);
        fn_80005078(player->transform.position.x, player->transform.position.y, player->transform.position.z, -1019.81f,
                    741.04f, -313.71f);
        record->value18 = -1.04719758f;
        e->timer = 0;
        e->state++;
        break;
    case 1:
        fn_800050EC(0, 0, 1);
        fn_80005078(player->transform.position.x, player->transform.position.y, player->transform.position.z, -1019.81f,
                    741.04f, -313.71f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 0.2f;
        if (player->transform.position.y <= player->referenceY) {
            fn_800F93A4(player, 1, 0, 0, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 2:
        if (e->timer++ > 35) {
            fn_800F93A4(player, 0x74, 0, 1, 30);
            e->timer = 0;
            e->state++;
        }
        break;
    case 3:
        if (e->timer++ > 30) {
            e->phase = -0.69f;
            e->valueA8 = 6.14f;
            e->valueAC = 990.0f;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-807.75f, 640.0f, 0.68f, e->phase, e->valueA8, e->valueAC);
            player->flags7A8 |= 0x20;
            player->transform.position.y += 8.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 4:
        e->phase = fn_8018D474(e->timer, 180, 0.22f, -0.69f);
        e->valueA8 = fn_8018D474(e->timer, 180, 11.1f, 6.14f);
        e->valueAC = fn_8018D474(e->timer, 180, 130.0f, 990.0f);
        fn_800050EC(0, 0, 1);
        fn_80004FF8(-807.75f, 640.0f, 0.68f, e->phase, e->valueA8, e->valueAC);
        if (e->timer++ > 180) {
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        if (e->timer++ > 0) {
            fn_8012A5D0(2, 1.292f);
            fn_801920D0(1, (s32)lbl_80246514, 0);
            fn_800A4308(player);
            fn_800F93A4(player, 0x9A, 0, 0x801, 30);
            record->value18 = -1.04719758f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x15:
        if (e->timer++ > 59) {
            fn_800F93A4(player, 0x9B, 0, 0, 0);
            e->state++;
        }
        break;
    case 0x16:
        if (e->timer++ > 99) {
            VOICE(0x1E);
            fn_800036B8(1, 1.0f);
            fn_800036DC(0x96);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x17:
        if (e->timer++ > 179 && fn_8012A650() != 0) {
            fn_8012A5D0(3, 4.609f);
            fn_801920D0(2, (s32)lbl_80246520, 0);
            fn_800F93A4(player, 0x9C, 0, 0, 0);
            VOICE(0x20);
            record->value18 = 1.22f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x18:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(4, 7.469f);
            fn_801920D0(2, (s32)lbl_80246538, 0);
            fn_800E348C(other, 2, 0, 0, 0);
            VOICE(0x22);
            record->value18 = -1.1f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x19:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(5, 2.409f);
            fn_801920D0(1, (s32)lbl_80246550, 0);
            fn_800F93A4(player, 0x9D, 0, 0, 0);
            VOICE(0x24);
            record->value18 = 1.22f;
            e->timer = 0;
            e->state = 0x3C;
        }
        break;
    case 0x3C:
        if (fn_8012A650() != 0) {
            actor->flags8C |= 6;
            fn_800E348C(actor, 0x10, 0, 0, 0);
            fn_800F93A4(player, 0x9E, 0, 0, 0);
            VOICE(0x26);
            record->value18 = -1.04719758f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x3D:
        e->timer++;
        if (e->timer == 20) {
            fn_80005378(2, 20, 50.0f);
        }
        if (!(player->flags174 & 0x20000)) {
            fn_8012A5D0(6, 2.574f);
            fn_800E348C(actor, 0x11, 0, 0, 0);
            VOICE(0x28);
            record->value18 = -3.23f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x3E:
        if (e->timer++ > 30) {
            overlay = lbl_80338248;
            overlay->flags |= 1;
            overlay->x = lbl_803381B0->viewportWidth >> 1;
            overlay->y = lbl_803381B0->viewportHeight >> 1;
            lbl_803381B0->flagsA98 |= 0x100;
            fn_8018B3E4(0x485, 0xFA, 0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x3F:
        if (e->timer++ > 220 && fn_8012A650() != 0) {
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_803381B0->flagsA98 &= ~0x80000000;
            fn_8012A5D0(0x1A, 3.824f);
            fn_801920D0(1, (s32)lbl_8024655C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x40:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(7, 14.631f);
            fn_801920D0(3, (s32)lbl_80246568, 0);
            fn_800F93A4(player, 0x9F, 5, 0, 0);
            VOICE(0x2C);
            record->value18 = 0.66f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x41:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(8, 1.6f);
            fn_801920D0(1, (s32)lbl_8024658C, 0);
            fn_800E348C(other, 3, 0, 0, 0);
            VOICE(0x2E);
            record->value18 = -1.1f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x42:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(9, 1.8f);
            fn_801920D0(1, (s32)lbl_80246598, 0);
            fn_800F93A4(player, 0xA0, 0, 0, 0);
            VOICE(0x30);
            record->value18 = -0.49f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x43:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(10, 18.88f);
            fn_801920D0(5, (s32)lbl_802465A4, 0);
            fn_800E348C(actor, 0x12, 0, 0, 0);
            VOICE(0x32);
            record->value18 = -3.23f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x44:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(11, 10.026f);
            fn_801920D0(3, (s32)lbl_802465E0, 0);
            fn_800F93A4(player, 0xA1, 0, 0, 0);
            VOICE(0x34);
            record->value18 = 0.66f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x45:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(12, 12.93f);
            fn_801920D0(3, (s32)lbl_80246604, 0);
            fn_800E348C(actor, 0x13, 0, 0, 0);
            VOICE(0x36);
            record->value18 = -3.23f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x46:
        if (fn_8012A650() != 0) {
            fn_8012A5D0(13, 6.16f);
            fn_801920D0(2, (s32)lbl_80246628, 0);
            fn_800F93A4(player, 0xA2, 5, 0, 0);
            VOICE(0x38);
            record->value18 = 0.66f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x47:
        if (fn_8012A650() != 0) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        fn_8012A1C0(0);
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) == 0 || fn_8018AF60(e, 0) != 0) {
            break;
        }
        fn_8018B500(0xDF, 3, 1);
        e->state = 0x6E;
        /* fall through */
    case 0x6E:
        fn_8012A0E4(0, 2);
        fn_8018AB50(player, 550.0f, 1587.0f, 0.0f, 1);
        fn_8018AB50(actor, 550.0f, 2157.0f, 3.14159274f, 1);
        other->flags8C |= 6;
        fn_800A4308(other);
        fn_800E348C(other, 2, 0, 0x80, 0);
        other->transform.position.x = 18.0f;
        other->transform.position.y = 0.0f;
        other->transform.position.z = 30.0f;
        other->flags17C = ((other->flags17C & ~0x4000000) | 0x9000000) & ~0x800000;
        lbl_803381B0->flagsC5C |= 0x80000000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_80174944(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        e->state++;
        /* fall through */
    case 1:
        if (fn_80188E78(e, 5) != 0) {
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8018AF60(e, 4) != 0) {
            break;
        }
        e->state = 0x6E;
        /* fall through */
    case 0x6E:
        fn_8019C7CC(e->actor);
        fn_8019C7CC(e->effect);
        fn_801894D8(1);
        fn_8018AB50(player, 550.0f, 1587.0f, 0.0f, 1);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}
