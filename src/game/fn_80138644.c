/* A stage script's controller and its camera part.
   fn_80138644 steps the controller's state byte 0x91: state 1 sets up the player, state 2 calls the five parts of the
   script until fn_8018AC50 returns nonzero or a part advances the state, and state 3 clears the block at Game+0x1CBC
   and places the entity fn_8009F844(2) returns, or calls fn_8009F3C4 if there is none.
   fn_801389C4 is keyed on the state byte 0xCE: it sets the camera words at Game+0x1AF4, 0x1B00, 0x1B24 and 0x1B28
   and the first record at Game+0x18, from fixed positions, the player's position and the entity fn_8009F844(2)
   returns. */
#include "game.h"

/* The entity fields this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    u8 pad6C[0x70 - 0x6C];
    f32 angle70;
    u8 pad74[0x8C - 0x74];
    u32 flags8C;
    u8 pad90[0x104 - 0x90];
    f32 value104;
    u8 pad108[0x184 - 0x108];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x2D4 - 0x198];
    f32 value2D4;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 value2EC;
    u8 pad2F0[0x7A8 - 0x2F0];
    u32 flags7A8;
} Actor;

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92;
    u8 count93;
    u8 pad94[0x9C - 0x94];
    s16 timer9C;
    s16 value9E;
    s16 valueA0;
    s16 timerA2;
    u8 padA4[0xA8 - 0xA4];
    f32 valueA8;
    f32 stepAC;
    u8 padB0[0xCC - 0xB0];
    u8 countCC;
    u8 padCD;
    u8 stateCE;
    u8 padCF[0x198 - 0xCF];
    s32 value198;
    u8 pad19C[0x1A4 - 0x19C];
    s16 counter1A4;
    u8 pad1A6[0x1A8 - 0x1A6];
    s16 value1A8;
    s16 value1AA;
} Ctl;

/* The record Game+0x20 points at. */
typedef struct {
    u8 pad0[0x8C];
    s32 value8C;
} Record20;

/* The block at Game+0xDF20: a flag word and a position on the screen, set by fn_8019D768. */
typedef struct {
    u32 flags;
    GameVec3 position;
    u8 pad10[0xD0 - 0x10];
    u8 valueD0;
} Marker;

