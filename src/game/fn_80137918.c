#include "game.h"

/* The entity fields this function touches, by offset. positionA0 is not one of them: it belongs to the
   nodes fn_8019D610 returns, which share this type here. */
typedef struct Actor {
    u8 pad0[0x6C];
    f32 value6C;
    f32 value70;
    f32 value74;
    f32 value78;
    f32 value7C;
    f32 scale80;
    u32 value84;
    u8 pad88[0x8C - 0x88];
    u32 flags8C;
    u8 pad90[0xA0 - 0x90];
    GameVec3 positionA0;
    u8 padAC[0x178 - 0xAC];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    f32 value190;
    f32 angle194;
    u8 pad198[0x277 - 0x198];
    u8 alpha277;
    u8 pad278[0x2C4 - 0x278];
    u32 flags2C4;
    u8 pad2C8[0x2D4 - 0x2C8];
    f32 referenceY;
    u8 pad2D8[0x2EC - 0x2D8];
    f32 angle2EC;
    u8 pad2F0[0x831 - 0x2F0];
    u8 value831;
    u8 pad832[0x105E - 0x832];
    u8 value105E;
} Actor;

/* The objects fn_800C503C and fn_800C5228 return. */
typedef struct Object {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    f32 value9C;
    u8 padA0[0x10C - 0xA0];
    u32 flags10C;
} Object;

typedef struct Scene {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 timer9C;
    s16 timer9E;
    u8 padA0[0xB0 - 0xA0];
    f32 stepB0;
    GameVec3 targetB4;
    u8 padC0[0xD8 - 0xC0];
    Actor *partD8;
    u8 padDC[0x158 - 0xDC];
    Object *object158;
    u8 pad15C[0x198 - 0x15C];
    s32 slot198; /* index fn_800E28FC returns */
} Scene;

/* Words of Game that game.h does not name. */
typedef struct GameWords {
    Actor *actor0;
    u8 pad4[0xE0 - 4];
    s16 valueE0;
    u8 padE2[0xF4 - 0xE2];
    u32 flagsF4;
    u8 padF8[0x100 - 0xF8];
    u32 flags100;
    u32 flags104;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)
