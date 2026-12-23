/* Stage script file: fn_80184250 .. fn_80185470 (0x80184250..0x801857CC). */
#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define PTRAT(p, o) (*(void **)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 sub;
    u8 sub92;
    u8 pad93[0x9C - 0x93];
    s16 timer;
    s16 timer9E;
    s16 timerA0;
    u16 flagsA2;
    f32 valueA4;
    f32 valueA8; /* frame counter the cutscene is keyed on */
    u8 padAC[0xB4 - 0xAC];
    f32 cameraB4[6]; /* a saved copy of the camera's target and position */
    u8 padCC[0xD8 - 0xCC];
    GameEntity *objs[11]; /* 0xD8; the last seven are the crowd */
    u8 pad104[0x118 - 0x104];
    GameEntity *slots118[3];
    u8 pad124[0x158 - 0x124];
    void *handle158;
    void *handle15C;
    void *handle160;
    void *handle164;
    u8 pad168[0x198 - 0x168];
    s32 fade;
} StageCtl;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 *actors0; /* 0xFA8-byte entries, count at 0x34 */
    u8 pad4[0x34 - 0x4];
    u32 count34;
    u8 pad38[0xF1 - 0x38];
    u8 difficultyF1;
    u8 padF2[0x13C - 0xF2];
    u32 flags13C;
    u8 pad140[0x158 - 0x140];
    u8 value158;
    u8 value159;
    u8 pad15A[0x160 - 0x15A];
    s8 value160;
    u8 pad161[0x74E - 0x161];
    u8 flags74E[7];
    u8 pad755[0x784 - 0x755];
    u8 value784;
    u8 value785;
    u8 value786;
    u8 value787;
    u8 pad788[0xC97 - 0x788];
    u8 valueC97;
    u8 padC98[0x1AF4 - 0xC98];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B28 - 0x1B0C];
    f32 value1B28;
    u8 pad1B2C[0x52478 - 0x1B2C];
    f32 value52478;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

typedef struct {
    u32 flags;
    f32 x;
    f32 y;
} Overlay8248;
extern Overlay8248 *lbl_80338248;

extern GameEntity lbl_802C6280;
extern u32 lbl_8026E958[];
extern u8 lbl_802490A4[];
extern u8 lbl_802490B0[];
extern u8 lbl_8024911C[];
extern u8 lbl_80249128[];
extern u8 lbl_80249134[];
extern u8 lbl_80249170[];
extern u8 lbl_8024917C[];
extern u8 lbl_80249188[];
extern u8 lbl_80249194[];
extern u8 lbl_802491AC[];
extern u8 lbl_802491C4[];
extern u8 lbl_802491DC[];
extern u8 lbl_80249200[];
extern u8 lbl_80249218[];
extern u8 lbl_80249254[];
extern u8 lbl_8024926C[];
extern u8 lbl_80249278[];
extern u8 lbl_80249284[];
extern u8 lbl_80249290[];
extern u8 lbl_802492C0[];
extern u8 lbl_802492CC[];
extern u8 lbl_802492E4[];

