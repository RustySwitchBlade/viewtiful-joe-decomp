#include "game.h"

typedef struct Actor Actor;

/* The fields of the function's argument used here, by offset. */
typedef struct Ctl {
    u8 pad0[0x91];
    u8 state91;
    u8 pad92[0xD4 - 0x92];
    u32 valueD4;
    Actor *actorD8;
    Actor *actorDC;
    Actor *actorE0;
    u8 padE4[0x198 - 0xE4];
    s32 slot198; /* index fn_800E28FC returns */
    u8 pad19C[0x1A2 - 0x19C];
    s16 counts1A2[2];
} Ctl;

/* The entity fields this function touches, by offset. */
struct Actor {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 kind90;
    u8 state91;
    u8 state92;
    u8 pad93[0x9C - 0x93];
    s16 value9C;
    s16 value9E;
    u8 padA0[0xA4 - 0xA0];
    f32 valueA4;
    u8 padA8[0x184 - 0xA8];
    GameVec3 position184;
    u8 pad190[0x7A8 - 0x190];
    u32 flags7A8;
    GameVec3 position7AC;
    GameVec3 rotation7B8;
    f32 value7C4;
    u8 pad7C8[0x7EC - 0x7C8];
    f32 value7EC;
    u8 pad7F0[0x9E8 - 0x7F0];
    f32 value9E8;
};

/* One 0x7C8-byte entry of the array at Game+0xC (count at Game+0x40). */
typedef struct {
    u8 pad0[0x8C];
    u32 flags8C;
    u8 pad90[0x7A8 - 0x90];
    u32 flags7A8;
    u8 pad7AC[0x7B8 - 0x7AC];
    u16 kind7B8;
    u8 pad7BA[0x7C8 - 0x7BA];
} Prop7C8;

/* The fields of the main work area (lbl_803381B0) used here. */
typedef struct {
    u8 pad0[0xC];
    Prop7C8 *props;
    u8 pad10[0x40 - 0x10];
    s32 propCount;
    u8 pad44[0xF1 - 0x44];
    s8 valueF1;
    u8 padF2[0xA70 - 0xF2];
    u32 flagsA70;
    u8 padA74[0xA80 - 0xA74];
    u32 flagsA80;
    u8 padA84[0xA90 - 0xA84];
    u32 flagsA90;
    u8 padA94[0xAB0 - 0xA94];
    u32 flagsAB0;
} StageGame;

#define GAME ((StageGame *)lbl_803381B0)

/* The entries of the two tables fn_8018D1FC takes. */
typedef struct {
    u32 a;
    u32 b;
    u32 c;
} SpawnGroup;

typedef struct {
    s32 count;
    void *spawns;
} SpawnList;

extern SpawnList lbl_8023FC68[];
extern SpawnList lbl_8023FC78[];
extern SpawnList lbl_8023FC80[];
extern SpawnGroup lbl_8023FC98[];
extern SpawnGroup lbl_8023FCB0[];
extern SpawnGroup lbl_8023FCBC[];

