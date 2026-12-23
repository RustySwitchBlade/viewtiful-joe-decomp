/* fn_8019A054: handler 0 of the table fn_8019A01C calls through, a three-state step keyed on state91. 0 and 1
   pass index 0 to fn_8012A1C0, wait for fn_8012A200 and call fn_8012A0E4. 2 zeroes two angles of the player,
   creates an entity and a sprite, sets flags of the player and Game, and moves state90 on. */
#include "game.h"

/* The object an entity keeps at 0x774. */
typedef struct {
    u8 pad0[0xD0];
    u32 flagsD0;
} ActorObject;

/* The entity fields this function uses. */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x178 - 0x90];
    u32 flags178;
    u8 pad17C[0x184 - 0x17C];
    GameVec3 position184;
    u8 pad190[4];
    f32 angle194;
    u8 pad198[0x2C4 - 0x198];
    u32 flags2C4;
    u8 pad2C8[0x2EC - 0x2C8];
    f32 angle2EC;
    u8 pad2F0[0x774 - 0x2F0];
    ActorObject *object774;
    u8 pad778[0xFAC - 0x778];
    s16 valueFAC;
} Actor;
#define PLAYER ((Actor *)&lbl_802C6280)

/* A sprite (fn_800C5228). */
typedef struct {
    u8 pad0[0x98];
    f32 value98;
    u8 pad9C[0x22C - 0x9C];
    u32 flags22C;
} Sprite;

/* The controller's fields this function uses. */
typedef struct {
    u8 pad0[0x90];
    u8 state90;
    u8 state91;
    u8 pad92[0x9C - 0x92];
    s16 value9C;
    u8 pad9E[0xD8 - 0x9E];
    Actor *actorD8;
    u8 padDC[0x158 - 0xDC];
    Sprite *sprite158;
    u8 pad15C[0x198 - 0x15C];
    s32 value198;
} Ctl;

/* The fields of Game this function uses. */
typedef struct {
    Actor *actor0;
    u8 pad4[0xF4 - 4];
    u32 flagsF4;
    u8 padF8[0xA70 - 0xF8];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xA98 - 0xA84];
    u32 flagsA98;
    u8 padA9C[0xDF20 - 0xA9C];
    u32 flagsDF20;
} GameWork;
#define GAME ((GameWork *)lbl_803381B0)

void fn_8012A1C0(s32);
s32 fn_8012A200(s32);
void fn_8012A0E4(s32, s32);
void fn_800A0094(s32, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
void fn_801AF594(s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Sprite *fn_800C5228(s32, s32, GameVec3 *, s32);
void fn_8019A968(void);
void fn_800FE8C0(Ctl *, s32, s32);

void fn_8019A054(Ctl *e) {
    GameVec3 pos = {256.0f, 224.0f, 0.0f};
    Actor *player = PLAYER;
    Actor *o;
    Sprite *s;

    GAME->flagsA80 |= 0x1000;
    switch (e->state91) {
    case 0:
        fn_8012A1C0(0);
        e->state91++;
        /* fall through */
    case 1:
        if (fn_8012A200(0)) {
            fn_8012A0E4(0, 6);
            e->state91++;
        }
        break;
    case 2:
        player->angle2EC = player->angle194 = 0.0f;
        GAME->flagsA70 |= 0x08000000;
        player->flags2C4 |= 0x40000;
        GAME->actor0->flags2C4 |= 0x40000;
        player->object774->flagsD0 |= 0x1000;
        fn_800A0094(0x11D, 6);
        fn_800A0094(0x120, 2);
        fn_800A0094(0x126, 2);
        fn_800A0094(0x107, 6);
        e->value198 = fn_800E28FC(0x04000000, 0, 0xFF, 0x14, 0);
        fn_801AF594(4);
        o = fn_8009F3C4(-1, 0x6B707, 0x4C, 0, 0xFF, 3.1415927f, -300.0f, player->position184.y - 120.0f,
                        player->position184.z + 145.0f, 0x100511, 0xFF, 0);
        e->actorD8 = o;
        if (o != NULL) {
            o->flags178 |= 0x10000;
            o->flags2C4 |= 0x40000;
            o->flags8C |= 0x10000;
            if (o->object774 != NULL) {
                o->object774->flagsD0 |= 0x1000;
            }
            e->value9C = o->valueFAC;
        }
        s = fn_800C5228(0x11D, 0, &pos, 0x400);
        if (s != NULL) {
            s->value98 = 14.0f;
            GAME->flagsDF20 &= ~6;
            s->flags22C |= 0x20000;
            e->sprite158 = s;
        }
        GAME->flagsA98 |= 0x200200;
        GAME->flagsA70 |= 0x110;
        fn_8019A968();
        GAME->flagsF4 &= ~0x60;
        fn_8019A968();
        fn_800FE8C0(e, ++e->state90, 0);
        break;
    }
}
