/* One source file: fn_8014355C, fn_801436CC and fn_80143F10 share the pool 0x80207C38..0x80207CC8,
   whose doubles are only 8-aligned when the three are compiled together. */
#include "game.h"

/* The objects these functions change; only the fields touched here are named. */
typedef struct Part {
    u8 pad0[0x60];
    GameVec3 position60;
    f32 value6C;
    f32 value70;
    u8 pad74[0x8C - 0x74];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 pad92[0xA4 - 0x92];
    f32 stepA4;
    f32 stepA8;
    f32 stepAC;
    u8 padB0[0x178 - 0xB0];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x19C - 0x198];
    GameVec3 position19C;
    u8 pad1A8[0x277 - 0x1A8];
    u8 alpha277;
    u8 pad278[0x27C - 0x278];
    f32 mtx27C[3][4];
    u8 pad2AC[0x7A8 - 0x2AC];
    u32 flags7A8;
    f32 offset7AC;
    f32 offset7B0;
    u8 pad7B4[0xB28 - 0x7B4];
    struct Part *linkB28;
} Part;

typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    s16 count9E;
    u8 padA0[0xD8 - 0xA0];
    Part *parts[3];
    Part *actorE4;
    u8 padE8[0x198 - 0xE8];
    s32 slot198; /* index fn_800E28FC returns */
} Scene;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0xF4];
    u32 flagsF4;
    u8 padF8[0x100 - 0xF8];
    u32 flags100;
    u32 flags104;
    u8 pad108[0x1AF4 - 0x108];
    GameVec3 cameraTarget1AF4;
    u8 pad1B00[0x1B10 - 0x1B00];
    f32 value1B10;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

extern s32 lbl_8023E720[];