void fn_80004FF8(f32, f32, f32, f32, f32, f32);
void fn_800050EC(s32, s32, s32);
s32 fn_80005378(s32, s32, f32);
void fn_800067D0(s8, u32, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, GameVec3 *, s32);
Actor *fn_8009F3C4(s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
Actor *fn_8009F844(s32);
void *fn_800C513C(s32, s32, GameVec3 *);
s32 fn_800E28FC(s32, s32, s32, s32, s32);
s32 fn_800E2A20(s32);
void fn_800E2A5C(s32);
void fn_800FE8C0(void *, s32, s32);
s32 fn_80129D10(s32, s32);
void fn_8018A344(s32, s32);
void fn_8018D1FC(void *, s32, SpawnGroup *, SpawnList *, s32);
f32 fn_8019D704(void);

/* Steps state91 from 0 to 7. States 1 and 2 call fn_8018D1FC each time until a counter passes its
   limit and fn_8009F844 returns NULL; state 2 then creates actorDC and gives it the position and
   rotation below. States 4 and 7 clear and set a bit of flags8C and one of flags7A8 in the entries of
   kind 0x2ED. State 6 lowers actorD8's x and actorDC's value7C4 by 1.5 a call until x is -25. */
void fn_8014A784(Ctl *self)
{
    GameVec3 rotation = {0.0f, -1.5707964f, 0.0f};
    GameVec3 position = {180.0f, 2445.0f, 3890.0f};
    GameEntity *player = &lbl_802C6280;
    Actor *actorE0 = self->actorE0;
    Prop7C8 *prop;
    Actor *actor;
    Actor *other;

    switch (self->state91) {
    case 0:
        if ((GAME->flagsAB0 & 0x08000010) && actorE0->kind90 == 2 && actorE0->state92 == 4) {
            self->state91++;
        }
        break;
    case 1:
        if (GAME->flagsAB0 & 0x08000000) {
            if (GAME->valueF1 > 1) {
                fn_8018D1FC(self, 2, lbl_8023FCBC, lbl_8023FC80, 0);
                if (self->counts1A2[0] > 7) {
                    actor = fn_8009F844(0);
                    other = fn_8009F844(0x4C);
                    if (actor == NULL && other == NULL) {
                        self->valueD4 = 0;
                        self->state91++;
                    }
                }
            } else {
                fn_8018D1FC(self, 2, lbl_8023FC98, lbl_8023FC68, 0);
                if (self->counts1A2[0] > 7) {
                    actor = fn_8009F844(0);
                    if (actor == NULL) {
                        self->valueD4 = 0;
                        self->state91++;
                    }
                }
            }
        }
        break;
    case 2:
        if (GAME->flagsAB0 & 0x08000000) {
            fn_8018D1FC(self, 1, lbl_8023FCB0, lbl_8023FC78, 0);
            if (self->counts1A2[1] > 1) {
                if (fn_8009F844(8) == NULL) {
                    self->actorDC = fn_8009F3C4(-1, 0x6B707, 0xAB, 0, 1, 0.0f, 0.0f, 2300.0f, 3680.0f, 0x100201, 0xFF, 0);
                    if (self->actorDC != NULL) {
                        fn_80129D10(0, 0x5E);
                        actor = self->actorDC;
                        actor->position7AC = position;
                        actor->rotation7B8 = rotation;
                        actor->valueA4 = 1.0f;
                        actor->value9C = 7;
                        actor->value9E = -1;
                        actor->flags8C &= ~0x700;
                        actor->flags7A8 &= ~1;
                        actor->value7EC = 26.0f;
                        actor->position184.x = 380.0f;
                        actor->value9E8 = 64.0f;
                        actor->state91 = 2;
                        fn_80129D10(0, 0x5E);
                        self->state91++;
                    }
                }
            }
        }
        break;
    case 3:
        if (!(GAME->flagsA70 & 0x08000000) && (GAME->flagsA90 & 0x01000000)) {
            self->state91++;
        }
        break;
    case 4:
        if (!(GAME->flagsA70 & 0x08000000)) {
            fn_80129D10(1, 0x1F);
            fn_8018A344(1, 0);
            GAME->flagsA70 |= 8;
            for (prop = GAME->props; prop < GAME->props + GAME->propCount; prop++) {
                if ((prop->flags8C & 3) == 3 && prop->kind7B8 == 0x2ED) {
                    prop->flags8C &= ~4;
                    prop->flags7A8 &= ~2;
                }
            }
            GAME->flagsA70 |= 8;
            player->position184.y = 2300.0f;
            if (player->position184.z >= 3600.0f) {
                player->position184.z = 3600.0f;
            }
            GAME->flagsA80 |= 0xC0000;
            self->slot198 = fn_800E28FC(0x04000000, 0, 0xFF, 10, 0);
            self->state91++;
        }
        break;
    case 5:
        if (fn_800E2A20(self->slot198)) {
            fn_800E2A5C(self->slot198);
            fn_800E28FC(0x14000000, 0xFF, 0, 10, 0);
            fn_80005378(2, 200, 10.0f);
            fn_800050EC(0, 0, 0);
            fn_80004FF8(1131.0f, 2510.0f, 1891.0f, -0.31f, 3.94f, 650.0f);
            fn_80129D10(1, 0x20);
            self->state91++;
        }
        break;
    case 6: {
        Actor *actorD8 = self->actorD8;

        actor = self->actorDC;
        position = actorD8->position184;
        position.x -= 50.0f;
        position.y = 2300.0f;
        position.z += fn_8019D704() * 150.0f;
        rotation.y = 0.0f;
        fn_800067D0(0, 0x80000, &position, &rotation, NULL, &position, NULL, 0);
        fn_800C513C(0x128, 1, &position);
        actorD8->position184.x -= 1.5f;
        actor->value7C4 -= 1.5f;
        if (actorD8->position184.x <= -25.0f) {
            self->state91++;
            self->slot198 = fn_800E28FC(0x04000000, 0, 0xFF, 10, 0);
        }
        break;
    }
    case 7:
        if (fn_800E2A20(self->slot198)) {
            for (prop = GAME->props; prop < GAME->props + GAME->propCount; prop++) {
                if ((prop->flags8C & 3) == 3 && prop->kind7B8 == 0x2ED) {
                    prop->flags8C |= 4;
                    prop->flags7A8 |= 2;
                }
            }
            fn_800E28FC(0x14000000, 0xFF, 0, 10, 0);
            fn_800E2A5C(self->slot198);
            fn_800FE8C0(self, 2, 0);
        }
        break;
    }
}