/* The words of Game this file touches, by offset; game.h names only some of them. */
typedef struct {
    u8 pad0[0x18];
    GameRecord2C *records18;
    u8 pad1C[0x20 - 0x1C];
    Record20 *record20;
    u8 pad24[0x118 - 0x24];
    u32 flags118;
    u8 pad11C[0xA70 - 0x11C];
    u32 flagsA70;
    u8 padA74[0xA78 - 0xA74];
    u32 flagsA78;
    u8 padA7C[0xA98 - 0xA7C];
    u32 flagsA98;
    u8 padA9C[0x1AF4 - 0xA9C];
    GameVec3 cameraTarget1AF4;
    GameVec3 cameraPos1B00;
    u8 pad1B0C[0x1B24 - 0x1B0C];
    f32 value1B24;
    f32 value1B28;
    u8 pad1B2C[0x1BFC - 0x1B2C];
    f32 value1BFC;
    f32 value1C00;
    u8 pad1C04[0x1CBC - 0x1C04];
    u8 block1CBC[0x110];
    u8 pad1DCC[0xDF20 - 0x1DCC];
    Marker markerDF20;
    u8 padDFF4[0x52488 - 0xDFF4];
    void *value52488;
} GameWords;
#define GW ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void memset();
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
Actor *fn_8009F844(s32);
void fn_8009F984(s32);
void fn_800D8464(Actor *, s32);
void fn_800E2A5C(s32);
s32 fn_800E348C(Actor *, s32, s32, s32, s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_800FE8C0(Actor *, s32, s32);
s32 fn_8011825C(s32);
s32 fn_80120964(void);
void fn_8012A1C0(s32);
void fn_8012A368(s32);
void fn_801389C4(Ctl *);
void fn_80139298(Ctl *);
void fn_80139440(Ctl *);
void fn_801399C8(Ctl *);
void fn_8013A5B8(Ctl *);
s32 fn_8018A344(s32, s32);
void fn_8018A744(Ctl *, s32);
s32 fn_8018AC50(Ctl *, GameVec3 *, GameVec3 *);
void fn_8018B500(s32, s32, s32);
void fn_8019CAC0(void *);
void fn_8019CF9C(Ctl *);
void fn_8019D768(GameVec3, GameVec3 *);

void fn_80138644(Ctl *e) {
    Record20 *record = GW->record20;
    GameVec3 playerPosition = {0.0f, -1400.0f, 4525.0f};
    GameVec3 playerAngle = {0.0f, GAME_PI, 0.0f};
    GameVec3 position = {0.0f, -1350.0f, 2800.0f};
    Actor *player = PLAYER;
    Actor *a;

    switch (e->state91) {
    case 0:
        if (GW->flags118 & 0x80000000) {
            fn_80005378(2, 300, 5.0f);
            e->state91++;
        }
        break;
    case 1:
        fn_8012A1C0(0);
        fn_8018A344(1, 0);
        fn_800D8464(player, fn_8011825C(8));
        fn_8012A368(0x33);
        fn_800F93A4(player, 0, 0, 1, 15);
        player->angle194 = 0.0f;
        player->value2EC = 0.0f;
        e->state91++;
        /* fall through */
    case 2:
        if ((GW->flags118 & 0x80000000) && fn_8018AC50(e, &playerPosition, &playerAngle)) {
            e->state91 = 3;
            break;
        }
        fn_801389C4(e);
        fn_80139298(e);
        fn_80139440(e);
        fn_8013A5B8(e);
        fn_801399C8(e);
        if (e->countCC > 3) {
            e->counter1A4++;
        }
        break;
    case 3:
        if (e->value1AA != 0) {
            fn_800E2A5C(e->value198);
        }
        fn_80120964();
        fn_8019CAC0(GW->value52488);
        fn_8009F65C(1);
        fn_8009F984(0);
        memset(GW->block1CBC, 0, sizeof(GW->block1CBC));
        player->flags8C &= ~0x00800000;
        fn_800FE8C0(player, 1, 0);
        GW->flags118 &= 0x1FFFFFFF;
        a = fn_8009F844(2);
        if (a != NULL) {
            a->position184 = position;
            a->value2D4 = a->position184.y = position.y;
            a->value2EC = 0.0f;
            a->angle70 = 0.0f;
            a->angle194 = 0.0f;
            a->flags8C &= ~0x00800000;
            fn_800FE8C0(a, 1, 0);
            a->flags7A8 |= 1;
        } else {
            fn_8009F3C4(-1, 0x6B707, 2, 0, 0xFF, -1.5707964f, 55.0f, -1350.0f, 2800.0f, 0x300201, 0xFF, 0);
        }
        record->value8C = 3;
        fn_8018B500(0x25, 3, 1);
        GW->flags118 |= 0x08000000;
        fn_8018A744(e, 0);
        fn_800FE8C0(player, 1, 6);
        GW->flagsA70 |= 0x08000000;
        fn_8019CF9C(e);
        e->state91++;
        break;
    }
}

void fn_801389C4(Ctl *e) {
    GameVec3 cameraPos = {5400.0f, -1390.0f, 11120.0f};
    GameVec3 cameraTarget = {5678.0f, -1130.0f, 10990.0f};
    GameRecord2C *cam = GW->records18;
    Marker *marker = &GW->markerDF20;
    Actor *player = PLAYER;
    Actor *a;

    switch (e->stateCE) {
    case 0:
        GW->flagsA78 &= ~0x08000000;
        fn_800050EC(0, 0, 1);
        GW->cameraTarget1AF4 = cameraTarget;
        GW->cameraPos1B00 = cameraPos;
        GW->value1B24 = 0.0f;
        e->stateCE++;
        break;
    case 1:
        if (GW->flags118 & 0x20000000) {
            GW->flagsA78 &= ~0x08000000;
            if (e->count93 > 1) {
                e->timer9C = 0x104;
                e->stateCE++;
            }
        }
        break;
    case 2:
        GW->cameraTarget1AF4.y += 2.0f;
        GW->cameraPos1B00.y += 2.0f;
        GW->cameraPos1B00.x -= 1.0f;
        GW->cameraPos1B00.z += 0.05f;
        GW->value1B28 += 0.05f;
        if (--e->timer9C < 0) {
            e->stateCE++;
            e->valueA8 = GW->value1B28;
            e->stepAC = 0.0f;
        }
        break;
    case 3:
        if (e->count93 > 4) {
            cam->value18 = GAME_PI;
            a = fn_8009F844(2);
            if (a != NULL) {
                if (e->valueA0 == 0xAF) {
                    fn_800E348C(a, 10, 0, 0, 11);
                    a->value104 = 0.4f;
                    a->angle194 += 0.7853982f;
                }
                if (e->valueA0 == 0x73) {
                    fn_800E348C(a, 1, 0, 1, 8);
                    a->value104 = 1.0f;
                }
                if (e->valueA0 > 0xB9) {
                    GameVec3 pos;

                    GW->flagsA98 |= 0x100;
                    marker->flags |= 1;
                    pos = a->position;
                    pos.y += 100.0f;
                    fn_8019D768(pos, &marker->position);
                    if (GW->markerDF20.valueD0 == 0) {
                        GW->markerDF20.valueD0 = 4;
                    } else {
                        GW->markerDF20.valueD0 = 0;
                    }
                    e->stepAC += 0.18f;
                    if (GW->value1B28 > 20.0f) {
                        GW->value1B28 -= e->stepAC;
                    }
                } else if (e->valueA0 > 0xAA) {
                    e->stepAC -= 0.18f;
                    if (GW->value1B28 > 20.0f) {
                        GW->value1B28 -= e->stepAC;
                    }
                } else if (e->valueA0 == 0x1F) {
                    GW->flagsA98 &= ~0x100;
                    marker->flags &= ~1;
                    e->stepAC = 0.0f;
                } else if (e->valueA0 >= 0x10 && e->valueA0 <= 0x1D) {
                    e->stepAC += 0.08f;
                    if (GW->value1B28 < 45.0f) {
                        GW->value1B28 += e->stepAC;
                    }
                } else if (e->valueA0 >= 1 && e->valueA0 <= 0xE) {
                    e->stepAC -= 0.08f;
                    if (GW->value1B28 < 45.0f) {
                        GW->value1B28 += e->stepAC;
                    }
                }
                if (e->countCC > 1) {
                    e->stateCE++;
                }
            }
            if (e->valueA0 == 0x96) {
                fn_80005378(2, 0x28, 20.0f);
            }
        }
        break;
    case 4:
        if (e->countCC > 1) {
            a = fn_8009F844(2);
            if (a != NULL) {
                GW->value1C00 = 0.8f;
                GW->flagsA78 |= 0x08000000;
                GW->cameraTarget1AF4 = a->position;
                GW->cameraTarget1AF4.y += 80.0f;
                GW->cameraPos1B00.y = a->position.y;
            }
            GW->cameraPos1B00.z += 3.0f;
            cam->value18 = -((f32)(0x5A - e->valueA0) * GAME_PI / 180.0f);
            if (e->value9E < 0) {
                GW->cameraTarget1AF4.x += 100.0f;
                GW->cameraPos1B00.x += 200.0f;
                GW->flagsA78 &= ~0x08000000;
                e->stateCE++;
            }
        }
        break;
    case 5:
        if (e->value1A8 != 0) {
            fn_800050EC(0, 0, 0);
            GW->cameraTarget1AF4.x = player->position.x - 30.0f;
            GW->cameraTarget1AF4.y = player->position.y + 80.0f;
            GW->cameraTarget1AF4.z = player->position.z;
            GW->cameraPos1B00.x = 5465.0f;
            GW->cameraPos1B00.y = player->position.y + 20.0f;
            GW->cameraPos1B00.z = 11045.0f;
            GW->value1B28 = e->valueA8;
            cam->value18 = 3.0717797f;
            e->stateCE++;
        }
        break;
    case 6:
        if (e->countCC <= 8) {
            fn_800050EC(0, 0, 1);
            GW->cameraPos1B00.z += 0.05f;
        } else if (e->countCC > 9) {
            fn_800050EC(0, 0, 0);
            GW->value1B28 = 35.0f;
        }
        if (e->countCC > 10) {
            fn_800050EC(0, 0, 1);
            e->timerA2 = 0;
            e->stateCE++;
        }
        break;
    case 7:
        fn_800050EC(0, 0, 1);
        GW->flagsA78 |= 0x08000000;
        GW->value1BFC = 4.0f;
        GW->value1C00 = 4.0f;
        GW->value1B24 = 0.0f;
        GW->cameraTarget1AF4.x = 5190.0f;
        GW->cameraTarget1AF4.y = -1145.0f;
        GW->cameraTarget1AF4.z = 11055.0f;
        GW->cameraPos1B00.x = 4994.0f;
        GW->cameraPos1B00.y = -1208.0f;
        GW->cameraPos1B00.z = 11325.0f;
        a = fn_8009F844(2);
        if (a != NULL) {
            a->position184.y = -1225.0f;
        }
        e->stateCE++;
        break;
    case 8:
        if (GW->value1B28 <= e->valueA8) {
            GW->value1B28 += e->valueA8 / 320.0f;
        }
        if (++e->timerA2 < 0xB0) {
            cam->value18 += 0.011899972f;
        } else {
            e->timerA2 = 0x21C;
            e->stateCE++;
        }
        break;
    case 9:
        if (--e->timerA2 < 0) {
            fn_800050EC(0, 0, 1);
            a = fn_8009F844(2);
            if (a != NULL) {
                GW->cameraTarget1AF4 = a->position;
                GW->cameraTarget1AF4.x += 100.0f;
                GW->cameraTarget1AF4.y += 100.0f;
                GW->cameraPos1B00 = a->position;
                GW->cameraPos1B00.x += 200.0f;
                GW->cameraPos1B00.y += 80.0f;
                GW->value1B24 = 280.0f;
                e->stateCE++;
            }
        }
        break;
    }
}