#define PLAYER ((Actor *)&lbl_802C6280)

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
Actor *fn_8009F844(s32);
void fn_8009FC80(void);
Object *fn_800C503C(s32, s32, u32, s32);
Object *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
f32 fn_800E91BC(const GameVec3 *, const GameVec3 *);
Actor *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800F93A4(Actor *, s32, s32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A0E4(s32, s32);
void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8018A344(s32, s32);
void fn_8018A744(void *, s32);
void fn_8018B500(s32, s32, s32);
void fn_8019C7CC(void *);
void fn_8019CF9C(void *);
Actor *fn_8019D610(u32, s32);
void fn_8019D768(GameVec3, GameVec3 *);

/* A scene's state machine on state91, 0 to 8: state 1 sets the player's position and creates the part whose alpha
   state 3 raises, states 4 and 5 place an object from the position of one on the player's 0x84 link chain,
   and state 8 hands the part and the scene to fn_8019C7CC and fn_8019CF9C. */
void fn_80137918(Scene *e) {
    GameVec3 out;
    GameRecord2C *record = lbl_803381B0->records18;
    GameVec3 start = {0.0f, -199.5f, 7150.0f};
    Actor *player = PLAYER;
    Actor *actor = NULL; /* start value never read; the original clears it here too */
    Actor *part = e->partD8;
    Actor *model;
    Object *o;

    switch (e->state91) {
    case 0:
        if (!fn_8009F844(6)) {
            fn_8018A344(1, 0);
            GAME_WORDS->valueE0 = 500;
            lbl_803381B0->flagsA8C |= 0x02000000;
            e->slot198 = fn_800E28FC(0x04000000, 0, 0xFF, 10, 0);
            e->timer9E = 20;
            e->state91++;
        }
        break;
    case 1:
        if (--e->timer9E < 10) {
            fn_800FE8C0(player, 6, 0);
            player->position184 = start;
            player->referenceY = start.y;
            player->angle2EC = player->angle194 = 0.0f;
            fn_800F93A4(player, 0x37, 0, 1, 0);
            fn_800050EC(0, 1, 0);
        }
        if (e->timer9E < 0 && fn_800E2A20(e->slot198)) {
            part = fn_800F47C8(-1, 0x307, 0x8D, 1, 0, 0.0f, -15.0f, 1.0f, 1.0f, 0x202, 0);
            if (part != NULL) {
                part->value78 = part->value7C = part->scale80 = 1.2f;
                part->value6C = -0.5f;
                part->value70 = 0.21f;
                part->value74 = 0.23f;
                part->flags8C |= 0x10;
                part->alpha277 = 1;
                e->partD8 = part;
            }
            fn_8009F65C(1);
            lbl_803381B0->flagsA80 |= 0x8000;
            lbl_803381B0->flagsA80 |= 0x30000;
            fn_800E2A5C(e->slot198);
            e->timer9C = 0;
            e->timer9E = 0;
            e->state91++;
        }
        break;
    case 2:
        lbl_803381B0->flagsA80 &= ~0x10000;
        model = fn_8019D610(player->value84, 7);
        e->targetB4 = model->positionA0;
        e->targetB4.z -= 10.0f;
        fn_800050EC(0, 0, 1);
        e->stepB0 = 4.233333f;
        e->timer9C = 100;
        e->state91++;
        break;
    case 3:
        if (e->timer9C < 60 && part->alpha277 < 254.0f - e->stepB0) {
            part->alpha277 += e->stepB0;
        }
        fn_80004FF8(e->targetB4.x, e->targetB4.y, e->targetB4.z, -0.1f, -1.64f, 60.0f);
        record->value18 = fn_800E91BC(&lbl_803381B0->position1AB8, &lbl_803381B0->position19E8);
        if (--e->timer9C < 0) {
            lbl_803381B0->flagsA80 |= 0x8000;
            fn_800E2A5C(e->timer9E);
            player->flags2C4 &= ~0x40000;
            GAME_WORDS->actor0->flags2C4 &= ~0x40000;
            e->state91++;
        }
        break;
    case 4:
        o = fn_800C503C(0x103, 0, player->value84, 0);
        if (o != NULL) {
            o->flags10C = 0x01040100;
            o->value98 = 3.5f;
        }
        model = fn_8019D610(player->value84, 7);
        out = model->positionA0;
        out.x -= 40.0f;
        out.y -= 20.0f;
        fn_8019D768(out, &out);
        o = fn_800C5228(0x22C, 1, &out, 0x11);
        if (o != NULL) {
            o->value9C = 0.1f;
            o->value98 = 1.0f;
            e->timer9C = 40;
            e->object158 = o;
            e->state91++;
        }
        break;
    case 5:
        model = fn_8019D610(player->value84, 7);
        out = model->positionA0;
        fn_8019D768(out, &out);
        out.x -= 40.0f;
        out.y -= 20.0f;
        e->object158->position = out;
        if (--e->timer9C < 0) {
            e->state91++;
        }
        break;
    case 6:
        if (!(GAME_WORDS->flags104 & 0x08000000) && !(lbl_803381B0->flagsA8C & 0x4000)) {
            e->state91 = 8;
        } else {
            fn_8012A1C0(0);
            e->state91++;
        }
        /* fall through */
    case 7:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 1);
            e->state91 = 8;
        }
        break;
    case 8:
        fn_8009FC80();
        fn_8018A744(e, 0);
        GAME_WORDS->flags100 |= 0x40000000;
        GAME_WORDS->flagsF4 |= 1;
        if (!(GAME_WORDS->flags104 & 0x08000000) && !(lbl_803381B0->flagsA8C & 0x4000)) {
            actor = fn_8009F3C4(-1, 0x6B707, 0, 0, 0, 3.1415927f, -300.0f, player->position184.y - 150.0f,
                                player->position184.z + 150.0f, 0x100211, player->value831, 0);
            if (actor != NULL) {
                actor->flags178 |= 0x10000;
                actor->value105E = 0;
            }
            fn_8018B500(0x11A, 3, 1);
            fn_800FE8C0(player, 6, 0);
            lbl_803381B0->flagsA80 |= 0x8000;
        } else {
            fn_800FE8C0(player, 1, 0);
            fn_8018A744(e, 0);
            lbl_803381B0->flagsA8C &= ~0x08000000;
        }
        fn_8019C7CC(part);
        fn_8019CF9C(e);
        break;
    }
}
