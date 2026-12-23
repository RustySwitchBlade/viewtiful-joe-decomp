#include "game.h"

/* The objects this function creates, and the player; only the fields touched here are named. */
typedef struct Part {
    u8 pad0[0x78];
    f32 value78;
    u8 pad7C[0x80 - 0x7C];
    f32 scale80;
    u8 pad84[0x8C - 0x84];
    u32 flags8C;
    u8 pad90[0xA4 - 0x90];
    f32 stepA4;
    f32 stepA8;
    f32 stepAC;
    u8 padB0[0x184 - 0xB0];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x277 - 0x19C];
    u8 alpha277;
    u8 pad278[0x794 - 0x278];
    s8 group794;
    u8 pad795[0x7A8 - 0x795];
    u32 flags7A8;
    u8 pad7AC[0xB28 - 0x7AC];
    struct Part *linkB28;
} Part;

typedef struct Scene {
    u8 pad0[0x90];
    u8 kind90;
    u8 state91;
    u8 pad92[0xD8 - 0x92];
    Part *parts[3];
    Part *actorE4;
} Scene;

/* A word of Game that game.h does not name. */
typedef struct GameWords {
    u8 pad0[0xAC0];
    u32 flagsAC0;
} GameWords;
#define GAME_WORDS ((GameWords *)lbl_803381B0)

void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Part *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
void fn_8009F65C(s32);
void *fn_8009F844(s32);
void fn_8009FEC0(s32, s32, s32);
s32 fn_800A42C4(Part *, s32, s32, s32, s32);
Part *fn_800F47C8(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32);
void fn_800FE8C0(void *, s32, s32);
void fn_8012A1C0(s32);
void fn_8018A344(s32, s32);

/* Does nothing while fn_8009F844(6) returns non-NULL. State 0 sets two Game flags and makes a run of
   fn_8009FEC0 calls. State 1 creates the three parts and the actor, trying again on the next call for any
   that is missing; when all four exist it sets kind90 to 1 and state91 to 0. */
void fn_801430EC(Scene *e) {
    GameVec3 out;
    GameVec3 pos;
    Part *player = (Part *)&lbl_802C6280;
    Part *o;
    Part *actor;

    if (fn_8009F844(6) != NULL) {
        return;
    }
    switch (e->state91) {
    case 0:
        fn_8009F65C(1);
        GAME_WORDS->flagsAC0 |= 0x40000000;
        lbl_803381B0->flagsA8C |= 0x02000000;
        fn_8018A344(1, 3);
        fn_8009FEC0(6, 3, 6);
        fn_8009FEC0(0x2A, 3, 6);
        fn_8009FEC0(0x2B, 3, 6);
        fn_8009FEC0(0x88, 3, 6);
        fn_8009FEC0(0x2F, 4, 4);
        fn_8009FEC0(0x88, 4, 4);
        fn_8009FEC0(0x87, 4, 4);
        fn_8009FEC0(0x26, 4, 4);
        e->state91++;
        break;
    case 1:
        pos = player->position184;
        pos.y = 110.0f;
        pos.z = 7900.0f;
        if (e->parts[0] == NULL) {
            fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
            o = fn_800F47C8(-1, 7, 0x87, 0, 0xFF, 0.0f, out.x, out.y, out.z, 0x202, 0);
            if (o != NULL) {
                o->stepA8 = o->stepA4 = -0.01f;
                o->stepAC = 1.0f;
                o->flags8C |= 0x10;
                o->alpha277 = 1;
                o->scale80 = o->value78 = 0.8f;
                e->parts[0] = o;
            }
        }
        if (e->parts[1] == NULL) {
            fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
            o = fn_800F47C8(-1, 7, 0x88, 0, 0xFF, 0.0f, out.x, out.y, out.z, 0x202, 0);
            if (o != NULL) {
                o->stepA8 = -0.005f;
                o->stepAC = 1.0f;
                o->flags8C |= 0x10;
                o->alpha277 = 1;
                e->parts[1] = o;
                o->scale80 = o->value78 = 0.78f;
            }
        }
        if (e->parts[2] == NULL) {
            fn_800067D0(player->group794, 0x80000, &pos, &player->rotation190, NULL, &out, NULL, 0);
            o = fn_800F47C8(-1, 7, 0x88, 1, 0xFF, 0.0f, out.x, out.y, out.z, 0x202, 0);
            if (o != NULL) {
                o->stepA4 = 0.002f;
                o->stepA8 = -0.001f;
                o->stepAC = 1.0f;
                o->flags8C |= 0x10;
                o->alpha277 = 1;
                e->parts[2] = o;
                o->scale80 = o->value78 = 0.76f;
            }
        }
        if (e->actorE4 == NULL) {
            actor = fn_8009F3C4(-1, 0x6B707, 6, 0, 0xFF, -1.88f, 0.0f, 110.0f, 7900.0f, 0x100201, 0xFF, 0);
            if (actor != NULL) {
                fn_800A42C4(actor, 0x80000004, 0, 1, 0);
                fn_800FE8C0(actor, 6, 0);
                actor->flags8C &= ~4;
                actor->flags7A8 |= 0x20;
                actor->linkB28->flags8C &= ~4;
                e->actorE4 = actor;
            }
        }
        if (e->parts[0] != NULL && e->parts[1] != NULL && e->parts[2] != NULL && e->actorE4 != NULL) {
            fn_8012A1C0(0);
            e->kind90 = 1;
            e->state91 = 0;
        }
        break;
    }
}
