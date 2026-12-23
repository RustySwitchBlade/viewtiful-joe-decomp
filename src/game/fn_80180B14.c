#include "game.h"

/*
 * A cutscene source file: the controller fn_80180B14, its per-frame helper
 * fn_80181C7C and their helpers up to fn_80184040. Its pool starts at
 * 0x8020C5F8 and a padding word ends it before 0x8020C8D0; fn_80180B14,
 * fn_80181C7C and fn_80183AD4 all read the vector initializer at 0x8020C5F8.
 * Times are frame counts; a few are written as seconds times 60 because only
 * that reproduces their bits.
 */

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
    u8 padF2[0x158 - 0xF2];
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
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
int fn_800F47C8(int a, int b, int c, int d, int e, f32 x, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *, GameEntity *, int);
u8 *fn_800C503C(s32, s32, s32, s32);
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
extern u8 lbl_80249308[];
void *memset();

void fn_80181C7C(StageCtl *e);
void fn_80182E2C(StageCtl *e);
void fn_80182FD4(void);
void fn_80183054(StageCtl *e);
void fn_801830F4(StageCtl *e);
void fn_801831A4(StageCtl *e);
void fn_801832C0(StageCtl *e);
void fn_801836C0(StageCtl *e, s32 show);
void *fn_80183794(f32 x, f32 y, f32 z, f32 scale);
void fn_80183830(StageCtl *e);
s32 fn_80183AD4(StageCtl *e, s32 next158, s32 next159);
void fn_80184040(void);