void PSMTXTrans(void *, f32, f32, f32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
Part *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
void fn_8009FC80(void);
void fn_8009FEC0(s32, s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_800F93A4(GameEntity *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A368(s32);
void fn_8012A478(void);
s32 fn_8012A4B0(void);
void fn_80143F10(Part *);
void fn_801440A0(void *);
void fn_80188D90(void *);
void fn_8018A744(void *, s32);
s32 fn_8018AC50(void *, GameVec3 *, GameVec3 *);
void fn_8018B500(s32, s32, s32);
void fn_801920D0(s32, void *, s32);
void fn_8019C7CC(void *);
void fn_8019CF9C(void *);

/* Sets the player's position fields, then waits until fn_8012A4B0 returns nonzero. */
void fn_8014355C(Scene *e) {
    GameEntity *player = &lbl_802C6280;
    s16 i;

    switch (e->state91) {
    case 0:
        fn_8009F65C(1);
        e->actorE4->flags7A8 |= 0x80000000;
        for (i = 0; i < 3; i++) {
            fn_8019C7CC(e->parts[i]);
        }
        fn_8018A744(e, 0);
        fn_8012A478();
        fn_8012A1C0(0);
        player->position184.z = 7400.0f;
        player->position184.y = 0.0f;
        player->angle194 = 0.0f;
        player->angle2EC = 0.0f;
        {
            Game *game = lbl_803381B0;
            game->flagsA8C &= ~0x8000;
            ((GameWords *)game)->flagsF4 |= 4;
        }
        e->state91++;
        /* fall through */
    case 1:
        if (!(GAME_WORDS->flags104 & 0x04000000)) {
            fn_8018B500(0x11C, 3, 1);
            player->position184.z = 7700.0f;
        } else {
            if (!fn_8012A200(0)) {
                break;
            }
            fn_8012A0E4(0, 0);
        }
        e->state91++;
        /* fall through */
    case 2:
        if (fn_8012A4B0()) {
            GAME_WORDS->flags100 |= 0x20000000;
            fn_8019CF9C(e);
        }
        break;
    }
}

/* Steps state91 from 0 to 10, most steps on timer9C. State 8 raises the actor and the three
   parts by 0.5 a call while the actor's alpha falls; the parts whose flags8C bit 0 is set are
   updated by fn_80143F10 at the end of each call, except while state 1 waits. parts[3] in state 8 is
   actorE4. */
void fn_801436CC(Scene *e) {
    GameVec3 pos;
    GameEntity *player = &lbl_802C6280;
    GameRecord2C *record = lbl_803381B0->records18;
    Part *o;
    s16 i;

    if (fn_8018AC50(e, NULL, NULL)) {
        e->state91 = 10;
    }
    switch (e->state91) {
    case 0:
        fn_80188D90(e);
        if (e->state91 != 0) {
            fn_8012A478();
            fn_800F93A4(player, 0, 0, 1, 5);
        }
        break;
    case 1:
        if (!fn_8012A4B0()) {
            return;
        }
        fn_8012A368(0x17);
        e->slot198 = fn_800E28FC(0x04000000, 0, 0xFF, 0x1E, 0);
        e->state91++;
        break;
    case 2:
        if (fn_800E2A20(e->slot198)) {
            fn_8009F65C(1);
            fn_800E2A5C(e->slot198);
            lbl_803381B0->flagsA80 |= 0x8000;
            player->position184.z = 7400.0f;
            player->angle194 = 0.6f;
            fn_800F93A4(player, 0x77, 0, 1, 0);
            e->actorE4->flags8C |= 4;
            e->actorE4->linkB28->flags8C |= 4;
            fn_800050EC(0, 0, 0);
            fn_80004FF8(3090.0f, 140.0f, 4305.0f, -0.24f, -1.22f, 590.0f);
            e->slot198 = fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
            fn_8009FC80();
            fn_8009FEC0(6, 3, 6);
            fn_8009FEC0(0x88, 4, 4);
            fn_8009FEC0(0x87, 4, 4);
            e->state91++;
        }
        break;
    case 3:
        fn_801920D0(6, lbl_8023E720, 1);
        e->timer9C = 0xFF;
        e->state91++;
        break;
    case 4:
        GAME_WORDS->value1B10 += 0.0013962635f;
        if (--e->timer9C < 0) {
            fn_800050EC(0, 0, 0);
            fn_80004FF8(3008.0f, 130.0f, 4218.0f, 0.14f, -3.7f, 400.0f);
            record->value18 -= 1.5707964f;
            e->timer9C = 0xB4;
            e->state91++;
        }
        break;
    case 5:
        fn_800050EC(0, 0, 1);
        fn_80004FF8(3008.0f, 130.0f, 4218.0f, 0.14f, -2.97f, 400.0f);
        lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 3.0f;
        if (--e->timer9C < 0) {
            e->timer9C = 0xDA;
            e->state91++;
        }
        break;
    case 6:
        if (--e->timer9C < 0) {
            pos = e->actorE4->position60;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(pos.x, pos.y + 100.0f, pos.z, 0.14f, -2.97f, 310.0f);
            lbl_803381B0->value1C00 = lbl_803381B0->value1BFC = 2.0f;
            e->timer9C = 0x122;
            e->state91++;
        }
        break;
    case 7:
        if (--e->timer9C < 0) {
            pos = e->actorE4->position60;
            fn_80004FF8(pos.x, pos.y + 100.0f, pos.z, 0.14f, -2.97f, 600.0f);
            lbl_803381B0->value1BFC = 2.0f;
            lbl_803381B0->value1C00 = 1.0f;
            e->timer9C = 0x14A;
            for (i = 0; i < 3; i++) {
                e->parts[i]->state91 = 1;
                e->parts[i]->stepAC = 2.0f;
            }
            e->state91++;
        }
        break;
    case 8:
        e->timer9C--;
        e->count9E++;
        if (e->timer9C == 300) {
            fn_801440A0(e);
        }
        for (i = 0; i < 4; i++) {
            e->parts[i]->position60.y += 0.5f;
            e->parts[i]->position184.y += 0.5f;
        }
        pos = e->actorE4->position60;
        GAME_WORDS->cameraTarget1AF4 = pos;
        if (e->count9E % 20 == 0) {
            f32 angle = e->actorE4->angle194;
            pos = e->actorE4->position184;
            o = fn_8009F3C4(-1, 0x6B747, 6, 0xF, 0xFF, angle, pos.x, pos.y,
                            pos.z + 10.0f, 2, 0xFF, 0);
            if (o != NULL) {
                o->alpha277 = e->actorE4->alpha277 / 1.5f;
            }
        }
        e->actorE4->flags8C |= 0x10;
        e->actorE4->alpha277 -= 0.5f;
        e->actorE4->linkB28->flags8C |= 0x10;
        e->actorE4->linkB28->alpha277 -= 0.5f;
        if (e->actorE4->alpha277 == 0) {
            e->actorE4->alpha277 = 1;
            if (e->timer9C < 0) {
                e->state91++;
                lbl_803381B0->flagsA8C |= 0x8000;
                e->timer9C = 0xE6;
            }
        }
        break;
    case 9:
        if (--e->timer9C < 0) {
            e->state91 = 10;
        }
        break;
    case 10:
        e->slot198 = fn_800E28FC(0x14000000, 0xFF, 0, 0x3C, 0);
        fn_800FE8C0(e, 2, 0);
        break;
    }
    for (i = 0; i < 3; i++) {
        if (e->parts[i]->flags8C & 1) {
            fn_80143F10(e->parts[i]);
        }
    }
}

/* Advances a part's two translation offsets and moves its alpha up (state 0) or down (state 1). */
void fn_80143F10(Part *e) {
    e->value70 = fn_800E91BC(&e->position19C, &lbl_803381B0->position19E8);
    e->flags178 |= 0x10;
    e->offset7AC += e->stepA4;
    if (e->offset7AC > 1.0f) {
        e->offset7AC -= 1.0f;
    }
    if (e->offset7AC < -1.0f) {
        e->offset7AC += 1.0f;
    }
    e->offset7B0 += e->stepA8;
    if (e->offset7B0 > 1.0f) {
        e->offset7B0 -= 0.0f;
    }
    if (e->offset7B0 < -1.0f) {
        e->offset7B0 += 1.0f;
    }
    PSMTXTrans(e->mtx27C, e->offset7AC, e->offset7B0, 1.0f);
    switch (e->state91) {
    case 0:
        if (e->alpha277 < 128) {
            e->alpha277 += e->stepAC;
        }
        break;
    case 1:
        if (e->alpha277 > e->stepAC) {
            e->alpha277 -= e->stepAC;
        } else {
            fn_8019C7CC(e);
        }
        break;
    }
}
