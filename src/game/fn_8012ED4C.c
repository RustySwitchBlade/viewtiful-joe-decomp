/* Three state machines of a stage script, keyed on the controller's valueCE, stateCD and valueCC;
   all three are run by fn_8012E5C4. They are one source file: the first pool ends 4 mod 8 right
   before the second, which holds a double, and the second ends 4 mod 8 right before the third. */
#include "game.h"

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 sub92;
    u8 pad93[0x9C - 0x93];
    s16 value9C;
    s16 timer9E;
    s16 timerA0;
    u8 padA2[0xCC - 0xA2];
    u8 valueCC;
    u8 stateCD;
    u8 valueCE;
    u8 padCF[0x158 - 0xCF];
    void *value158;
} Ctl;

/* The entity fields this file touches, by offset: the player, the spawned objects and the
   0xA88-byte actors of the stage's cast. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    f32 value78;
    f32 value7C;
    f32 scale80;
    u32 value84;
    u8 pad88[4];
    u32 flags8C;
    u8 kind90;
    u8 pad91[3];
    u8 kind94;
    u8 state95;
    u8 pad96[0x104 - 0x96];
    f32 value104;
    u8 pad108[0x178 - 0x108];
    u32 flags178;
    u32 flags17C;
    u8 pad180[4];
    GameVec3 position184;
    GameVec3 rotation190;
    GameVec3 position19C;
    u8 pad1A8[0x1DC - 0x1A8];
    f32 value1DC;
    u8 pad1E0[0x250 - 0x1E0];
    u32 unk250;
    u8 pad254[0x277 - 0x254];
    u8 alpha277;
    u8 pad278[0x2AC - 0x278];
    u8 value2AC;
    u8 pad2AD[0x2B4 - 0x2AD];
    u8 value2B4;
    u8 pad2B5[0x2BF - 0x2B5];
    u8 value2BF;
    u8 pad2C0[4];
    u32 flags2C4;
    u8 pad2C8[0x794 - 0x2C8];
    u8 group794;
    u8 pad795[0x7AC - 0x795];
    GameVec3 velocity7AC;
    u8 pad7B8[0xA88 - 0x7B8];
} Actor;
#define U8AT(p, o) (*(u8 *)((u8 *)(p) + (o)))

/* A spawned effect (fn_800C503C). */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x10C - 0x9C];
    u32 value10C;
    u8 pad110[0x228 - 0x110];
    f32 value228;
} Effect;

/* The anchor object an entity's value84 points at. */
typedef struct {
    u8 pad0[0xA0];
    GameVec3 position;
} Anchor;

/* The camera target block Game+0x18 points at. */
typedef struct {
    u8 pad0[4];
    GameVec3 position;
    u8 pad10[8];
    f32 value18;
} CamTarget;

/* The block at Game+0x52490 that fn_80189A10 takes. */
typedef struct {
    u8 pad0[8];
    f32 value8;
} Block52490;

/* Words of Game that game.h does not name. */
typedef struct {
    Actor *entity0;
    u8 pad4[4];
    Actor *actors8;   /* 0xA88-byte entries, count at 0x3C */
    u8 padC[0x18 - 0xC];
    CamTarget *camera18;
    u8 pad1C[0x3C - 0x1C];
    u32 count3C;
    u8 pad40[0xE0 - 0x40];
    u16 valueE0;
    s16 valueE2;
    u8 padE4[0xA78 - 0xE4];
    u32 flagsA78;
    u8 padA7C[0xA9C - 0xA7C];
    u32 flagsA9C;
    u8 padAA0[0x1AF4 - 0xAA0];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    u8 pad1B28[0x1BFC - 0x1B28];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x52432 - 0x1C04];
    u8 value52432;
    u8 pad52433[0x52490 - 0x52433];
    Block52490 block52490;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define GAME lbl_803381B0
#define GW GAME_WORDS
#define PLAYER ((Actor *)&lbl_802C6280)

/* The 0x38-byte entries of lbl_802230B8. */
typedef struct {
    u8 value0;
    u8 pad1[0x15];
    u8 value16;
    u8 pad17[0x38 - 0x17];
} Entry;
extern Entry lbl_802230B8[];

