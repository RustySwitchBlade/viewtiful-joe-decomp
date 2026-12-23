/* Stage-script controller: a cutscene with five objects, keyed on valueA4 frames. */
#include "game.h"

#define F32AT(p, o) (*(f32 *)((u8 *)(p) + (o)))
#define U32AT(p, o) (*(u32 *)((u8 *)(p) + (o)))
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))

typedef struct {
    u8 pad0[0x90];
    u8 state;
    u8 pad91[0x9C - 0x91];
    s16 timer;
    s16 timer9E;
    s16 timerA0;
    u8 padA2[0xA4 - 0xA2];
    f32 valueA4; /* frame counter the cutscene is keyed on */
    f32 valueA8;
    u8 padAC[0xD8 - 0xAC];
    GameEntity *objs[5]; /* 0xD8 */
} StageCtl;

/* Words of Game that game.h does not name. */
typedef struct {
    u8 pad0[0xDC];
    u32 valueDC;
    u16 valueE0;
    u8 padE2[0xA9C - 0xE2];
    u32 flagsA9C;
    u8 padAA0[0x1DFC - 0xAA0];
    f32 matrix1DFC[3][4];
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

/* A scenery part returned by fn_8011C894. */
typedef struct {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x8C - 0x6C];
    u32 flags8C;
    u8 pad90[0xA4 - 0x90];
    GameVec3 home; /* 0xA4 */
    u8 padB0[0x274 - 0xB0];
    union {
        u32 word;
        u8 bytes[4]; /* the last is the alpha */
    } color274;
    u32 color278;
} Part;

typedef struct {
    u32 flags;
    f32 x;
    f32 y;
} Overlay8248;
extern Overlay8248 *lbl_80338248;

extern GameEntity lbl_802C6280;
extern u8 lbl_8023E558[];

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
void *fn_8011C894(s32);
s32 fn_80005378(s32, s32, f32);
#define VOICE(n) fn_8000365C(fn_8011825C(n))
void fn_8012A368(s32);
void fn_800050EC(u8, u8, u8);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_80005078(f32, f32, f32, f32, f32, f32);
void fn_8018B500(s32, s32, s32);
void fn_800EA618(void *, GameEntity *, int);
void *fn_8009F3C4(int a, int type, int b, int c, f32 rotationY, int d, f32 x, f32 y, f32 z, int e, u8 f, u8 group);
void fn_8018A6A0(void *, s32, f32, f32, f32, f32, f32);
s32 fn_80192C20(s32);
s32 fn_80192AA0(s32);
GameWorldObject *fn_800C513C(s32, s32, GameVec3 *);
void fn_8012A0E4(s32 index, s32 id);
s32 fn_800FE1AC(GameEntity *, s32);
void fn_80129D10(s32, s32);
s32 fn_8012A4B0(void);
GameEntity *fn_8019D610(u32 id, int a);
void PSMTXTrans(f32 (*m)[4], f32 x, f32 y, f32 z);
void fn_8013E13C(void *e);
void fn_8013F024(void *e);
void fn_8013ED90(s32);
void fn_8013F12C(void);
s32 fn_8013EAD8(void);
void fn_8013E638(void);


#define FADE_COLOR(byte) if ((byte) > 0xF) { (byte) -= 0x10; } else { (byte) = 0; }

