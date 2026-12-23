/* A stage script, keyed on the controller's state93 and its timers. It spawns an entity from the
   record below and two 0x252 objects, moves the entity fn_8009F844(2) returns in steps of 1/150 of
   the way to y -1200 and z 4000, and at the end of each call sways the entity it handled if that
   one's state94 is 2. The pool 0x80207030..0x802070C8 is this function's. */
#include "game.h"

/* The entity fields this file touches, by offset. */
typedef struct Actor {
    u8 pad0[0x60];
    GameVec3 position;
    GameVec3 rotation;
    u8 pad78[0x90 - 0x78];
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 state93;
    u8 state94;
    u8 pad95[0xA2 - 0x95];
    s16 phaseA2;
    u8 padA4[0x184 - 0xA4];
    GameVec3 position184;
    GameVec3 rotation190;
    u8 pad19C[0x1DC - 0x19C];
    f32 angle1DC;
    u8 pad1E0[0x2D4 - 0x1E0];
    f32 referenceY;
    u8 pad2D8[0x784 - 0x2D8];
    struct Actor *next784;
    u8 pad788[0x7A8 - 0x788];
    u32 flags7A8;
    u8 pad7AC[0x8B4 - 0x7AC];
    struct Actor *link8B4;
} Actor;

/* The stage-script controller's own fields. */
typedef struct {
    u8 pad0[0x93];
    u8 state93;
    u8 pad94;
    u8 handle95;
    u8 pad96[0x9C - 0x96];
    s16 timer9C;
    s16 timer9E;
    u8 padA0[0xB0 - 0xA0];
    f32 timerB0;
    GameVec3 stepB4;
    u8 padC0[0xCC - 0xC0];
    u8 countCC;
    u8 padCD;
    u8 valueCE;
    u8 padCF[0x1A0 - 0xCF];
    s16 value1A0;
} Ctl;

/* The object fn_800C5228 returns. */
typedef struct {
    u8 pad0[0x40];
    GameVec3 position;
    u8 pad4C[0x98 - 0x4C];
    f32 value98;
    u8 pad9C[0x10B - 0x9C];
    u8 value10B;
} Object;

/* The 0x2C-byte record fn_8009F350 spawns from. */
typedef struct {
    s32 value0;
    s32 type4;
    s16 value8;
    s16 valueA;
    s32 valueC;
    f32 rotationY;
    s32 value14;
    GameVec3 position;
    s32 value24;
    u8 value28;
    u8 pad29[3];
} SpawnDef;

/* The fields of the main work area (lbl_803381B0) used here. */
typedef struct {
    u8 pad0[0x118];
    u32 flags118;
    u8 pad11C[0xC78 - 0x11C];
    Actor *list;
    u8 padC7C[0x1AF4 - 0xC7C];
    GameVec3 cameraTarget1AF4;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)
#define PI 3.1415927f

extern Object *lbl_80338230;
extern Object *lbl_80338234;