void fn_800F93A4(Actor *, s32, s32, s32, s32);
s32 fn_80192A6C(void);
void fn_80189A10(Block52490 *);
void fn_8018996C(Actor *, s32);
void fn_800050EC(s32, s32, s32);
Anchor *fn_8019D610(u32, s32);
void fn_8019C7CC(Actor *);
Actor *fn_800F47C8(int a, int b, int c, int d, f32 x, int e, f32 y, f32 z, f32 w, int f, u8 group);
void fn_800EA618(void *, Actor *, int);
Actor *fn_800F49B4(s32);
void fn_8018B57C(Actor *, s32);
Effect *fn_800C503C(s32, s32, u32, s32);
void fn_80004FF8(f32, f32, f32, f32, f32, f32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);

s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
void fn_80005108(s32, s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
Actor *fn_8009F844(s32);
s32 fn_800A42C4(Actor *, u32, s32, u32, s32);

/* Point the camera at the player's anchor and set the camera position from it. */
#define CAMERA_FROM_ANCHOR(index, dx, dy, dz)                                                  \
    anchor = fn_8019D610(p->value84, index);                                                 \
    pos = anchor->position;                                                                  \
    GW->cameraTarget1AF4 = pos;                                                              \
    dx dy dz GW->cameraPos1B00 = pos;

/* Keyed on the controller's valueCE: state 0 starts a fade and creates the kind 0x8D, 0x8E and 0x8F
   actors, states 1 to 3 set the camera, state 5 starts the opposite fade, and state 6 advances
   state91 when that fade ends. */
void fn_8012ED4C(Ctl *e) {
    GameVec3 pos;
    CamTarget *cam = GW->camera18;
    Actor *p = PLAYER;
    Actor *o;
    Actor *child;
    Anchor *anchor;

    switch (e->valueCE) {
    case 0:
        if (e->value9C == 0) {
            e->value9C = fn_800E28FC(0x04000000, 0, 0xFF, 0x32, 0);
            p->flags17C &= ~0x400;
            if (fn_800F49B4(0x8D) == NULL) {
                o = fn_800F47C8(-1, 0x307, 0x8D, 0, 0.0f, 0xFF, -16.0f, 0.0f, 0.0f, 0x202, 0);
                if (o != NULL) {
                    o->rotation.x = -0.79f;
                    o->rotation.y = 0.31f;
                    o->rotation.z = 0.21f;
                    fn_800EA618(&o->unk250, p, 6);
                    child = fn_800F47C8(-1, 7, 0x8E, 0, 0.0f, 0xFF, 0.0f, 4.0f, 0.0f, 0x202, 0);
                    if (child != NULL) {
                        fn_800EA618(&child->unk250, o, 0);
                    }
                    child = fn_800F47C8(-1, 0x307, 0x8F, 0, 0.17453294f, 0xFF, 0.0f, 4.0f, 0.0f, 0x202, 0);
                    if (child != NULL) {
                        fn_800EA618(&child->unk250, o, 0);
                    }
                    child = fn_800F47C8(-1, 0x307, 0x8F, 1, -0.7f, 0xFF, 0.0f, 4.0f, 0.0f, 0x202, 0);
                    if (child != NULL) {
                        fn_800EA618(&child->unk250, o, 0);
                    }
                }
            }
            p->flags2C4 |= 0x00040000;
            GW->entity0->flags2C4 |= 0x00040000;
            GAME->flagsA70 |= 0x20;
            o = fn_800F49B4(0x8D);
            if (o != NULL) {
                o->flags2C4 |= 0x00040000;
            }
            o = fn_800F49B4(0x8E);
            if (o != NULL) {
                o->flags2C4 |= 0x00040000;
            }
            o = fn_800F49B4(0x8F);
            if (o != NULL) {
                o->flags2C4 |= 0x00040000;
            }
        } else if (fn_800E2A20(e->value9C)) {
            fn_800E2A5C(e->value9C);
            GAME->flagsA80 |= 0x8000;
            GAME->flagsA80 |= 0x00060000;
            p->rotation190.y = 0.0f;
            p->value1DC = 0.0f;
            e->valueCE++;
        }
        break;
    case 1:
        fn_800067D0(0, 0x00080000, &p->position184, &p->rotation190, NULL, &p->position19C, NULL, 0);
        fn_800050EC(0, 0, 1);
        CAMERA_FROM_ANCHOR(7, , , )
        GW->value1B24 = 50.0f;
        GW->flagsA78 |= 0x08000000;
        GW->value1C00 = GW->value1BFC = 0.4f;
        e->valueCE++;
        break;
    case 2:
        fn_800067D0(0, 0x00080000, &p->position184, &p->rotation190, NULL, &p->position19C, NULL, 0);
        fn_800050EC(0, 0, 1);
        CAMERA_FROM_ANCHOR(7, , , )
        GW->value1B24 = 50.0f;
        GW->flagsA78 |= 0x08000000;
        GW->value1C00 = GW->value1BFC = 0.4f;
        if (e->sub92 > 2) {
            fn_800050EC(0, 0, 1);
            GAME->flagsA80 &= ~0x00040000;
            GW->cameraTarget1AF4.x = p->position19C.x;
            GW->cameraTarget1AF4.y = p->position19C.y + 170.0f;
            GW->cameraTarget1AF4.z = p->position19C.z + 150.0f;
            GW->cameraPos1B00.x = p->position19C.x - 150.0f;
            GW->cameraPos1B00.y = p->position19C.y - 20.0f;
            GW->cameraPos1B00.z = p->position19C.z - 100.0f;
            GW->value1B24 = 0.0f;
            GW->flagsA78 |= 0x08000000;
            GW->value1C00 = GW->value1BFC = 0.8f;
            e->valueCE++;
        }
        break;
    case 3:
        if (e->valueCC > 3) {
            fn_800050EC(0, 0, 1);
            CAMERA_FROM_ANCHOR(2, pos.x -= 0.0f;, , pos.z += 170.0f; pos.y -= 25.0f;)
            GW->value1B24 = 0.0f;
            GW->flagsA78 |= 0x08000000;
            GW->value1C00 = GW->value1BFC = 1.0f;
            fn_800F93A4(p, 0x37, 0, 1, 0x14);
            e->valueCE++;
        }
        break;
    case 4:
        if (--e->value9C < 0) {
            e->valueCE++;
        }
        break;
    case 5:
        if (e->stateCD > 0xC) {
            fn_80005108(0, 1);
            e->value9C = fn_800E28FC(0x04000000, 0xFF, 0, 0x3C, 0);
            p->flags2C4 |= 0x00040000;
            GW->entity0->flags2C4 |= 0x00040000;
            GAME->flagsA80 &= ~0x8000;
            e->valueCE++;
            GAME->flagsA98 &= ~0x400;
            GAME->flagsA98 &= ~0x100;
        }
        break;
    case 6:
        if (fn_800E2A20(e->value9C)) {
            fn_800E2A5C(e->value9C);
            e->state91++;
        }
        break;
    }
    if (e->stateCD <= 2) {
        cam->value18 = fn_800E91BC(&GAME->position1AB8, &GAME->position19E8);
    }
}

/* Keyed on the controller's stateCD and timer9E: scales up the kind 0x8E and 0x8F actors, moves a kind 2
   actor, raises entity0's alpha277, sets the camera and starts short fades in states 11 and 12. */
void fn_8012F444(Ctl *e) {
    GameVec3 pos;
    CamTarget *cam = GW->camera18;
    Block52490 *blk = &GW->block52490;
    Actor *p = PLAYER;
    Actor *a;
    Actor *o = NULL;
    Anchor *anchor;
    Effect *fx;

    if (e->stateCD <= 5) {
        GW->valueE0 = 0;
    }
    switch (e->stateCD) {
    case 0:
        fn_800F93A4(p, 0x37, 0, 0, 5);
        e->stateCD++;
        break;
    case 1:
        if (e->sub92 > 2) {
            fn_800F93A4(p, 0x77, 0, 1, 0x14);
            e->timer9E = 0x96;
            e->stateCD++;
        }
        break;
    case 2:
        if (e->valueCC > 3) {
            if (--e->timer9E == 10) {
                p->value2AC = lbl_802230B8[fn_80192A6C()].value16;
                p->value2B4 = lbl_802230B8[fn_80192A6C()].value0;
                p->value2BF = 1;
            }
            if (e->timer9E < 0 && e->valueCE > 3) {
                GAME->flagsA98 |= 0x500;
                fn_800F93A4(p, 0x2C, 0, 0, 10);
                p->value104 = 0.2f;
                p->flags17C |= 0x4000;
                p->flags17C &= ~0x10000;
                e->timer9E = 0x97;
                e->stateCD++;
            }
        }
        break;
    case 3:
        if (e->timer9E == 0x83) {
            p->value2AC = lbl_802230B8[fn_80192A6C()].value16;
            p->value2B4 = lbl_802230B8[fn_80192A6C()].value16;
            p->value2BF = 1;
        }
        if (e->timer9E <= 0x81) {
            blk->value8 = 7.0f;
            fn_80189A10(blk);
        }
        if (e->timer9E <= 0x63) {
            for (a = GW->actors8; a < &GW->actors8[GW->count3C]; a++) {
                if (a->kind94 == 0x8E && a->value78 < 15.0f) {
                    a->value78 += 0.25f;
                    a->value7C += 0.25f;
                    a->scale80 += 0.25f;
                }
                if (a->kind94 == 0x8F && a->value78 <= 24.0f) {
                    if (a->state95 == 0) {
                        a->rotation.y -= 0.47806847f;
                    } else {
                        a->rotation.y -= 0.13659099f;
                    }
                    a->value78 += 0.25f;
                    a->value7C += 0.25f;
                    a->scale80 += 0.25f;
                }
            }
        }
        if (--e->timer9E < 0) {
            e->timer9E = 0x51;
            e->stateCD++;
            fn_8018996C(p, 0xC);
        }
        break;
    case 4:
        if (--e->timer9E < 0) {
            GAME->flagsA98 |= 0x00100400;
            p->flags17C &= ~0x0001F800;
            p->flags17C |= 0x00600000;
            e->timer9E = 0x51;
            e->stateCD++;
        }
        break;
    case 5:
        if (e->timer9E == 0x28) {
            fn_800050EC(0, 0, 0);
            CAMERA_FROM_ANCHOR(2, , , pos.z += 130.0f;)
        }
        if (--e->timer9E < 0) {
            GAME->flagsA98 |= 0x00100400;
            p->flags17C &= ~0x00040000;
            p->flags17C |= 0x8E000000;
            e->timer9E = 0xA0;
            e->stateCD++;
        }
        break;
    case 6:
        if (e->timer9E == 0x6A) {
            fn_800050EC(0, 0, 0);
            CAMERA_FROM_ANCHOR(4, , , pos.z += 130.0f;)
            for (a = GW->actors8; a < &GW->actors8[GW->count3C]; a++) {
                if (a->kind94 == 0x8E || a->kind94 == 0x8F) {
                    fn_8019C7CC(a);
                }
            }
            o = fn_800F47C8(-1, 7, 2, 0, 0.0f, 0xFF, 12.0f, 12.0f, 48.0f, 0x202, p->group794);
            if (o != NULL) {
                o->flags8C |= 0x700;
                fn_800EA618(&o->unk250, p, 4);
                o->kind90 = 3;
                o->scale80 = o->value7C = o->value78 = 0.3f;
                o->rotation.z = 0.0f;
            }
        }
        if (--e->timer9E == 0x50) {
            o = fn_800F49B4(2);
            if (o != NULL) {
                o->flags8C |= 0x700;
                fn_800EA618(&o->unk250, p, 4);
                o->scale80 = o->value7C = o->value78 = 0.3f;
                o->rotation.z = 0.0f;
                o->velocity7AC.x = (0.0f - o->position.x) / 80.0f;
                o->velocity7AC.y = 1.0f;
                o->velocity7AC.z = (28.0f - o->position.z) / 80.0f;
                o->kind90 = 3;
            }
        }
        if (e->timer9E >= 1 && e->timer9E <= 0x4F) {
            o = fn_800F49B4(2);
            if (o != NULL) {
                o->rotation.z -= 0.31415927f;
                if (o->rotation.z <= -6.2831855f) {
                    o->rotation.z = 0.0f;
                }
                o->value78 += 0.3f / 80.0f;
                o->value7C += 0.3f / 80.0f;
                o->scale80 += 0.3f / 80.0f;
                o->velocity7AC.y -= 0.025f;
                o->position.x += o->velocity7AC.x;
                o->position.y += o->velocity7AC.y;
                if (o->position.y < 18.5f) {
                    o->position.y = 18.5f;
                }
                o->position.z += o->velocity7AC.z;
            }
        }
        if (e->timer9E < 0) {
            GAME->flagsA8C |= 0x8000;
            if (fn_800F49B4(2) != NULL) {
                GAME->flagsA98 |= 0x00100400;
                p->flags17C |= 0x50000000;
                p->flags17C &= ~0x00020000;
                o = fn_800F49B4(2);
                if (o != NULL) {
                    fn_8019C7CC(o);
                }
                e->timer9E = 0;
                GW->valueE0 = 0x1F4;
                fn_8018B57C(p, 1);
                GAME->flagsA98 &= ~0x8000;
                GAME->flagsA70 &= ~0x20;
                GAME->flagsA8C &= ~0x02000000;
                GW->entity0->flags8C |= 0x10;
                GW->entity0->flags178 &= ~0x00020000;
                GW->entity0->alpha277 = 1;
                p->flags17C &= ~0x01800000;
                p->flags17C |= 0x00600000;
                p->flags17C &= ~0x00180000;
                e->stateCD++;
                for (a = GW->actors8; a < &GW->actors8[GW->count3C]; a++) {
                    if (a->kind94 == 0x8D || a->kind94 == 0x8E || a->kind94 == 0x8F) {
                        fn_8019C7CC(a);
                    }
                }
            }
        }
        break;
    case 7:
        if (++e->timer9E == 0x1E) {
            GAME->flagsA98 |= 0x00100400;
            p->flags2C4 |= 0x00040000;
            GW->entity0->flags2C4 |= 0x00040000;
            fn_800050EC(0, 0, 0);
            CAMERA_FROM_ANCHOR(2, pos.x -= 160.0f;, pos.y -= 50.0f;, pos.z += 0.0f;)
        }
        if (e->timer9E == 0x3C) {
            GAME->flagsA98 |= 0x00100400;
            fn_800050EC(0, 0, 0);
            CAMERA_FROM_ANCHOR(2, pos.x += 80.0f;, pos.y += 100.0f;, pos.z += 150.0f;)
        }
        if (e->timer9E == 0x5A) {
            e->stateCD++;
        }
        break;
    case 8:
        GAME->flagsA98 |= 0x00100400;
        fn_800050EC(0, 0, 0);
        CAMERA_FROM_ANCHOR(2, , , pos.z += 160.0f;)
        GW->value52432 = 1;
        e->stateCD++;
        break;
    case 9:
        GAME->flagsA80 &= ~0x00040000;
        GW->entity0->alpha277 += 2;
        if (GW->entity0->alpha277 == 0xFD) {
            e->stateCD++;
        }
        break;
    case 10:
        GW->entity0->flags8C &= ~0x10;
        GW->entity0->flags178 |= 0x00020000;
        fx = fn_800C503C(0x125, 0, p->value84, 3);
        if (fx != NULL) {
            fx->value10C = 0x01040100;
            fx->value98 = 2.0f;
            fx->value228 = 480.0f;
            e->value158 = fx;
        }
        fn_800F93A4(p, 0x2D, 0, 0, 0x14);
        fn_8018996C(p, 0xB);
        p->value104 = 0.5f;
        p->flags17C |= 0x00900000;
        p->flags17C &= ~0x01000000;
        p->flags17C &= ~0x00600000;
        p->flags17C &= ~0x00080000;
        fn_800050EC(0, 0, 1);
        fn_80004FF8(830.0f, 120.0f, 4205.0f, 0.85f, 6.21f, 181.0f);
        U8AT(p, 0x10E4) = 1;
        GW->valueE0 = (f32)GW->valueE2 * 0.8f;
        e->timer9E = 0x82;
        e->stateCD++;
        break;
    case 11:
        GAME->flagsA98 |= 0x400;
        if (--e->timer9E == 0x46) {
            o = fn_800F47C8(-1, 7, 1, 1, 0.0f, 0xFF, 0.0f, 0.0f, 0.0f, 0x202, p->group794);
            if (o != NULL) {
                fn_800EA618(&o->unk250, p, 4);
                o->flags2C4 |= 0x00040000;
            }
        }
        if (e->timer9E == 0x2E || e->timer9E == 0x32 || e->timer9E == 0x36) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
        }
        if (e->timer9E < 0) {
            fn_800F93A4(p, 0x2E, 0, 0, 0x14);
            e->timer9E = 0xA0;
            fn_800050EC(0, 0, 1);
            fn_80004FF8(820.0f, 120.0f, 4215.0f, 0.46f, 6.32f, 160.0f);
            e->stateCD++;
        }
        break;
    case 12:
        if (--e->timer9E == 0x6E) {
            fn_8018996C(p, 0xD);
        }
        if (e->timer9E == 0x28 || e->timer9E == 0x24 || e->timer9E == 0x20) {
            fn_800E28FC(0x14000000, 0, -1, 4, 0);
            cam->value18 = -0.1f;
            cam->position.x = -45.0f;
            cam->position.y = 40.0f;
            cam->position.z = 118.0f;
        }
        if (e->timer9E < 0) {
            fn_800F93A4(p, 0, 0, 0, 0x14);
            e->stateCD++;
        }
        break;
    }
    if (e->stateCD <= 10 && !(GW->flagsA9C & 0x00100000)) {
        GAME->flagsA98 &= ~0x400;
    }
    if (e->stateCD > 3) {
        if (cam->value18 > 0.0017453293f) {
            cam->value18 -= 0.0017453293f;
        } else if (cam->value18 < -0.0017453293f) {
            cam->value18 += 0.0017453293f;
        }
    }
}