void fn_80180B14(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameRecord2C *record = lbl_803381B0->records18;
    GameEntity *boss = e->objs[0];
    GameEntity *girl = e->objs[2];
    GameEntity *third = e->objs[3];
    GameEntity *part = NULL;
    u32 i;

    e->valueA4 += 1.0f;
    e->valueA8 += 1.0f;
    fn_8018ADAC(e, 0);
    fn_80181C7C(e);
    switch (e->state) {
    case 0:
        e->state++;
    case 1:
        if (e->valueA8 > 448.56f) {
            fn_801920D0(1, lbl_802490A4, 0);
            LIPSYNC(boss, 8);
            VOICE(0x42);
            fn_800F93A4(boss, 0xCD, 0, 1, 0);
            e->state++;
        }
        break;
    case 2:
        if (e->valueA8 > 780.0f) {
            fn_801920D0(9, lbl_802490B0, 0);
            LIPSYNC(boss, 0xA);
            VOICE(0x44);
            e->state++;
        }
        break;
    case 3:
        if (e->valueA8 > 3697.8f) {
            fn_801920D0(1, lbl_8024911C, 0);
            LIPSYNC(girl, 0xE);
            e->state++;
        }
        break;
    case 4:
        if (e->valueA8 > 3786.0f) {
            fn_801920D0(1, lbl_80249128, 0);
            LIPSYNC(boss, 0x10);
            e->state++;
        }
        break;
    case 5:
        if (e->valueA8 > 67.83 * 60) {
            fn_801920D0(5, lbl_80249134, 0);
            LIPSYNC(girl, 0x14);
            VOICE(0x48);
            fn_800F93A4(boss, 0xD2, 0, 1, 0);
            fn_800E348C(girl, 0xB, 0, 1, 0);
            e->state++;
        }
        break;
    case 6:
        if (e->valueA8 > 5218.2f) {
            fn_801920D0(1, lbl_80249170, 0);
            LIPSYNC(boss, 0x16);
            fn_800F93A4(boss, 0xD3, 0, 0, 10);
            fn_800E348C(girl, 0xD, 0, 0, 10);
            e->state++;
        }
        break;
    case 7:
        if (e->valueA8 > 5643.0f) {
            fn_801920D0(1, lbl_8024917C, 0);
            LIPSYNC(player, 0xC);
            VOICE(0x50);
            fn_800F93A4(player, 0xE0, 0, 0, 0);
            player->transform.rotation.y = 1.04719758f;
            fn_800F93A4(boss, 0xE5, 0, 0, 10);
            fn_800E348C(girl, 0xE, 0, 0, 10);
            part = fn_8011C894(0x30);
            if (part != NULL) {
                part->flags8C &= ~4;
            }
            fn_801836C0(e, 0);
            e->state++;
        }
        break;
    case 8:
        if (e->valueA8 > 6171.0) {
            fn_801920D0(1, lbl_80249188, 0);
            LIPSYNC(player, 0x12);
            VOICE(0x54);
            fn_800F93A4(player, 0xE1, 0, 0, 0);
            player->transform.position.x = -90.0f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = -60.0f;
            player->transform.rotation.y = -1.22173059f;
            boss->transform.position.x = 30.0f;
            boss->transform.position.y = 0.0f;
            boss->transform.position.z = 20.0f;
            boss->transform.rotation.y = -1.39626348f;
            girl->flags8C &= ~6;
            e->state++;
        }
        break;
    case 9:
        if (e->valueA8 > 6456.0f) {
            fn_801920D0(2, lbl_80249194, 0);
            LIPSYNC(boss, 0x1C);
            e->state++;
        }
        break;
    case 10:
        if (e->valueA8 == 6539.0) {
            fn_800F93A4(boss, 0xE6, 0, 0, 0);
        }
        if (e->valueA8 > 6954.0f) {
            fn_801920D0(2, lbl_802491AC, 0);
            e->state++;
        }
        break;
    case 11:
        if (e->valueA8 > 7561.2) {
            fn_801920D0(2, lbl_802491C4, 0);
            LIPSYNC(player, 0x18);
            fn_800F93A4(player, 0xE2, 0, 0, 0);
            player->transform.position.x = 0.0f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = 0.0f;
            player->transform.rotation.y = 0.0f;
            girl->flags8C &= ~6;
            e->state++;
        }
        break;
    case 12:
        if (e->valueA8 > 131.7 * 60) {
            fn_801920D0(3, lbl_802491DC, 0);
            LIPSYNC(boss, 0x22);
            VOICE(0x5C);
            record->value18 = -0.61f;
            fn_800F93A4(player, 0xCA, 0, 1, 0);
            player->transform.position.x = -90.0f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = -60.0f;
            player->transform.rotation.y = -1.22173059f;
            fn_800F93A4(boss, 0xE8, 0, 1, 0);
            player->transform.rotation.y = 1.0f;
            e->state++;
        }
        break;
    case 13:
        if (e->valueA8 > 8631.6) {
            fn_801920D0(2, lbl_80249200, 0);
            LIPSYNC(player, 0x1E);
            fn_800F93A4(boss, 0xE7, 0, 1, 10);
            e->state++;
        }
        break;
    case 14:
        if (e->valueA8 > 9000.0f) {
            girl->flags8C |= 6;
            fn_801920D0(5, lbl_80249218, 0);
            LIPSYNC(boss, 0x28);
            VOICE(0x60);
            fn_800F93A4(player, 0xCA, 0, 1, 0);
            fn_800F93A4(boss, 0x101, 0, 0, 0);
            e->state++;
        }
        break;
    case 15:
        if (e->valueA8 > 10290.0f) {
            fn_801920D0(2, lbl_80249254, 0);
            LIPSYNC(player, 0x24);
            fn_800F93A4(player, 0xED, 0, 0, 0);
            VOICE(0x66);
            fn_800F93A4(boss, 0xE7, 0, 1, 0);
            player->transform.rotation.y = 0.0f;
            record->value18 = 0.16f;
            e->state++;
        }
        break;
    case 16:
        if (e->valueA8 > 10614.0f) {
            fn_801920D0(1, lbl_8024926C, 0);
            LIPSYNC(girl, 0x1A);
            fn_800E348C(girl, 0x10, 0, 0x80, 0);
            girl->transform.position.x = 40.0f;
            girl->transform.position.y = 0.0f;
            girl->transform.position.z = -120.0f;
            girl->transform.rotation.y = -0.52359879f;
            e->state++;
        }
        break;
    case 17:
        if (e->valueA8 > 10724.4f) {
            fn_801920D0(1, lbl_80249278, 0);
            LIPSYNC(girl, 0x20);
            e->state++;
        }
        break;
    case 18:
        if (e->valueA8 > 10980.0f) {
            fn_801920D0(1, lbl_80249284, 0);
            fn_800F93A4(boss, 0xFA, 0, 1, 0);
            fn_800F93A4(player, 0xEE, 0, 1, 0);
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_80338248->flags &= ~1;
            e->state++;
        }
        break;
    case 19:
        if (e->valueA8 > 184.13f * 60) {
            fn_801920D0(4, lbl_80249290, 0);
            LIPSYNC(girl, 0x26);
            e->state++;
            record->value18 = 2.02f;
            VOICE(0x6A);
            fn_800E348C(girl, 0x11, 0, 0, 0);
            fn_800F93A4(player, 0xCA, 0, 1, 0);
        }
        break;
    case 20:
        if (e->valueA8 > 12033.0f) {
            fn_801920D0(1, lbl_802492C0, 0);
            LIPSYNC(boss, 0x34);
            fn_800F93A4(boss, 0xF5, 0, 0, 10);
            e->state++;
        }
        break;
    case 21:
        if (e->valueA8 > 12666.6f) {
            fn_801920D0(2, lbl_802492CC, 0);
            LIPSYNC(player, 0x30);
            girl->flags8C &= ~6;
            VOICE(0x74);
            fn_800F93A4(player, 0xEF, 0, 0, 0);
            fn_800F93A4(boss, 0x103, 0, 0, 0);
            boss->transform.position.x = 0.0f;
            boss->transform.position.y = 0.0f;
            boss->transform.position.z = 20.0f;
            player->transform.rotation.y = 1.04719758f;
            girl->flags8C &= ~6;
            record->value18 = 2.44f;
            fn_80005378(3, 0x23, 8.0f);
            e->state++;
        }
        break;
    case 22:
        if (e->valueA8 == 12970.0f) {
            girl->flags8C &= ~6;
            third->flags8C |= 6;
            fn_800E348C(third, 0x15, 0, 0, 0);
            third->transform.position.x = 0.0f;
            third->transform.position.y = 0.0f;
            third->transform.position.z = -60.0f;
            third->transform.rotation.y = 1.57079637f;
        }
        if (e->valueA8 > 12992.4f) {
            fn_801920D0(3, lbl_802492E4, 0);
            LIPSYNC(third, 0x2C);
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                game->flagsA98 |= 0x100100;
                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
            }
            e->state++;
        }
        break;
    case 23:
        if (e->valueA8 > 13092.4f) {
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_80338248->flags &= ~1;
        }
        if (e->valueA8 > 13560.0f) {
            VOICE(0x76);
            fn_800F93A4(player, 0xF0, 0, 0, 0);
            LIPSYNC(player, 0x36);
            third->flags8C &= ~6;
            boss->transform.rotation.y = -1.39626348f;
            player->transform.rotation.y = 1.4f;
            e->state++;
        }
        break;
    case 24:
        if (e->valueA8 > 14080.0f) {
            GameVec3 pos = {256.0f, 224.0f, 0.0f};

            lbl_803381B0->flagsA98 &= ~0x100;
            e->handle158 = fn_800C5228(0x4C1, 0, &pos, 6);
            lbl_803381B0->flagsA70 |= 0x20;
            lbl_803381B0->flagsA98 |= 0x100000;
            e->state++;
        }
        break;
    case 25:
        if (e->valueA8 > 14237.0f) {
            lbl_803381B0->flagsA70 &= ~0x20;
            lbl_803381B0->flagsA98 &= ~0x100000;
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        if (fn_8018AF60(e, 0xC) == 0) {
            if (e->handle158 != NULL) {
                fn_8019CAC0(e->handle158);
            }
            if (e->handle15C != NULL) {
                fn_8019CAC0(e->handle15C);
            }
            if (e->handle160 != NULL) {
                fn_8019CAC0(e->handle160);
                e->handle160 = NULL;
            }
            if (e->handle164 != NULL) {
                fn_8019CAC0(e->handle164);
                e->handle164 = NULL;
            }
            for (i = 0; i < GAME_WORDS->count34; i++) {
                GameEntity *actor = (GameEntity *)(GAME_WORDS->actors0 + i * 0xFA8);

                if (actor->flags8C & 1) {
                    actor->flags8C &= ~2;
                }
            }
            fn_800C56C0();
            fn_80184040();
            fn_8018A744(e, 4);
            fn_8018A344(3, 3);
            e->state++;
        }
        break;
    case 0x65:
        fn_800E2A5C(e->fade);
        if (lbl_803381B0->unkD4.word & 4) {
            fn_800E4CEC(4);
        } else {
            fn_800E4CEC(5);
        }
        e->state++;
        break;
    case 0x66:
        if (lbl_803381B0->flagsA70 & 0x800000) {
            e->state = 0x6A;
            break;
        }
        {
            GameVec3 pos = {256.0f, 224.0f, 0.0f};
            s32 cleared = 0;
            s32 j;

            e->handle158 = fn_800C5228(0x3EC, 0, &pos, 0x12);
            for (j = 0; j < 7; j++) {
                if (GAME_WORDS->flags74E[j] == 0) {
                    cleared++;
                }
            }
            if (cleared == 7 && GAME_WORDS->difficultyF1 == 3) {
                e->handle15C = fn_800C5228(0x3EE, 0, &pos, 0x11);
            } else {
                e->handle15C = fn_800C5228(0x3ED, 0, &pos, 0x11);
            }
            U32AT(e->handle15C, 0x10C) = 0x1040500;
            e->state++;
        }
        break;
    case 0x67:
        if (lbl_8026E958[0] & 0x10) {
            if (U32AT(e->handle15C, 0xD0) & 0x1000) {
                U32AT(e->handle15C, 0xD0) &= ~0x1000;
            } else {
                U32AT(e->handle15C, 0xD0) |= 0x1000;
            }
        }
        if (lbl_8026E958[0] & 0x100) {
            F32AT(e->handle15C, 0xC4) = 0.86f;
            e->timer9E = 0;
            e->state++;
        }
        break;
    case 0x68:
        if (++e->timer9E > 59) {
            e->handle15C = NULL;
            e->state++;
        }
        break;
    case 0x69:
        if (lbl_803381B0->unkD4.word & 4) {
            fn_800E4CEC(7);
        } else {
            fn_800E4CEC(8);
        }
        e->state++;
        break;
    case 0x6A:
        if (e->handle158 != NULL) {
            fn_8019CAC0(e->handle158);
            e->handle158 = NULL;
        }
        if (lbl_803381B0->unkD4.word & 4) {
            fn_800E4CEC(2);
        } else {
            fn_800E4CEC(3);
        }
        e->state++;
        break;
    case 0x6B:
        lbl_803381B0->unkD4.word |= 4;
        if (GAME_WORDS->value160 == 0) {
            lbl_803381B0->unkD4.word |= 0x10000;
        } else if (GAME_WORDS->value160 == 6) {
            lbl_803381B0->unkD4.word |= 0x20000;
        } else if (GAME_WORDS->value160 == 7) {
            lbl_803381B0->unkD4.word |= 0x80000;
        } else if (GAME_WORDS->value160 == 8) {
            lbl_803381B0->unkD4.word |= 0x40000;
        }
        e->state = 0x6E;
        GAME_WORDS->value784 = 0;
        GAME_WORDS->value785 = 0;
        GAME_WORDS->value786 = 0;
        GAME_WORDS->value787 = 0;
        fn_8018B500(0x106, 3, 1);
    case 0x6E:
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
}

void fn_80181C7C(StageCtl *e) {
    GameVec3 pos = {256.0f, 224.0f, 0.0f};
    GameEntity *player = &lbl_802C6280;
    GameEntity *part = NULL;
    GameEntity *boss = e->objs[0];
    GameEntity *girl = e->objs[2];
    GameEntity *third = e->objs[3];
    GameRecord2C *record = lbl_803381B0->records18;
    GameEntity *effect;
    u8 *sprite;
    u8 *anim;

    if (e->state > 0x63) {
        return;
    }
    switch (e->sub) {
    case 0:
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA70 |= 0x2000;
        part = fn_8011C894(0xC);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0xD);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0xE);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0xF);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x10);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x11);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x20);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x21);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x22);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x23);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x24);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x25);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x26);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        part = fn_8011C894(0x27);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        fn_80182FD4();
        fn_80183054(e);
        fn_801830F4(e);
        fn_801831A4(e);
        fn_801832C0(e);
        lbl_803381B0->flagsA8C |= 0x2000000;
        part = fn_8011C894(0x30);
        if (part != NULL) {
            part->flags8C &= ~4;
        }
        e->sub++;
        break;
    case 1:
        VOICE(0x3E);
        fn_800F93A4(player, 0xCA, 0, 1, 0);
        fn_800F93A4(boss, 0xCC, 0, 1, 0);
        fn_800E348C(girl, 8, 0, 1, 0);
        fn_8012A368(3);
        player->flags178 |= 0x2000000;
        third->flags178 |= 0x2000000;
        boss->flags178 |= 0x4000000;
        e->valueA4 = 0.0f;
        e->valueA8 = 0.0f;
        e->timer = 0;
        e->sub++;
        break;
    case 2:
        if (e->timer == 10) {
            lbl_803381B0->flagsA80 |= 2;
            U8AT(e->objs[0]->handleB28, 0x90) = 6;
        }
        if (e->timer++ > 240) {
            VOICE(0x40);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 3:
        if (e->valueA4 > 1020.0f) {
            e->fade = fn_800E28FC(0x4000000, 0, -1, 0x80, 0);
            e->timer = 0;
            e->sub++;
        } else if (e->valueA4 == 810.0f) {
            fn_800050EC(0, 0, 1);
            e->cameraB4[0] = GAME_WORDS->cameraTarget1AF4.x;
            e->cameraB4[1] = GAME_WORDS->cameraTarget1AF4.y;
            e->cameraB4[2] = GAME_WORDS->cameraTarget1AF4.z;
            e->cameraB4[3] = GAME_WORDS->cameraPos1B00.x;
            e->cameraB4[4] = GAME_WORDS->cameraPos1B00.y;
            e->cameraB4[5] = GAME_WORDS->cameraPos1B00.z;
            fn_80005078(GAME_WORDS->cameraTarget1AF4.x, 500.45f, GAME_WORDS->cameraTarget1AF4.z,
                        GAME_WORDS->cameraPos1B00.x, GAME_WORDS->cameraPos1B00.y, GAME_WORDS->cameraPos1B00.z);
            GAME_WORDS->value1B28 = 40.0f;
            lbl_803381B0->value1BFC = 10.0f;
            lbl_803381B0->value1C00 = 10.0f;
        }
        break;
    case 4:
        if (fn_800E2A20(e->fade) != 0) {
            fn_80005078(e->cameraB4[0], e->cameraB4[1], e->cameraB4[2], e->cameraB4[3], e->cameraB4[4], e->cameraB4[5]);
            lbl_803381B0->value1BFC = 0.0f;
            lbl_803381B0->value1C00 = 0.0f;
            e->handle158 = fn_800C5228(0x4B7, 0, &pos, 6);
            e->handle15C = fn_800C5228(0x4BD, 0, &pos, 7);
            fn_800E2A5C(e->fade);
            e->fade = fn_800E28FC(0x14000000, -1, 0, 0x80, 0);
            lbl_803381B0->flagsA70 |= 0x20;
            lbl_803381B0->flagsA98 |= 0x80000;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 5:
        if (e->timer++ > 500) {
            e->handle158 = NULL;
            e->handle158 = fn_800C5228(0x4B8, 0, &pos, 8);
            e->timer = 0;
            e->sub++;
        } else if (e->timer > 240) {
            F32AT(e->handle158, 0xB4) -= 1.0f;
            U32AT(e->handle158, 0x10C) = 0x1040500;
        }
        break;
    case 6:
        if (e->timer++ > 450) {
            e->handle15C = NULL;
            e->handle15C = fn_800C5228(0x4B9, 0, &pos, 9);
            e->flagsA2 = 0;
            e->timer = 0;
            e->sub++;
        } else if (e->timer > 190) {
            F32AT(e->handle15C, 0xB4) -= 1.0f;
            U32AT(e->handle15C, 0x10C) = 0x1040500;
        }
        break;
    case 7:
        if (e->timer++ > 796) {
            e->handle158 = NULL;
            e->timer = 0;
            e->sub++;
        } else if (e->timer > 536) {
            F32AT(e->handle158, 0xB4) -= 1.0f;
            U32AT(e->handle158, 0x10C) = 0x1040500;
        }
        break;
    case 8:
        if (e->valueA4 > 3582.0f) {
            e->fade = fn_800E28FC(0x4000000, 0, -1, 0x40, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 9:
        if (fn_800E2A20(e->fade) != 0) {
            fn_8019CAC0(e->handle15C);
            e->handle15C = NULL;
            lbl_803381B0->flagsA70 &= ~0x20;
            lbl_803381B0->flagsA98 &= ~0x80000;
            fn_800E2A5C(e->fade);
            VOICE(0x46);
            e->fade = fn_800E28FC(0x4000000, -1, 0, 0x40, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 10:
        if (fn_800E2A20(e->fade) != 0) {
            fn_800E2A5C(e->fade);
            fn_800F93A4(player, 0xCA, 0, 1, 10);
            fn_800F93A4(boss, 0xCC, 0, 1, 10);
            fn_800E348C(girl, 9, 0, 0, 10);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 11:
        if (girl->flags174 & 0x10000) {
            fn_800F93A4(boss, 0xD0, 0, 1, 10);
            fn_800E348C(girl, 0xA, 0, 1, 10);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 12:
        if (boss->flags174 & 0x10000) {
            fn_800F93A4(boss, 0xD1, 0, 1, 10);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 13:
        if (e->valueA4 > 67.83 * 60 + 500) {
            VOICE(0x4A);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 14:
        if (e->valueA4 > 67.83 * 60 + 1018) {
            VOICE(0x4C);
            fn_800E348C(girl, 0xC, 0, 0, 0);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 15:
        if (e->valueA4 > 5219.2f && (boss->flags174 & 0x10000)) {
            VOICE(0x4E);
            part = fn_8011C894(0x30);
            if (part != NULL) {
                part->flags8C |= 4;
            }
            fn_801836C0(e, 1);
            e->timer = 0;
            e->sub++;
        }
        break;
    case 16:
        if (e->timer++ > 119) {
            fn_800F93A4(player, 0xCB, 0, 0, 0);
            player->transform.rotation.y = -0.174532935f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 17:
        if (e->valueA4 > 5662.0f) {
            if (boss->flags174 & 0x10000) {
                fn_800F93A4(boss, 0xD2, 0, 1, 10);
            }
            if (girl->flags174 & 0x10000) {
                fn_800E348C(girl, 0xA, 0, 1, 10);
            }
            if (e->valueA4 > 5931.0) {
                VOICE(0x52);
                LIPSYNC(boss, 0x3A);
                LIPSYNC(girl, 0x32);
                record->value18 = -0.47f;
                e->timer = 0;
                e->sub++;
            }
        }
        break;
    case 18:
        if (e->valueA4 >= 7381.2) {
            VOICE(0x5A);
            e->handle160 = fn_80183794(-575.93f, 249.38f, 2.24f, 1.57079637f);
            girl->flags8C &= ~6;
            record->value18 = 0.86f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 19:
        if (e->valueA4 >= 8352.0) {
            girl->flags8C |= 6;
            VOICE(0x5E);
            fn_800F93A4(boss, 0xE9, 0, 0, 0);
            record->value18 = 0.16f;
            e->sub++;
        }
        break;
    case 20:
        if (e->valueA4 > 9697.0f) {
            girl->flags8C &= ~6;
            VOICE(0x62);
            fn_800F93A4(player, 0xE4, 0, 1, 0);
            record->value18 = 0.98f;
            e->sub++;
        }
        break;
    case 21:
        if (e->valueA4 > 10069.0f) {
            VOICE(0x64);
            fn_800F93A4(boss, 0xF2, 0, 0, 0);
            record->value18 = 0.16f;
            e->sub++;
        }
        break;
    case 22:
        if (e->valueA4 > 10640.0f) {
            fn_800F93A4(boss, 0xF3, 0, 0, 0);
            e->sub++;
        }
        break;
    case 23:
        if (e->valueA4 == 10720.0f) {
            girl->flags8C |= 6;
            VOICE(0x68);
            boss->transform.position.x = 30.0f;
            boss->transform.position.y = 0.0f;
            boss->transform.position.z = 20.0f;
            boss->transform.rotation.y = -1.04719758f;
            player->transform.position.x = -90.0f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = -60.0f;
            player->transform.rotation.y = 1.83259583f;
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                game->flagsA98 |= 0x100;
                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
            }
            if (e->handle160 != NULL) {
                fn_8019CAC0(e->handle160);
                e->handle160 = NULL;
            }
            if (e->handle164 != NULL) {
                fn_8019CAC0(e->handle164);
                e->handle164 = NULL;
            }
        }
        if (e->valueA4 > 10724.0f) {
            girl->flagsD8 &= ~0x80;
            e->sub++;
        }
        break;
    case 24:
        if (e->valueA4 > 11346.6f) {
            fn_800E348C(girl, 0x12, 0, 0, 0);
            VOICE(0x6C);
            record->value18 = 0.47f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 25:
        if (e->valueA4 > 11726.6f) {
            boss->transform.position.x = 30.0f;
            boss->transform.position.y = 0.0f;
            boss->transform.position.z = 20.0f;
            boss->transform.rotation.y = -1.04719758f;
            fn_800E348C(girl, 0x13, 0, 0, 0);
            VOICE(0x6E);
            record->value18 = 2.18f;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 26:
        if (e->valueA4 > 12373.0f) {
            record->value18 = 0.0f;
            VOICE(0x70);
            fn_800E348C(girl, 0x14, 0, 0, 0);
            LIPSYNC(girl, 0x3C);
            effect = (GameEntity *)fn_800F47C8(-1, 0x40307, 0x8D, 1, 0xFF, 0.0f, girl->position184.x, 550.0f, girl->position184.z, 0x202, 0);
            if (effect != NULL) {
                fn_800EA618(&effect->unk250, girl, 6);
                sprite = fn_800C503C(0x12F, 0x2B, effect->value84, 0);
                e->handle15C = sprite;
                if (sprite != NULL) {
                    U8AT(sprite, 0xCA) = 1;
                    F32AT(sprite, 0x88) = 0.01f;
                    F32AT(sprite, 0x98) = 0.2f;
                    anim = sprite + 0x114;
                    S16AT(anim, 0x34) = 200;
                    S16AT(anim, 0x36) = 3;
                    S16AT(anim, 0x38) = 6;
                    PTRAT(anim, 0x3C) = effect;
                    PTRAT(anim, 0x40) = NULL;
                    U32AT(sprite, 0x10C) = 0x1040100;
                }
            }
            e->timer = 0;
            e->sub++;
        }
        break;
    case 27:
        fn_80183830(e);
        if (e->valueA8 > 12570.6f) {
            VOICE(0x72);
            fn_800E348C(girl, 0xF, 0, 0, 0);
            fn_800F93A4(player, 0xCA, 0, 1, 0);
            fn_800F93A4(boss, 0xE7, 0, 1, 0);
            lbl_803381B0->flagsA8C |= 0x8000;
            e->handle15C = NULL;
            fn_80005378(3, 90, 30.0f);
            lbl_803381B0->flagsA98 |= 0x400;
            e->sub++;
        }
        break;
    case 28:
        if (e->valueA8 == 12695.0f) {
            lbl_803381B0->flagsA98 &= ~0x400;
        }
        if (e->valueA8 > 14050.0f) {
            record->value18 = 3.89f;
            third->flags8C |= 6;
            player->transform.rotation.y = 1.04719758f;
            VOICE(0x56);
            player->transform.position.x = 0.0f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = 0.0f;
            boss->transform.position.x = 0.0f;
            boss->transform.position.y = 0.0f;
            boss->transform.position.z = 0.0f;
            third->transform.position.x = 0.0f;
            third->transform.position.y = 0.0f;
            third->transform.position.z = 0.0f;
            player->transform.rotation.x = 0.0f;
            player->transform.rotation.y = 0.0f;
            player->transform.rotation.z = 0.0f;
            boss->transform.rotation.x = 0.0f;
            boss->transform.rotation.y = 0.0f;
            boss->transform.rotation.z = 0.0f;
            third->transform.rotation.x = 0.0f;
            third->transform.rotation.y = 0.0f;
            third->transform.rotation.z = 0.0f;
            fn_800F93A4(player, 0xF1, 0, 0, 0);
            fn_800F93A4(boss, 0xF6, 0, 0, 0);
            fn_800E348C(third, 0x16, 0, 0, 0);
            player->flags17C &= ~0x800000;
            player->flags17C |= 0x400000;
            player->flags17C &= ~0x100000;
            player->flags17C |= 0x80000;
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                game->flagsA98 |= 0x100;
                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
            }
            third->flags8C |= 4;
            girl->flags8C &= ~4;
            e->timer = 0;
            e->sub++;
        }
        break;
    case 29:
        break;
    }
    fn_80182E2C(e);
}

void fn_80182E2C(StageCtl *e) {
    GameEntity *player = &lbl_802C6280;
    GameEntity *boss = e->objs[0];
    GameEntity *girl = e->objs[2];
    GameEntity *third = e->objs[3];

    if (e->valueA8 == 6860.0f) {
        fn_800F93A4(player, 0xCA, 0, 1, 0);
        fn_800F93A4(boss, 0xE7, 0, 1, 0);
        girl->flags8C |= 6;
        girl->transform.position.x = 40.0f;
        girl->transform.position.y = 0.0f;
        girl->transform.position.z = -70.0f;
        girl->transform.rotation.y = -1.57079637f;
        fn_800E348C(girl, 0xF, 0, 1, 0);
        VOICE(0x58);
    }
    if (e->valueA8 == 6890.0f) {
        e->handle164 = fn_80183794(480.84f, 272.69f, -8.04f, -1.57079637f);
    }
    if (e->valueA8 == 8598.0f) {
        fn_800F93A4(player, 0xE3, 0, 0, 0);
    }
    if (e->valueA8 == 13580.0f) {
        fn_801920D0(4, lbl_80249308, 0);
        LIPSYNC(third, 0x38);
    }
    if (e->valueA8 == 13880.0f) {
        player->flags17C &= ~0x800000;
        player->flags17C |= 0x400000;
    }
}

void fn_80182FD4(void) {
    GameEntity *player = &lbl_802C6280;

    fn_8018A6A0(player, 1, -90.0f, 0.0f, -60.0f, 1.04719758f, 1.0f);
    player->flags17C &= ~0x1000000;
    player->flags17C |= 0x800000;
    player->flags17C &= ~0x600000;
    player->flags17C |= 0x100000;
    player->flags17C &= ~0x80000;
    player->flags17C &= ~0x1F800;
}

void fn_80183054(StageCtl *e) {
    GameEntity *obj;

    obj = fn_8009F3C4(-1, 0x707, 6, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[0] = obj;
    fn_8018A6A0(obj, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    obj->flags17C &= ~0x1000000;
    obj->flags17C |= 0x800000;
    obj->flags17C &= ~0x400000;
    obj->flags17C |= 0x200000;
}

void fn_801830F4(StageCtl *e) {
    GameEntity *obj;

    obj = fn_8009F3C4(-1, 0x707, fn_80192AA0(0), fn_80192C20(0), 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[2] = obj;
    fn_8018A6A0(obj, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    obj->flags17C &= ~0x4000000;
    obj->flags17C |= 0x9000000;
    obj->flags17C &= ~0x800000;
}

void fn_801831A4(StageCtl *e) {
    GameEntity *obj;
    s32 kind;
    s32 part;
    s32 rank = fn_80192C20(1);

    if (rank == 0) {
        kind = 0xE8;
        part = 6;
    } else if (rank == 1) {
        kind = 0xE6;
        part = 6;
    } else {
        kind = 0xE7;
        part = 8;
    }
    obj = fn_8009F3C4(-1, 0x707, kind, fn_80192C20(1), 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[3] = obj;
    fn_8018A6A0(obj, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    obj->flags17C &= ~0xC00000;
    obj->flags17C |= 0x1200000;
    obj->flags17C &= ~0x1FF800;
    if (obj != NULL) {
        fn_800E6EAC(-1, 7, part, 0, 0, 0.0f, 0.0f, 0.0f, 0.0f, obj);
    }
    obj->flags8C &= ~4;
}

void fn_801832C0(StageCtl *e) {
    GameEntity *a;
    GameEntity *b;
    GameEntity *c;
    GameEntity *d;
    GameEntity *f;
    GameEntity *g;
    GameEntity *h;

    a = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[4] = a;
    fn_8018A6A0(a, 1, -400.0f, 0.0f, 0.0f, 0.0f, 1.0f);
    fn_800F93A4(a, 0xEA, 0, 1, 0);
    a->flags8C &= ~4;
    b = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[5] = b;
    fn_8018A6A0(b, 1, -400.0f, 0.0f, -110.0f, 0.0f, 1.0f);
    fn_800F93A4(b, 0xEB, 0, 1, 0);
    b->flags8C &= ~4;
    c = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[6] = c;
    fn_8018A6A0(c, 1, -400.0f, 0.0f, 120.0f, 0.0f, 1.0f);
    fn_800F93A4(c, 0xEC, 4, 1, 0);
    c->flags8C &= ~4;
    d = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[7] = d;
    fn_8018A6A0(d, 1, -367.0f, 25.0f, -60.0f, 0.0f, 1.0f);
    fn_800F93A4(d, 0xEC, 0, 0x101, 0);
    d->tableE4 = lbl_80249054;
    d->value78 = 0.7f;
    d->value7C = 0.7f;
    d->scale80 = 0.7f;
    d->flags8C &= ~4;
    f = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[8] = f;
    fn_8018A6A0(f, 1, -377.0f, 25.0f, 86.0f, 0.0f, 1.0f);
    fn_800F93A4(f, 0xEA, 0xE, 0x101, 0);
    f->tableE4 = lbl_80249054;
    f->value78 = 0.7f;
    f->value7C = 0.7f;
    f->scale80 = 0.7f;
    f->flags8C &= ~4;
    g = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[9] = g;
    fn_8018A6A0(g, 1, -450.0f, 10.0f, 27.0f, 0.0f, 1.0f);
    fn_800F93A4(g, 0xEC, 0x1E, 0x101, 0);
    g->flags8C &= ~4;
    h = fn_8009F3C4(-1, 0x707, 0xE0, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
    e->objs[10] = h;
    fn_8018A6A0(h, 1, -450.0f, 10.0f, -52.0f, 0.0f, 1.0f);
    fn_800F93A4(h, 0xEA, 0x14, 0x101, 0);
    h->tableE4 = lbl_80249054;
    h->flags8C &= ~4;
}

void fn_801836C0(StageCtl *e, s32 show) {
    GameEntity *a = e->objs[4];
    GameEntity *b = e->objs[5];
    GameEntity *c = e->objs[6];
    GameEntity *d = e->objs[7];
    GameEntity *f = e->objs[8];
    GameEntity *g = e->objs[9];
    GameEntity *h = e->objs[10];

    if (show == 1) {
        a->flags8C |= 4;
        b->flags8C |= 4;
        c->flags8C |= 4;
        d->flags8C |= 4;
        f->flags8C |= 4;
        g->flags8C |= 4;
        h->flags8C |= 4;
        return;
    }
    a->flags8C &= ~4;
    b->flags8C &= ~4;
    c->flags8C &= ~4;
    d->flags8C &= ~4;
    f->flags8C &= ~4;
    g->flags8C &= ~4;
    h->flags8C &= ~4;
}

void *fn_80183794(f32 x, f32 y, f32 z, f32 scale) {
    GameVec3 pos;
    GameWorldObject *obj;

    pos.x = x;
    pos.y = y;
    pos.z = z;
    obj = fn_800C513C(0x3EA, 0x22, &pos);
    F32AT(obj, 0x78) = scale;
    U8AT(obj, 0xCA) = 0;
    U32AT(obj, 0xD0) |= 0x80;
    fn_800C52FC(obj, 0, 0xFE, 8, 0, 1.0f, 2.0f, 0.0f, 0.0f);
    return obj;
}

void fn_800E9668(GameEntity *, GameVec3 *);

void fn_80183830(StageCtl *e) {
    GameEntity *obj;

    switch (e->sub92) {
    case 0:
        e->timerA0 = 0;
        e->sub92++;
    case 1:
        if (++e->timerA0 > 119) {
            obj = fn_8009F3C4(-1, 0x707, 0xDB, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
            e->slots118[0] = obj;
            fn_8018A6A0(obj, 1, 194.45f, 927.22f, -1174.69f, 0.8f, 1.0f);
            F32AT(obj, 0x270) = 20.0f;
            obj->transform.rotation.x = 0.6f;
            obj->transform.rotation.y = 1.3f;
            obj->transform.rotation.z = 0.0f;
            obj = fn_8009F3C4(-1, 0x707, 0xDB, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
            e->slots118[1] = obj;
            fn_8018A6A0(obj, 1, 132.64f, 617.22f, -1207.55f, 0.5f, 1.0f);
            F32AT(obj, 0x270) = 30.0f;
            obj->transform.rotation.x = 0.6f;
            obj->transform.rotation.y = 1.3f;
            obj->transform.rotation.z = 0.0f;
            obj = fn_8009F3C4(-1, 0x707, 0xDB, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
            e->slots118[2] = obj;
            fn_8018A6A0(obj, 1, 185.62f, 347.22f, -1179.38f, 0.7f, 1.0f);
            F32AT(obj, 0x270) = 40.0f;
            obj->transform.rotation.x = 0.6f;
            obj->transform.rotation.y = 1.3f;
            obj->transform.rotation.z = 0.0f;
            e->timerA0 = 0;
            e->sub92++;
        }
        break;
    case 2:
        obj = e->slots118[0];
        fn_800E9668(obj, &obj->offset268);
        obj = e->slots118[1];
        fn_800E9668(obj, &obj->offset268);
        obj = e->slots118[2];
        fn_800E9668(obj, &obj->offset268);
        break;
    }
}

void fn_80183AA4(void) {
    fn_80183AD4(*(StageCtl **)((u8 *)lbl_803381B0 + 0x20), 0, 4);
}

s32 fn_80183AD4(StageCtl *e, s32 next158, s32 next159) {
    GameRecord2C *record = lbl_803381B0->records18;
    GameVec3 pos = {256.0f, 224.0f, 0.0f};

    switch (e->sub92) {
    case 0:
        e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 1, 0);
        lbl_803381B0->flagsA8C |= 0x8000000;
        record->value18 = 0.0f;
        e->sub92++;
        break;
    case 1:
        if (fn_800E2A20(e->fade) != 0) {
            lbl_803381B0->flagsA80 |= 0x2CF8040;
            e->sub92++;
        }
        break;
    case 2:
        fn_800E2A5C(e->fade);
        fn_8018A344(3, 3);
        lbl_803381B0->flagsA70 &= ~0x80;
        lbl_803381B0->flagsA70 &= ~8;
        fn_800FC5E0(0);
        fn_8019CAC0(e->handle158);
        fn_8012A1C0(0);
        e->sub92++;
        break;
    case 3:
        if (fn_8012A200(0) != 0) {
            e->sub92++;
        }
        break;
    case 4:
        if (fn_80113124(e) != 0) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x40, 0);
            e->sub92++;
        }
        break;
    case 5:
        if (fn_8012A200(0) == 0) {
            return 0;
        }
        if (fn_800E2A20(e->fade) != 0) {
            fn_8011B8BC(0);
            fn_8011B8BC(0x22);
            e->sub92++;
        }
        break;
    case 6:
        e->flagsA2 = 0;
        switch ((s8)GAME_WORDS->difficultyF1) {
        case 0:
            e->sub92 = 10;
            break;
        case 1:
            if (!(lbl_803381B0->unkD4.word & 1)) {
                e->flagsA2 = 1;
                lbl_803381B0->unkD4.word |= 1;
            }
            if (!(lbl_803381B0->unkD4.word & 0x100)) {
                e->flagsA2 |= 0x10;
                lbl_803381B0->unkD4.word |= 0x100;
            }
            break;
        case 2:
            if (!(lbl_803381B0->unkD4.word & 2)) {
                e->flagsA2 = 2;
                lbl_803381B0->unkD4.word |= 2;
            }
            if (!(lbl_803381B0->unkD4.word & 0x200)) {
                e->flagsA2 |= 0x20;
                lbl_803381B0->unkD4.word |= 0x200;
            }
            break;
        case 3:
            if (!(lbl_803381B0->unkD4.word & 0x400)) {
                e->flagsA2 = 0x40;
                lbl_803381B0->unkD4.word |= 0x400;
            }
            break;
        }
        if (e->flagsA2 & 0xF) {
            e->sub92 = 7;
        } else if (e->flagsA2 & 0xF0) {
            e->sub92 = 11;
        } else {
            e->sub92 = 14;
        }
        break;
    case 7:
        e->handle158 = fn_800C5228(0x334, 0, &pos, 7);
        if (e->flagsA2 & 1) {
            e->handle15C = fn_800C5228(0x3A4, 0, &pos, 6);
        } else if (e->flagsA2 & 2) {
            e->handle15C = fn_800C5228(0x3A5, 0, &pos, 6);
        }
        fn_8012A0E4(0, 0xC);
        e->sub92++;
        break;
    case 8:
        fn_800E2A5C(e->fade);
        e->sub92++;
        break;
    case 9:
        if (lbl_8026E958[0] & 0x100) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x40, 0);
            e->sub92++;
        }
        break;
    case 10:
        if (fn_800E2A20(e->fade) != 0) {
            fn_8019CAC0(e->handle158);
            fn_8019CAC0(e->handle15C);
            e->handle158 = NULL;
            e->handle15C = NULL;
            e->sub92++;
        }
        break;
    case 11:
        if (e->flagsA2 & 0x40) {
            e->handle158 = fn_800C5228(0x4C0, 0, &pos, 6);
        } else if (e->flagsA2 & 0x20) {
            e->handle158 = fn_800C5228(0x4BF, 0, &pos, 6);
        } else if (e->flagsA2 & 0x10) {
            e->handle158 = fn_800C5228(0x4BE, 0, &pos, 6);
        }
        if ((e->flagsA2 & 0xF0) && !(e->flagsA2 & 0xF)) {
            fn_8012A0E4(0, 0xC);
        }
        e->sub92++;
        break;
    case 12:
        fn_800E2A5C(e->fade);
        e->sub92++;
        break;
    case 13:
        if (lbl_8026E958[0] & 0x100) {
            e->fade = fn_800E28FC(0x4000000, 0, 0xFF, 0x40, 0);
            e->sub92++;
        }
        break;
    case 14:
        if (fn_800E2A20(e->fade) != 0) {
            fn_8019CAC0(e->handle158);
            e->handle158 = NULL;
            e->sub92++;
        }
        break;
    case 15:
        GAME_WORDS->valueC97 = 1;
        GAME_WORDS->value158 = next158;
        GAME_WORDS->value159 = next159;
        memset((u8 *)lbl_803381B0 + 0x104, 0, 0x40);
        fn_8019CF9C(e);
        return 1;
    }
    return 0;
}

typedef struct {
    u8 pad[0xFA8];
} ActorFA8;
typedef struct {
    u8 pad[0x1270];
} Actor1270;
typedef struct {
    u8 pad[0xA88];
} ActorA88;
typedef struct {
    u8 pad[0x7C8];
} Prop7C8;
typedef struct {
    ActorFA8 *actors0;
    Actor1270 *actors4;
    ActorA88 *actors8;
    Prop7C8 *propsC;
    GameWorldObject *objects10;
    u8 pad14[0x34 - 0x14];
    u32 count34;
    u32 count38;
    u32 count3C;
    u32 count40;
    u32 count44;
} GameLists;
#define GAME_LISTS ((GameLists *)lbl_803381B0)

void fn_80184040(void) {
    ActorFA8 *a;
    Actor1270 *b;
    ActorA88 *c;
    Prop7C8 *d;
    GameWorldObject *o;

    for (a = GAME_LISTS->actors0; a < GAME_LISTS->actors0 + GAME_LISTS->count34; a++) {
        fn_8019C444(a);
    }
    for (b = GAME_LISTS->actors4; b < GAME_LISTS->actors4 + GAME_LISTS->count38; b++) {
        fn_8019C5C0(b);
    }
    for (c = GAME_LISTS->actors8; c < GAME_LISTS->actors8 + GAME_LISTS->count3C; c++) {
        fn_8019C7CC(c);
    }
    for (d = GAME_LISTS->propsC; d < GAME_LISTS->propsC + GAME_LISTS->count40; d++) {
        fn_8019C964(d);
    }
    for (o = GAME_LISTS->objects10; o < GAME_LISTS->objects10 + GAME_LISTS->count44; o++) {
        fn_8019CAC0(o);
    }
    lbl_803381B0->flagsA80 |= 0x2080000;
}