s32 fn_80005378(s32, s32, f32);
void fn_80005490(s32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_8009F350(SpawnDef *);
Actor *fn_8009F844(s32);
void fn_800A2464(Actor *);
Object *fn_800C5228(s32, s32, GameVec3 *, s32);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
int fn_800E348C(Actor *, int, int, int, int);
f32 fn_800E9358(const GameVec3 *, const GameVec3 *, f32, f32);
void fn_8013A2D4(Ctl *);
void fn_8013A550(Ctl *);
void fn_8013AB2C(void);
void fn_8013AC74(void);
void fn_8013ACAC(Actor *, void (*)(void), s32, s32, f32);
u32 fn_8019D630(void);
void fn_8019D768(GameVec3, GameVec3 *);
f64 fn_801B527C(f64);
f64 fn_801B5398(f64);

void fn_801399C8(Ctl *self)
{
    SpawnDef def = {-1, 0x6B707, 0, 2, 0, PI, 0xFF, {0.0f, -700.0f, 4700.0f}, 0x300201, 0xFF};
    Actor *player = (Actor *)&lbl_802C6280;
    Actor *actor = NULL;
    GameVec3 position = {0.0f, -620.0f, 4700.0f};
    GameVec3 rotation = {0.0f, 0.0f, 0.0f};
    GameVec3 out = {256.0f, 224.0f, 0.0f};

    switch (self->state93) {
    case 0:
        if (GAME->flags118 & 0x20000000) {
            self->timer9C = 150;
            self->state93++;
            self->handle95 = fn_80005378(2, -1, 10.0f);
        }
        break;
    case 1:
        self->timerB0 -= 1.0f;
        if (self->timerB0 < 0.0f) {
            fn_8013A2D4(self);
        }
        fn_8013AB2C();
        if (--self->timer9C < 0) {
            fn_80005490(self->handle95);
            self->state93++;
        }
        break;
    case 2:
        fn_80005378(0, 0, 0.0f);
        if (self->valueCE == 3) {
            for (actor = GAME->list; actor != NULL; actor = actor->next784) {
                if (actor->state94 == 0x10) {
                    actor->state92 = 2;
                    actor->state93 = 0;
                }
            }
            self->timer9C = 70;
            self->state93++;
        }
        break;
    case 3:
        if (--self->timer9C < 0) {
            fn_800067D0(0, 0x80000, &position, &rotation, NULL, &out, NULL, 0);
            fn_8019D768(out, &out);
            lbl_80338234 = fn_800C5228(0x252, 1, &out, 0x1B);
            if (lbl_80338234 != NULL) {
                lbl_80338234->value98 = 1.0f;
                lbl_80338234->value10B = 8;
                lbl_80338230 = lbl_80338234;
            }
            actor = GAME->list;
            self->timer9C = 70;
            self->state93++;
        }
        break;
    case 4:
        if (self->timer9C == 58) {
            fn_800067D0(0, 0x80000, &position, &rotation, NULL, &out, NULL, 0);
            fn_8019D768(out, &out);
            lbl_80338234 = fn_800C5228(0x252, 1, &out, 0x1B);
            if (lbl_80338234 != NULL) {
                lbl_80338234->value98 = 1.0f;
                lbl_80338234->value10B = 8;
                lbl_80338230 = lbl_80338234;
            }
        }
        fn_800067D0(0, 0x80000, &position, &rotation, NULL, &out, NULL, 0);
        fn_8019D768(out, &out);
        lbl_80338230->position = out;
        self->timer9C--;
        if (self->timer9C == 30) {
            fn_800E28FC(0x14000000, -1, 0, 15, 0);
        }
        if (self->timer9C == 60) {
            fn_800E28FC(0x14000000, 0, -1, 30, 0);
            actor = fn_8009F350(&def);
            if (actor != NULL) {
                fn_8013ACAC(actor, fn_8013AC74, 60, 0, 3.0f);
                actor->position184 = def.position;
                actor->position = actor->position184;
                actor->referenceY = def.position.y;
                actor->kind90 = 6;
                fn_800E348C(actor, 9, 0, 0x11, 0);
                actor->flags7A8 &= ~1;
            }
        }
        if (self->timer9C < 0) {
            actor = fn_8009F844(2);
            if (actor != NULL) {
                self->stepB4.z = 4000.0f;
                self->stepB4.y = -1200.0f;
                self->stepB4.z -= actor->position184.z;
                self->stepB4.y -= actor->position184.y;
                self->stepB4.z /= 150.0f;
                self->stepB4.y /= 150.0f;
                self->state93++;
                self->timer9E = 150;
                self->value1A0 = 0;
            }
        }
        break;
    case 5:
        if (self->value1A0 == 0) {
            self->value1A0 = 1;
        }
        actor = fn_8009F844(2);
        if (actor != NULL && self->countCC > 1) {
            if (actor->link8B4 != NULL) {
                fn_800A2464(actor);
            }
            actor->position184.z += self->stepB4.z;
            actor->position184.y += self->stepB4.y;
            self->timer9E--;
            actor->rotation190.y += fn_800E9358(&actor->position, &player->position, actor->rotation.y, 0.10471976f);
            if (player->position184.z > actor->position184.z) {
                player->angle1DC = player->rotation190.y = PI;
            }
            if (self->timer9E < 0) {
                self->state93++;
            }
        }
        break;
    case 6:
        actor = fn_8009F844(2);
        break;
    }
    fn_8013A550(self);
    if (actor != NULL && actor->state94 == 2) {
        if (self->valueCE <= 5 && self->state93 > 5) {
            f64 y;
            f64 x;

            actor->phaseA2 += 2;
            y = actor->position184.y;
            actor->position184.y = y + fn_801B527C(actor->phaseA2 * 2 * PI / 180.0f) * 3.0;
            x = actor->position184.x;
            actor->position184.x = x + fn_801B5398(actor->phaseA2 * PI / 180.0f) * 6.0;
            GAME->cameraTarget1AF4 = actor->position;
            GAME->cameraTarget1AF4.y += 80.0f;
            actor->flags7A8 &= ~1;
        } else if (self->countCC > 1 && self->state93 == 5) {
            f64 y;
            f64 x;

            actor->phaseA2 += 3;
            y = actor->position184.y;
            actor->position184.y = y + fn_801B527C(actor->phaseA2 * 2 * PI / 180.0f) * 2.0;
            x = actor->position184.x;
            actor->position184.x = x + fn_801B5398(actor->phaseA2 * PI / 180.0f) * 4.0;
            actor->flags7A8 &= ~1;
        } else {
            f64 y = actor->position184.y;

            actor->position184.y = y + fn_801B5398(actor->phaseA2 * PI / 180.0f);
            actor->phaseA2 += (u8)(fn_8019D630() % 3) + 3;
            actor->flags7A8 |= 1;
        }
    }
}