void fn_8013C228(StageCtl *e) {
    GameVec3 spot;
    GameVec3 pos;
    GameEntity *player = &lbl_802C6280;
    GameEntity *a = e->objs[0];
    GameEntity *b = e->objs[1];
    GameEntity *c = e->objs[2];
    GameEntity *d = e->objs[3];
    GameEntity *f;
    GameRecord2C *record = lbl_803381B0->records18;
    GameEntity *target = NULL; /* never used; the compiler reuses its zero for the stores below */
    Part *part;
    GameEntity *h;
    GameWorldObject *spark;

    lbl_803381B0->flagsA98 &= ~0x8000;
    GAME_WORDS->valueE0 = 0;
    fn_8018ADAC(e, 0);
    switch (e->state) {
    case 0:
        GAME_WORDS->valueDC = 0;
        a = fn_8009F3C4(-1, 0x707, 6, 0, -0.79f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[0] = a;
        b = fn_8009F3C4(-1, 0x707, 0xE9, 1, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[1] = b;
        c = fn_8009F3C4(-1, 0x707, fn_80192AA0(0), fn_80192C20(0), 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[2] = c;
        d = fn_8009F3C4(-1, 0x707, 0x85, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[3] = d;
        f = fn_8009F3C4(-1, 0x707, 0x7C, 0, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, 0xFF, 0);
        e->objs[4] = f;
        fn_8018A344(1, 0);
        lbl_803381B0->flagsA70 |= 0x2000;
        fn_8018A6A0(player, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        lbl_803381B0->flagsA98 &= ~0x8000;
        GAME_WORDS->valueE0 = 0;
        fn_800FE1AC(player, 0);
        player->flags17C &= ~0x1F80000;
        player->flags17C &= ~0x10000;
        player->flags17C |= 0x8000;
        player->flags17C &= ~0x6000;
        player->flags17C |= 0x1000;
        player->flags17C &= ~0x800;
        fn_8018A6A0(a, 1, -266.0f, -303.7f, -738.8f, 0.0f, 10.0f);
        a->flags8C &= ~4;
        a->flags17C &= ~0x1000000;
        a->flags17C |= 0x800000;
        a->flags17C &= ~0x400000;
        a->flags17C |= 0x200000;
        a->value9D2 = 1;
        h = a->handleB28;
        h->scale80 = 10.0f;
        h->value7C = 10.0f;
        h->value78 = 10.0f;
        h->value2CA = 10;
        fn_8018A6A0(b, 1, 0.0f, -450.0f, -600.0f, 0.0f, 1.0f);
        b->flags17C &= ~0x2000000;
        b->flags17C |= 0x1000000;
        b->flags17C &= ~0x800000;
        b->flags17C &= ~0x100000;
        b->flags17C |= 0x80000;
        b->flags17C &= ~0x40000;
        b->flags8C &= ~4;
        fn_8018A6A0(c, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        c->flags17C &= ~0x4000000;
        c->flags17C |= 0x9000000;
        c->flags17C &= ~0x800000;
        fn_8018A6A0(d, 1, -266.0f, -303.7f, -738.8f, 0.0f, 10.0f);
        d->flags17C &= ~0x1000000;
        d->flags17C |= 0x800000;
        d->flags17C &= ~0x600000;
        d->flags17C |= 0x100000;
        d->flags8C &= ~4;
        d->flags17C &= ~0x116F8000;
        fn_8018A6A0(f, 1, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f);
        fn_800EA618(&f->unk250, d, 4);
        f->flags178 |= 0xA0000;
        e->valueA4 = e->valueA8 = e->timer = e->timer9E = e->timerA0 = 0;
        part = fn_8011C894(0xF);
        part->home.x = part->position.x;
        part->home.y = part->position.y;
        part->home.z = part->position.z;
        part = fn_8011C894(0x4E);
        part->home.x = part->position.x;
        part->home.y = part->position.y;
        part->home.z = part->position.z;
        part = fn_8011C894(0x141);
        part->home.x = part->position.x;
        part->home.y = part->position.y;
        part->home.z = part->position.z;
        part = fn_8011C894(0x142);
        part->home.x = part->position.x;
        part->home.y = part->position.y;
        part->home.z = part->position.z;
        part = fn_8011C894(0x243);
        part->home.x = part->position.x;
        part->home.y = part->position.y;
        part->home.z = part->position.z;
        part = fn_8011C894(0x244);
        part->home.x = part->position.x;
        part->home.y = part->position.y;
        part->home.z = part->position.z;
        e->state = 0xA;
        part = fn_8011C894(0x20);
        part->flags8C &= ~4;
        part = fn_8011C894(0x21);
        part->flags8C &= ~4;
        part = fn_8011C894(0x22);
        part->flags8C &= ~4;
        part = fn_8011C894(0x23);
        part->flags8C &= ~4;
        part = fn_8011C894(0x24);
        part->flags8C &= ~4;
        part = fn_8011C894(0x25);
        part->flags8C &= ~4;
        part = fn_8011C894(0x26);
        part->flags8C &= ~4;
        part = fn_8011C894(0x27);
        part->flags8C &= ~4;
        part = fn_8011C894(0x28);
        part->flags8C &= ~4;
        part = fn_8011C894(0x29);
        part->flags8C &= ~4;
        part = fn_8011C894(0x2A);
        part->flags8C &= ~4;
        part = fn_8011C894(0x2B);
        part->flags8C &= ~4;
        part = fn_8011C894(0x2C);
        part->flags8C &= ~4;
        part = fn_8011C894(0x2D);
        part->flags8C &= ~4;
        part = fn_8011C894(0x2E);
        part->flags8C &= ~4;
        part = fn_8011C894(0x2F);
        part->flags8C &= ~4;
        part = fn_8011C894(0x30);
        part->flags8C &= ~4;
        break;
    case 0xA:
        fn_8012A0E4(0, 0xA);
        fn_800050EC(0, 0, 0);
        fn_80004FF8(-7.62f, 550.0f, -187.43f, 0.03f, 0.0f, 1081.0f);
        part = fn_8011C894(0x13);
        part->flags8C |= 4;
        part = fn_8011C894(0x14);
        part->flags8C &= ~4;
        e->timer = 0;
        e->state++;
        break;
    case 0xB:
        if (++e->timer > 209) {
            part = fn_8011C894(0x13);
            if (part->color274.bytes[3] <= 0x10) {
                part = fn_8011C894(0x13);
                part->flags8C &= ~4;
                part = fn_8011C894(0x14);
                part->flags8C |= 0x14;
                part->color274.bytes[3] = 0;
                e->timer = 0;
                e->state++;
            } else {
                part->color274.bytes[3] -= 4;
                part->flags8C |= 0x10;
            }
        }
        break;
    case 0xC:
        if (++e->timer > 899) {
            part = fn_8011C894(0x14);
            if (part->color274.bytes[3] <= 0x10) {
                part->flags8C &= ~4;
                fn_800050EC(0, 0, 1);
                fn_80005078(0.0f, 663.015f, -811.602f, 0.0f, 335.584f, 532.622f);
                e->timer = 0;
                e->state++;
            } else {
                part->color274.bytes[3] -= 4;
                part->flags8C |= 0x10;
            }
        } else {
            part = fn_8011C894(0x14);
            if (part->color274.bytes[3] <= 0xF0) {
                part->color274.bytes[3] += 4;
                part->flags8C |= 0x10;
            } else if (part->flags8C & 0x10) {
                part->color274.bytes[3] = 0xFF;
                part->flags8C &= ~0x10;
            }
        }
        break;
    case 0xD:
        if (++e->timer > 59) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 0xE:
        spot.x = 494.26f;
        spot.y = 320.0f;
        spot.z = -580.7f;
        spark = fn_800C513C(0x141, 0x33, &spot);
        spark->position90.x = 6.0f;
        spark->position90.y = 6.0f;
        spark->position90.z = 6.0f;
        spark->valueB4 = 254.0f;
        spark->value9C = 0.2f;
        fn_80005378(3, 0x46, 40.0f);
        e->timer = 0;
        fn_80129D10(1, 5);
        e->state++;
        break;
    case 0xF:
        if (++e->timer >= 1.1 * 60) {
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x10:
        fn_8012A368(0);
        fn_801920D0(0x20, lbl_8023E558, 0);
        fn_800F93A4(d, 0xB5, 0, 0, 0);
        d->flags8C |= 4;
        d->scale80 = 10.0f;
        d->value7C = 10.0f;
        d->value78 = 10.0f;
        VOICE(0x46);
        fn_80005378(3, 0x14, 40.0f);
        record->value18 = 0.0f;
        e->valueA4 = 0.0f;
        e->timer = 0;
        e->timer9E = 0;
        e->state++;
        break;
    case 0x11:
        if (e->valueA4 == 5.2 * 60) {
            fn_800F93A4(d, 0xB7, 0, 1, 0x14);
        }
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 6.57 * 60) {
            if (++e->timer > 59) {
                e->state = 0x15;
            } else {
                if (++e->timer9E == 10) {
                    fn_800F93A4(a, 0xF7, 0, 1, 0);
                    a->flags8C |= 4;
                    d->flags8C |= 0x10;
                    lbl_803381B0->flagsA98 |= 0x400;
                }
                part = fn_8011C894(0x48);
                part->flags8C |= 0x10;
                FADE_COLOR(part->color274.bytes[0]);
                FADE_COLOR(part->color274.bytes[1]);
                FADE_COLOR(part->color274.bytes[2]);
                part = fn_8011C894(0x4B);
                part->flags8C |= 0x10;
                FADE_COLOR(part->color274.bytes[0]);
                FADE_COLOR(part->color274.bytes[1]);
                FADE_COLOR(part->color274.bytes[2]);
                d->transform.position.z += 8.0f;
                d->transform.position.y -= 2.0f;
                pos = d->transform.position;
                if (d->alpha277 > 7) {
                    d->alpha277 -= 8;
                } else {
                    d->alpha277 = 0;
                    d->flags8C &= ~4;
                }
            }
        }
        break;
    case 0x15:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 18.64 * 60) {
            part = fn_8011C894(0x20);
            part->flags8C |= 4;
            part = fn_8011C894(0x21);
            part->flags8C |= 4;
            part = fn_8011C894(0x22);
            part->flags8C |= 4;
            part = fn_8011C894(0x23);
            part->flags8C |= 4;
            part = fn_8011C894(0x24);
            part->flags8C |= 4;
            part = fn_8011C894(0x25);
            part->flags8C |= 4;
            part = fn_8011C894(0x26);
            part->flags8C |= 4;
            part = fn_8011C894(0x27);
            part->flags8C |= 4;
            part = fn_8011C894(0x28);
            part->flags8C |= 4;
            part = fn_8011C894(0x29);
            part->flags8C |= 4;
            part = fn_8011C894(0x2A);
            part->flags8C |= 4;
            part = fn_8011C894(0x2B);
            part->flags8C |= 4;
            part = fn_8011C894(0x2C);
            part->flags8C |= 4;
            part = fn_8011C894(0x2D);
            part->flags8C |= 4;
            part = fn_8011C894(0x2E);
            part->flags8C |= 4;
            part = fn_8011C894(0x2F);
            part->flags8C |= 4;
            part = fn_8011C894(0x30);
            part->flags8C |= 4;
            fn_800F93A4(player, 0xB4, 0, 0, 0);
            player->flags17C |= 0x10000;
            player->flags17C &= ~0x8000;
            fn_800E348C(c, 8, 0, 0, 0);
            d->flags8C &= ~4;
            e->state++;
        }
        break;
    case 0x16:
        if (e->valueA4 >= 19.62 * 60) {
            if (record->value18 <= -3.7f) {
                record->value18 = -3.7f;
                if (GAME_WORDS->flagsA9C & 0x40) {
                    lbl_803381B0->flagsA98 &= ~0x40;
                    lbl_803381B0->flagsA98 &= ~0x400;
                }
            } else {
                record->value18 -= 0.06f;
            }
        }
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 25.62 * 60) {
            VOICE(0x4A);
            fn_800F93A4(player, 0xB6, 0x5A, 0, 0);
            player->flags17C &= ~0x10000;
            player->flags17C |= 0x8000;
            fn_800E348C(c, 9, 0x5A, 0, 0);
            record->value18 = -4.49f;
            a->flags8C &= ~4;
            part = fn_8011C894(0x48);
            part->color274.word = part->color278;
            part = fn_8011C894(0x4B);
            part->color274.word = part->color278;
            PSMTXTrans(GAME_WORDS->matrix1DFC, 0.0f, 0.0f, -4000.0f);
            e->state++;
        }
        break;
    case 0x17:
        if (e->valueA4 == 1807.0f) {
            lbl_803381B0->flagsA98 |= 0x80000;
        }
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 55.58 * 60) {
            fn_800F93A4(b, 0xB8, 0, 0, 0);
            b->scale80 = 12.0f;
            b->value7C = 12.0f;
            b->value78 = 12.0f;
            b->flags8C |= 4;
            record->value18 = -0.26f;
            e->state++;
        }
        break;
    case 0x18:
        if (e->valueA4 == 3384.0f) {
            Game *game = lbl_803381B0;
            Overlay8248 *overlay = lbl_80338248;

            game->flagsA98 |= 0x100;
            overlay->flags |= 1;
            overlay->x = game->viewportWidth >> 1;
            overlay->y = game->viewportHeight >> 1;
        }
        if (e->valueA4 == 3539.0f) {
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_80338248->flags &= ~1;
        }
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 78.16 * 60) {
            VOICE(0x4E);
            fn_800F93A4(player, 0xBD, 0, 0, 0);
            fn_800E348C(c, 0xA, 0, 0, 0);
            record->value18 = -3.58f;
            PSMTXTrans(GAME_WORDS->matrix1DFC, 0.0f, 0.0f, 0.0f);
            e->state++;
        }
        break;
    case 0x19:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 94.27 * 60) {
            VOICE(0x50);
            fn_800F93A4(a, 0xB9, 0, 0, 0);
            a->flags8C |= 4;
            a->transform.position.x = 0.0f;
            a->transform.position.y = 0.0f;
            a->transform.position.z = 16000.0f;
            a->scale80 = 1.0f;
            a->value7C = 1.0f;
            a->value78 = 1.0f;
            record->value18 = -2.15f;
            fn_8019D610(a->value84, 4);
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                game->flagsA98 |= 0x200100;
                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
            }
            e->state++;
        }
        break;
    case 0x1A:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 98.119 * 60) {
            lbl_803381B0->flagsA98 &= ~0x200000;
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_80338248->flags &= ~1;
            VOICE(0x52);
            fn_800F93A4(player, 0xC9, 0, 0, 0);
            fn_800E348C(c, 0xB, 0, 0, 0);
            a->flags8C &= ~4;
            record->value18 = -3.2f;
            e->state++;
        }
        break;
    case 0x1B:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 6551.14) {
            fn_80005378(6, 0x8C, 8.0f);
            lbl_803381B0->flagsA98 |= 0x400;
            e->state++;
        }
        break;
    case 0x1C:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 110.7 * 60) {
            VOICE(0x56);
            fn_80005378(6, 0x1B8, 8.0f);
            fn_8013ED90(0);
            fn_800F93A4(b, 0xBA, 0, 0, 0);
            b->transform.position.x = 0.0f;
            b->transform.position.y = -450.0f;
            b->transform.position.z = -450.0f;
            b->scale80 = 12.0f;
            b->value7C = 12.0f;
            b->value78 = 12.0f;
            fn_800F93A4(player, 0xDF, 0, 1, 0);
            fn_800E348C(c, 0xC, 0, 0, 0);
            PSMTXTrans(GAME_WORDS->matrix1DFC, 0.0f, 0.0f, -4000.0f);
            record->value18 = -5.64f;
            e->state++;
        }
        break;
    case 0x1D:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 119.0 * 60) {
            VOICE(0x58);
            lbl_803381B0->flagsA98 &= ~0x400;
            fn_8013ED90(1);
            PSMTXTrans(GAME_WORDS->matrix1DFC, 0.0f, 0.0f, 0.0f);
            b->flags8C &= ~4;
            record->value18 = -2.97f;
            e->state++;
        }
        break;
    case 0x1E:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 121.6 * 60) {
            fn_800F93A4(b, 0xBB, 0, 0, 0);
            b->flags8C |= 4;
            b->transform.position.x = 0.0f;
            b->transform.position.y = -450.0f;
            b->transform.position.z = -450.0f;
            b->scale80 = 10.0f;
            b->value7C = 10.0f;
            b->value78 = 10.0f;
            e->state++;
        }
        break;
    case 0x1F:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 124.11 * 60) {
            VOICE(0x5A);
            fn_80005378(3, 0x14, 10.0f);
            PSMTXTrans(GAME_WORDS->matrix1DFC, 0.0f, 0.0f, -4000.0f);
            fn_8013ED90(0);
            fn_800F93A4(b, 0xBC, 0, 0, 0);
            b->flags17C &= ~0x80000;
            b->flags17C |= 0x2100000;
            b->flags17C &= ~0x1000000;
            b->transform.position.x = 200.0f;
            b->transform.position.y = 96.0f;
            b->transform.position.z = -476.0f;
            b->scale80 = 8.0f;
            b->value7C = 8.0f;
            b->value78 = 8.0f;
            fn_800E348C(c, 0xD, 0, 1, 0);
            fn_800EA618(&c->unk250, b, 0xB);
            c->transform.position.x = 9.0f;
            c->transform.position.y = 0.0f;
            c->transform.position.z = -4.0f;
            c->transform.rotation.x = 1.4f;
            c->scale80 = 0.15f;
            c->value7C = 0.15f;
            c->value78 = 0.15f;
            e->timer = 0;
            record->value18 = -5.64f;
            e->state++;
        }
        break;
    case 0x20:
        e->valueA4 += 1.0f;
        if (e->valueA4 >= 133.41 * 60) {
            fn_800F93A4(d, 0xC3, 0, 0, 0);
            d->flags17C &= ~0x800000;
            d->flags17C |= 0x1200000;
            d->flags17C &= ~0x100000;
            d->flags8C |= 4;
            d->flags8C &= ~0x10;
            d->scale80 = 8.0f;
            d->value7C = 8.0f;
            d->value78 = 8.0f;
            d->transform.position.x = -1480.0f;
            d->transform.position.y = 280.0f;
            d->transform.position.z = -320.0f;
            d->transform.rotation.y = 1.57079637f;
            fn_800F93A4(player, 0xBF, 0, 0, 0xF);
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x21:
        e->valueA4 += 1.0f;
        if (e->timer == 90) {
            fn_8013F12C();
        }
        if (e->timer == 205) {
            fn_8013EAD8();
        }
        if (e->timer == 250) {
            fn_8013E638();
        }
        if (e->valueA4 == 8207.0f) {
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_80338248->flags &= ~1;
        }
        if (++e->timer > 449) {
            lbl_803381B0->flagsA98 &= ~0x400;
            VOICE(0x5C);
            fn_800F93A4(d, 0xC4, 0, 0, 0);
            d->flags17C &= ~0x1000000;
            d->flags17C |= 0x800000;
            d->flags17C &= ~0x200000;
            d->flags17C |= 0x100000;
            d->transform.position.x = 0.0f;
            d->transform.position.y = 280.0f;
            d->transform.position.z = 700.0f;
            d->transform.rotation.y = 0.0f;
            fn_800F93A4(player, 0xC0, 0, 0, 0);
            player->transform.position.x = 0.0f;
            player->transform.position.y = 200.0f;
            player->transform.position.z = 300.0f;
            PSMTXTrans(GAME_WORDS->matrix1DFC, 0.0f, 0.0f, -8000.0f);
            c->flags8C &= ~4;
            b->flags8C &= ~4;
            d->flags8C |= 4;
            record->value18 = -5.36f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x22:
        e->valueA4 += 1.0f;
        if (++e->timer > 199) {
            VOICE(0x5E);
            fn_800F93A4(player, 0xC1, 0, 0, 0);
            player->transform.position.x = 0.0f;
            player->transform.position.y = 280.0f;
            player->transform.position.z = 520.0f;
            player->transform.rotation.y = -3.14159274f;
            fn_800F93A4(d, 0xC5, 0, 0x80, 0);
            d->transform.position.x = 0.0f;
            d->transform.position.y = 300.0f;
            d->transform.position.z = 800.0f;
            d->scale80 = 10.0f;
            d->value7C = 10.0f;
            d->value78 = 10.0f;
            d->transform.rotation.y = -3.14159274f;
            record->value18 = -3.55f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x23:
        e->valueA4 += 1.0f;
        if (++e->timer > 99) {
            d->flagsD8 &= ~0x80;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x24:
        e->valueA4 += 1.0f;
        if (++e->timer > 119) {
            VOICE(0x60);
            fn_800F93A4(d, 0xC8, 0, 0, 0);
            d->flags17C &= ~0x800000;
            d->flags17C |= 0x1200000;
            d->flags17C &= ~0x100000;
            d->transform.position.x = -300.0f;
            d->transform.position.y = 200.0f;
            d->transform.position.z = 1059.96f;
            d->transform.rotation.y = 0.0f;
            d->flags8C &= ~4;
            fn_800F93A4(player, 0xC2, 0, 0, 0);
            player->transform.position.x = 0.0f;
            player->transform.position.y = 200.0f;
            player->transform.position.z = 500.0f;
            player->transform.rotation.y = 0.0f;
            lbl_803381B0->flagsA98 |= 0x500;
            record->value18 = -1.45f;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x25:
        e->valueA4 += 1.0f;
        if (++e->timer > 129) {
            VOICE(0x62);
            fn_800F93A4(d, 0xC6, 0, 0, 0);
            d->transform.position.x = 0.0f;
            d->transform.position.y = 0.0f;
            d->transform.position.z = 700.0f;
            d->transform.rotation.y = -3.14159274f;
            d->scale80 = 8.0f;
            d->value7C = 8.0f;
            d->value78 = 8.0f;
            d->flags8C |= 4;
            fn_800F93A4(player, 0xC7, 0, 0, 0);
            fn_800EA618(&player->unk250, d, 7);
            player->transform.position.x = -8.0f;
            player->transform.position.y = 0.0f;
            player->transform.position.z = -3.0f;
            player->transform.rotation.x = 1.57079637f;
            player->transform.rotation.y = 0.0f;
            player->transform.rotation.z = -1.57079637f;
            player->scale80 = 0.125f;
            player->value7C = 0.125f;
            player->value78 = 0.125f;
            record->value18 = -1.19f;
            lbl_803381B0->flagsA98 &= ~0x400;
            lbl_803381B0->flagsA98 &= ~0x100;
            lbl_80338248->flags &= ~1;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x26:
        e->valueA4 += 1.0f;
        if (++e->timer > 259) {
            VOICE(0x64);
            {
                Game *game = lbl_803381B0;
                Overlay8248 *overlay = lbl_80338248;

                game->flagsA98 |= 0x500;
                overlay->flags |= 1;
                overlay->x = game->viewportWidth >> 1;
                overlay->y = game->viewportHeight >> 1;
            }
            player->flags8C &= ~4;
            d->flags8C &= ~4;
            e->timer = 0;
            e->state++;
        }
        break;
    case 0x27:
        e->valueA4 += 1.0f;
        if (fn_8012A4B0() != 0) {
            e->timer = 0;
            e->state = 0x64;
        }
        break;
    case 0x64:
        e->state++;
        break;
    case 0x65:
        if (fn_8018AF60(e, 4) != 0) {
            return;
        }
        e->state = 0x6E;
    case 0x6E:
        lbl_803381B0->flagsA98 &= ~0x400;
        lbl_803381B0->flagsA98 &= ~0x100;
        lbl_80338248->flags &= ~1;
        fn_800EA618(&player->unk250, NULL, 0);
        player->flags8C |= 4;
        fn_8018B500(2, 3, 1);
        fn_8018A744(e, 0);
        fn_8019CF9C(e);
        break;
    }
    fn_8013E13C(e);
    fn_8013F024(e);
}