/* Keyed on the controller's valueCC: state 0 waits until stateCD passes 1, state 1 until timerA0 runs
   out, state 2 sets the camera from the kind-6 object when timerA0 reaches 40 and updates that object
   when it runs out (the field writes there are not covered by the NULL test, as in the original), and
   state 3 sets the camera from the player when timerA0 reaches 140. */
void fn_80130368(Ctl *e) {
    Actor *p = PLAYER;
    Actor *o;

    switch (e->valueCC) {
    case 0:
        if (e->stateCD > 1) {
            e->timerA0 = 420;
            e->valueCC++;
        }
        break;
    case 1:
        if (--e->timerA0 < 0) {
            e->timerA0 = 420;
            e->valueCC++;
        }
        break;
    case 2:
        if (--e->timerA0 == 40) {
            o = fn_8009F844(6);
            if (o != NULL) {
                fn_800050EC(0, 0, 0);
                GW->cameraTarget1AF4 = o->position;
                GW->cameraTarget1AF4.y += 100.0f;
                GW->cameraPos1B00 = o->position;
                GW->cameraPos1B00.x += 50.0f;
                GW->cameraPos1B00.z -= 100.0f;
                GW->value1B24 = 210.0f;
                GW->flagsA78 |= 0x08000000;
                GW->value1C00 = GW->value1BFC = 0.8f;
            }
        }
        if (e->timerA0 < 0) {
            e->timerA0 = 230;
            o = fn_8009F844(6);
            if (o != NULL) {
                fn_800A42C4(o, 0x2C, 0, 0, 5);
            }
            o->value104 = 0.2f;
            o->flags17C |= 0x00800000;
            o->flags17C &= ~0x01000000;
            e->valueCC++;
        }
        break;
    case 3:
        if (--e->timerA0 == 140) {
            fn_800050EC(0, 0, 1);
            GW->cameraTarget1AF4.x = p->position19C.x;
            GW->cameraTarget1AF4.y = p->position19C.y + 170.0f;
            GW->cameraTarget1AF4.z = p->position19C.z + 150.0f;
            GW->cameraPos1B00.x = p->position19C.x - 150.0f;
            GW->cameraPos1B00.y = p->position19C.y - 20.0f;
            GW->cameraPos1B00.z = p->position19C.z - 100.0f;
            GW->value1B24 = 0.0f;
            GW->flagsA78 |= 0x08000000;
            GW->value1C00 = GW->value1BFC = 0.8f;
        }
        if (e->timerA0 < 0) {
            e->valueCC++;
        }
        break;
    case 4:
        break;
    }
}