s32 fn_8018ADAC(void *e, int a);
s32 fn_8018AF60(void *e, int a);
void fn_8018A744(void *e, int a);
s32 fn_8019CF9C(void *e);
void fn_8018A344(s32, s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
s32 fn_800E348C(GameEntity *, s32, s32, s32, s32);
void fn_801920D0(s32, void *, s32);
s32 fn_8011825C(s32);
void fn_8000365C(s32);
void fn_800D8464(void *, s32 *);
void *fn_8011C894(s32);
void fn_801836C0(void *, s32);
s32 fn_80005378(s32, s32, f32);
u8 *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_8019CAC0(void *);
void fn_800C56C0(void);
void fn_80184040(void);
void fn_800E2A5C(s32);
void fn_800E4CEC(s32);
void fn_8018B500(s32, s32, s32);
#define VOICE(n) fn_8000365C(fn_8011825C(n))
#define LIPSYNC(who, n) fn_800D8464(who, (s32 *)fn_8011825C(n))
void fn_8012A368(s32);
void fn_800050EC(u8, u8, u8);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
int fn_800F47C8(int a, int b, int c, int d, f32 x, f32 y, int e, f32 z, int f, f32 w, u8 group);
void fn_800EA618(void *, GameEntity *, int);
u8 *fn_800C503C(s32, s32, s32, s32);
/* The anchor object an entity's value84 points at. */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} Anchor;
#define ANCHOR(e) (&((Anchor *)(e)->value84)->position)
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))
#define S16AT(p, o) (*(s16 *)((u8 *)(p) + (o)))
void *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8018A6A0(void *, s32, f32, f32, f32, f32, f32);
void *fn_800E6EAC(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, GameEntity *owner);
s32 fn_80192C20(s32);
s32 fn_80192AA0(s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_800C52FC(GameWorldObject *, u32, int, int, int, f32, f32, f32, f32);
extern u8 lbl_80249054[];
void fn_8012A1C0(s32 index);
s32 fn_8012A200(int a);
void fn_8012A0E4(s32 index, s32 id);
void fn_800FC5E0(s32);
s32 fn_80113124(void *);
void fn_8011B8BC(s32);
void fn_8019C444(void *o);
void fn_8019C5C0(void *o);
s32 fn_8019C7CC(void *o);
void fn_8019C964(void *o);
void fn_80192640(GameVec3 *, f32);
int fn_800A42C4(GameEntity *, u32, s32, s32, s32);
f32 fn_800EAC80(f32, f32, f32, f32);
void fn_8018B3E4(s32, s32, s32, s32);
s32 fn_80188E78(void *e, int a);
void fn_801894D8(int a);
void fn_8018AB50(void *o, f32 x, f32 y, f32 z, int a);
void fn_8009FEC0(s16, s16, s32);
s32 fn_8009F7C4(s32);
s32 fn_80129D10(s32, s32);
void fn_800D75D4(s32);
void fn_80191928(void *, s32, s32);
GameEntity *fn_8009F844(s32);
void fn_80185440(void);
s32 fn_80185454(void);

void fn_80184250(StageCtl *e) {
    GameVec3 pos;
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->objs[0];
    GameEntity *c;
    GameEntity *d = e->objs[3];
    GameEntity *f;
    GameRecord2C *record = lbl_803381B0->records18;
    GameWorldObject *spark;

    if (fn_8018ADAC(e, 0) != 0) {
        fn_8012A1C0(0);
    }
    switch (e->state) {
    case 0:
        a = fn_8009F3C4(-1, 0x6B707, 0xDA, 3, 3.14159274f, 0xFF, 0.0f, 0.0f, 3200.0f, 0x300201, 0xFF, 0);
        e->objs[0] = a;
        d = fn_8009F3C4(-1, 0x707, 0x85, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[3] = d;
        c = fn_8009F3C4(-1, 0x707, fn_80192AA0(0), fn_80192C20(0), 0.0f, 0xFF, 550.0f, 500.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[2] = c;
        f = (GameEntity *)fn_800F47C8(-1, 7, 0xEC, 0, 0.0f, 0.0f, 0xFF, 0.0f, 0x202, 0.0f, 0);
        e->objs[5] = f;
        fn_800EA618(&f->unk250, c, -1);
        f->flags8C |= 0x40;
        fn_800E348C(c, 4, 0, 1, 0);
        lbl_803381B0->flagsA80 |= 2;
        if (GAME_WORDS->flags13C & 0x2000) {
            fn_800E28FC(0x14000000, -1, 0, 20, 0);
            fn_8012A0E4(0, 0xF);
            e->state = 0x64;
            break;
        }
        GAME_WORDS->flags13C |= 0x2000;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x85, 3, 6);
        lbl_803381B0->flagsA70 &= ~0x80;
        lbl_803381B0->flagsA70 &= ~8;
        lbl_803381B0->flagsA70 |= 0x2000;
        fn_8018A6A0(player, 1, 0.0f, 2000.0f, -100.0f, 0.61f, 1.0f);
        player->flags17C &= ~0x1000000;
        player->flags17C |= 0x800000;
        player->flags17C &= ~0x600000;
        player->flags17C |= 0x100000;
        player->flags17C &= ~0x80000;
        player->flags8C &= ~4;
        fn_8018A6A0(a, 1, 0.0f, 200.0f, 100.0f, -1.92f, 1.0f);
        a->flags8C &= ~4;
        a->value9D2 = 1;
        fn_8018A6A0(d, 1, -5000.0f, 2000.0f, -100.0f, 0.0f, 10.0f);
        d->transform.rotation.x = 1.57079637f;
        d->transform.rotation.y = 1.57079637f;
        fn_800050EC(0, 0, 0);
        fn_80005078(0.0f, 2000.0f, -100.0f, -9.53f, 70.0f, 250.0f);
        record->value18 = 0.0f;
        fn_8012A0E4(0, 0xE);
        e->timer = 0;
        e->state = 0xA;
        break;
    case 0xA:
        d->transform.position.x += 50.0f;
        fn_800050EC(0, 0, 1);
        fn_80005078(ANCHOR(player)->x, ANCHOR(player)->y, ANCHOR(player)->z, -9.53f, 70.0f, 250.0f);
        if (d->transform.position.x > -1000.0f) {
            pos = player->transform.position;
            spark = fn_800C513C(0x22C, 0, &pos);
            if (spark != NULL) {
                fn_800C52FC(spark, 0x8000, 0xF0, 0x10, 0, 0.96f, 10.0f, 0.0f, 0.0f);
                spark->value226 = 6;
                spark->value22C = 0x40000;
            }
            player->transform.position.x = 0.0f;
            player->transform.position.y = 2000.0f;
            player->transform.position.z = -100.0f;
            player->transform.rotation.y = 0.61f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0xB:
        d->transform.position.x += 50.0f;
        if (e->timer++ > 30) {
            player->flags8C |= 4;
            fn_800F93A4(player, 6, 0, 0, 6);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0xC:
        d->transform.position.x += 50.0f;
        if (d->transform.position.x > 5000.0f) {
            d->flags8C &= ~4;
        }
        player->transform.position.y -= 20.0f;
        if (e->timer++ > 20) {
            fn_800050EC(0, 0, 1);
            fn_80005078(ANCHOR(player)->x, ANCHOR(player)->y, ANCHOR(player)->z, -9.53f, 70.0f, 250.0f);
            lbl_803381B0->value1BFC = 0.3f;
            lbl_803381B0->value1C00 = 0.3f;
        }
        if (player->transform.position.y <= 0.0f) {
            player->transform.position.y = 0.0f;
            fn_800F93A4(player, 1, 0, 0, 5);
            fn_80005378(2, 0xA, 10.0f);
            fn_80192640(&player->transform.position, 1.0f);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(-0.48f, 40.0f, 32.56f, 0.24f, 5.76f, 120.0f);
            record->value18 = -0.63f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0xD:
        if (e->timer++ > 60) {
            fn_800F93A4(player, 0, 0, 1, 60);
            a->flags8C |= 4;
            fn_800F93A4(a, 6, 0, 0xC0, 0);
            a->transform.position.x = 0.0f;
            a->transform.position.y = 100.0f;
            a->transform.position.z = 60.0f;
            a->transform.rotation.y = 0.61f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0xE:
        a->transform.position.y -= 20.0f;
        if (a->transform.position.y <= 0.0f) {
            a->transform.position.y = 0.0f;
            fn_80005378(2, 0xA, 10.0f);
            fn_80192640(&a->transform.position, 1.0f);
            fn_800F93A4(a, 1, 0, 0, 5);
            e->timer = 0;
            e->state = 0x14;
        }
        break;
    case 0x14:
        if (e->timer++ > 40) {
            fn_800F93A4(a, 1, 0, 0x80000000, 0);
            fn_800A42C4(a, 0x80000002, 0, 3, 60);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(20.0f, 20.0f, 95.0f, 0.11f, -2.54f, 140.0f);
            player->flags8C &= ~4;
            a->transform.position.y = a->transform.position.x = 0.0f;
            a->transform.position.z = 60.0f;
            a->transform.rotation.y = 1.0f;
            record->value18 = 3.14f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x15:
        a->transform.rotation.y += (-2.48f - 1.0f) / 120.0f; /* folded in float: 0xBCED9169, not the nearest float to -0.029 */
        if (a->transform.rotation.y <= -2.48) {
            a->transform.rotation.y = -2.48f;
        }
        fn_800050EC(0, 0, 1);
        GAME_WORDS->cameraPos1B00.y = GAME_WORDS->cameraTarget1AF4.y =
            fn_800EAC80(20.0f, 100.0f, (f32)e->timer, 120.0f);
        if (e->timer++ > 120) {
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
                game->flagsA98 |= 0x100;
            }
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x16:
        if (e->timer++ > 120) {
            lbl_803381B0->flagsA98 &= ~0x100;
            fn_800A42C4(a, 0x80000005, 0, 0, 5);
            a->flags17C &= ~0x1000000;
            a->flags17C |= 0x800000;
            a->flags17C &= ~0x400000;
            a->flags17C |= 0x200000;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x17:
        a->transform.rotation.y += -1.0f / 35.0f;
        if (a->transform.rotation.y <= -3.48) {
            a->transform.rotation.y = -3.48f;
        }
        if (e->timer++ > 35) {
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
                game->flagsA98 |= 0x500;
            }
            fn_800050EC(0, 0, 1);
            fn_80004FF8(20.0f, 80.0f, 95.0f, 0.11f, -2.54f, 180.0f);
            lbl_803381B0->value1BFC = 0.1f;
            lbl_803381B0->value1C00 = 0.1f;
            a->transform.rotation.y = -3.48f;
            fn_8018B3E4(0x488, 0x78, 0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x18:
        if (e->timer++ > 120) {
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_803381B0->flagsA98 &= ~0x400;
            a->flags8C &= ~4;
            player->flags8C |= 4;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(0.0f, 70.0f, -95.0f, 0.11f, -0.6f, 140.0f);
            record->value18 = -0.28f;
            player->transform.rotation.y = 0.0f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x19:
        if (e->timer++ > 30) {
            fn_800F93A4(player, 0x2E, 0, 0, 0xA);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x1A:
        if (e->timer++ > 60) {
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
                game->flagsA98 |= 0x500;
            }
            fn_800050EC(0, 0, 1);
            fn_80004FF8(0.0f, 70.0f, -95.0f, 0.11f, -0.6f, 180.0f);
            lbl_803381B0->value1BFC = 0.1f;
            lbl_803381B0->value1C00 = 0.1f;
            player->transform.rotation.y = -0.8f;
            fn_8018B3E4(0x489, 0x78, 0, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x1B:
        if (e->timer++ > 120) {
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_803381B0->flagsA98 &= ~0x400;
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8018AF60(e, 0) != 0) {
            break;
        }
        if (lbl_803381B0->flagsA70 & 4) {
            if (fn_8012A200(0) == 0) {
                break;
            }
            fn_8012A0E4(0, 0xF);
        }
        e->state = 0x6E;
    case 0x6E:
        fn_8018AB50(player, 0.0f, 2900.0f, 0.0f, 1);
        if (!(lbl_803381B0->flagsA70 & 0x8000)) {
            fn_8018AB50(a, 0.0f, 3100.0f, 3.14159274f, 1);
        }
        a->value9D2 = 0;
        a->flags17C &= ~0x800000;
        a->flags17C |= 0x1400000;
        a->flags17C &= ~0x200000;
        d->flags7A8 |= 0x80000000;
        fn_8012A0E4(0, 8);
        lbl_803381B0->flagsC5C |= 0x80000000;
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_80185120(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;

    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        e->state++;
    case 1:
        if (fn_80188E78(e, 6) != 0) {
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
    case 0x6E:
        fn_8019C7CC(e->objs[0]);
        fn_8019C7CC(e->objs[1]);
        fn_801894D8(1);
        fn_8018AB50(player, 0.0f, 3000.0f, 0.0f, 1);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_80185230(StageCtl *e) {
    switch (e->state) {
    case 0:
        if (fn_8009F7C4(6) != 0) {
            fn_8018A344(3, 3);
            fn_8009FEC0(6, 3, 6);
            fn_8012A1C0(0);
            fn_80129D10(1, 0xC);
            GAME_WORDS->value52478 = 0.2f;
            e->fade = fn_800E28FC(0x4000000, 0, -1, 0x3C, 0);
            e->timer = 0;
            e->state++;
        }
        break;
    case 1:
        GAME_WORDS->value52478 = 0.2f;
        if (fn_800E2A20(e->fade) != 0) {
            fn_800D75D4(0xB);
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x4000000, -1, 0xFF, 0x14, 0);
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
        if (e->timer++ > 0x1D) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8012A200(0) != 0 && fn_8018AF60(e, 4) == 0) {
            e->state++;
        }
        break;
    case 0x66:
        fn_80191928(e, 6, 4);
        break;
    }
}

void fn_80185440(void) {
    lbl_803381B0->flagsA90 &= ~0xF8000000;
}

s32 fn_80185454(void) {
    if (lbl_803381B0->flagsA90 & 0xF8000000) {
        return 1;
    }
    return 0;
}

#define SPAWN_HEIGHT(boss, h) fn_800F47C8(-1, 0x40007, 0x96, 0, 0.0f, 0.0f, 0xFF, 0.0f, 0x202, h, 0)

void fn_80185470(StageCtl *e) {
    f32 heightsA[4] = {2650.0f, 2900.0f, 3100.0f, 3350.0f};
    f32 heightsB[2] = {2900.0f, 2650.0f};
    f32 heightsC[2] = {3100.0f, 3350.0f};
    f32 step = lbl_803381B0->value52484;
    GameEntity *boss = fn_8009F844(6);

    if (e->state == 0 && (s32)lbl_803381B0->flagsA90 < 0) {
        e->state = 1;
    }
    if (e->state == 0 && (lbl_803381B0->flagsA90 & 0x40000000)) {
        e->state = 2;
    }
    if (e->state == 0 && (lbl_803381B0->flagsA90 & 0x20000000)) {
        e->state = 3;
    }
    switch (e->state) {
    case 0:
        e->valueA4 = 60.0f;
        if (boss != NULL && (boss->flagsA14 & 0x400)) {
            SPAWN_HEIGHT(boss, boss->position184.z);
            boss->flagsA14 &= ~0x400;
        }
        break;
    case 1:
        e->valueA4 -= step;
        if (e->valueA4 < 0.0f) {
            SPAWN_HEIGHT(boss, heightsA[e->sub]);
            e->valueA4 = 60.0f;
            if (++e->sub > 3) {
                e->valueA4 = 0.0f;
                e->state = 0;
                e->sub = 0;
                fn_80185440();
            }
        }
        break;
    case 2:
        e->valueA4 -= step;
        if (e->valueA4 < 0.0f) {
            SPAWN_HEIGHT(boss, heightsA[3 - e->sub]);
            e->valueA4 = 60.0f;
            if (++e->sub > 3) {
                e->valueA4 = 0.0f;
                e->state = 0;
                e->sub = 0;
                fn_80185440();
            }
        }
        break;
    case 3:
        e->valueA4 -= step;
        if (e->valueA4 < 0.0f) {
            SPAWN_HEIGHT(boss, heightsB[e->sub]);
            SPAWN_HEIGHT(boss, heightsC[e->sub]);
            e->valueA4 = 60.0f;
            if (++e->sub > 1) {
                e->valueA4 = 0.0f;
                e->state = 0;
                e->sub = 0;
                fn_80185440();
            }
        }
        break;
    }
}
